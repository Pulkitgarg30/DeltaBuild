#include <iostream>
#include <fstream>
#include <filesystem>
#include <thread>
#include <mutex>
#include <vector>
#include <map>
#include <set>
#include <string>
#include <chrono>
#include <atomic>
#include <sstream>
#include <regex>
#include <algorithm>

namespace fs = std::filesystem;

// ── Constants ────────────────────────────────────────────────────────────────

const std::string CACHE_FILE   = ".buildcache";
const std::string BUILD_DIR    = "build";
const std::string INCLUDE_DIR  = "include";
const std::string OUTPUT_BIN   = "deltarun";

// automatically finds all .cpp files so i dont have
// to update this list every time i add a new file
std::vector<std::string> SOURCE_FILES;

std::vector<std::string> discoverSources(const std::string& srcDir) {
    std::vector<std::string> files;
    for (const auto& entry : fs::recursive_directory_iterator(srcDir)) {
        if (entry.path().extension() == ".cpp")
            files.push_back(entry.path().string());
    }
    std::sort(files.begin(), files.end());
    return files;
}

// ── Globals ──────────────────────────────────────────────────────────────────

std::mutex consoleMutex;
std::atomic<bool> buildFailed{false};

// ── Helpers ──────────────────────────────────────────────────────────────────

void log(const std::string& msg) {
    std::lock_guard<std::mutex> lock(consoleMutex);
    std::cout << "[DeltaBuild] " << msg << "\n";
}

// Returns file stem: "src/main.cpp" → "main"
std::string stem(const std::string& path) {
    return fs::path(path).stem().string();
}

// Returns object path for a source file: "src/main.cpp" → "build/main.o"
std::string objectPath(const std::string& src) {
    return BUILD_DIR + "/" + stem(src) + ".o";
}

// ── Cache I/O ─────────────────────────────────────────────────────────────────

using Cache = std::map<std::string, std::string>;

Cache loadCache() {
    Cache cache;
    std::ifstream f(CACHE_FILE);
    if (!f.is_open()) return cache;

    std::string line;
    while (std::getline(f, line)) {
        auto colon = line.rfind(':');
        if (colon == std::string::npos) continue;
        std::string filename = line.substr(0, colon);
        std::string hash     = line.substr(colon + 1);
        cache[filename]      = hash;
    }
    return cache;
}

void saveCache(const Cache& cache) {
    std::ofstream f(CACHE_FILE);
    for (const auto& [filename, hash] : cache)
        f << filename << ":" << hash << "\n";
}

std::string hashFile(const std::string& path) {
    std::ifstream f(path);
    std::stringstream buf;
    buf << f.rdbuf();
    std::string content = buf.str();
    std::size_t h = std::hash<std::string>{}(content);
    return std::to_string(h);
}

// ── Header Dependency Tracking ────────────────────────────────────────────────

std::map<std::string, std::set<std::string>> dependencies;

std::set<std::string> extractHeaders(const std::string& file) {
    std::set<std::string> headers;
    std::ifstream in(file);
    std::string line;
    std::regex include_regex(R"(#include\s+\"([^\"]+)\")");
    std::smatch match;
    while (std::getline(in, line)) {
        if (std::regex_search(line, match, include_regex))
            headers.insert(match[1].str());
    }
    return headers;
}

// ── Change Detection ──────────────────────────────────────────────────────────

struct ChangeReport {
    std::vector<std::string> changed;
    std::vector<std::string> unchanged;
    Cache newTimestamps;
};

ChangeReport detectChanges(const Cache& cache) {
    ChangeReport report;
    for (const auto& src : SOURCE_FILES) {
        std::string hash = hashFile(src);
        report.newTimestamps[src] = hash;

        bool changed = false;
        auto it = cache.find(src);
        if (it == cache.end() || it->second != hash)
            changed = true;

        // if a .h file changes we need to recompile all
        // .cpp files that include it, learned this the
        // hard way when my code wasnt updating
        for (const auto& header : dependencies[src]) {
            std::string headerPath = INCLUDE_DIR + "/" + header;
            std::string headerHash = hashFile(headerPath);
            report.newTimestamps[headerPath] = headerHash;
            auto hit = cache.find(headerPath);
            if (hit == cache.end() || hit->second != headerHash)
                changed = true;
        }

        if (changed)
            report.changed.push_back(src);
        else
            report.unchanged.push_back(src);
    }
    return report;
}

// ── Compilation ───────────────────────────────────────────────────────────────

void compileFile(const std::string& src) {
    std::string obj = objectPath(src);
    std::string cmd = "g++ -std=c++17 -c " + src + " -I" + INCLUDE_DIR + " -o " + obj;

    log("Compiling " + src + " ...");
    int ret = std::system(cmd.c_str());
    if (ret != 0) {
        log("ERROR: failed to compile " + src);
        buildFailed = true;
    }
}

// ── Linking ───────────────────────────────────────────────────────────────────

bool linkObjects() {
    std::string cmd = "g++ -std=c++17";
    int count = 0;
    for (const auto& src : SOURCE_FILES) {
        std::string obj = objectPath(src);
        if (fs::exists(obj)) {
            cmd += " " + obj;
            count++;
        }
    }
    if (count == 0) return false;
    cmd += " -o " + OUTPUT_BIN;

    int ret = std::system(cmd.c_str());
    return ret == 0;
}

// ── Main ──────────────────────────────────────────────────────────────────────

int main() {
    log("Starting build...");

    auto totalStart = std::chrono::high_resolution_clock::now();

    // Discover all .cpp files in src/
    SOURCE_FILES = discoverSources("src");
    log("Found " + std::to_string(SOURCE_FILES.size()) + " source file(s) in src/");

    // Populate header dependencies for each source file
    for (const auto& src : SOURCE_FILES)
        dependencies[src] = extractHeaders(src);

    // Ensure build directory exists
    std::error_code ec;
    fs::create_directories(BUILD_DIR, ec);
    if (ec) {
        log("ERROR: cannot create build/ directory: " + ec.message());
        return 1;
    }

    // Load cache and detect changes
    Cache cache           = loadCache();
    ChangeReport report   = detectChanges(cache);

    // Report what changed / what is skipped
    if (!report.changed.empty()) {
        std::string names;
        for (size_t i = 0; i < report.changed.size(); ++i) {
            if (i) names += ", ";
            names += fs::path(report.changed[i]).filename().string();
        }
        log("Detected changes in: " + names);
    }

    for (const auto& src : report.unchanged)
        log("Skipping unchanged: " + fs::path(src).filename().string());

    // ── Parallel compilation ──────────────────────────────────────────────────
    auto compileStart = std::chrono::high_resolution_clock::now();

    bool anyFileRecompiled = false;

    if (!report.changed.empty()) {
        anyFileRecompiled = true;
        log("Compiling " + std::to_string(report.changed.size()) + " file(s) in parallel...");

        std::vector<std::thread> threads;
        threads.reserve(report.changed.size());
        for (const auto& src : report.changed)
            threads.emplace_back(compileFile, src);

        for (auto& t : threads)
            t.join();

        if (buildFailed) {
            log("Build failed during compilation.");
            return 1;
        }
    }

    auto compileEnd = std::chrono::high_resolution_clock::now();
    long long compileMs = std::chrono::duration_cast<std::chrono::milliseconds>(
        compileEnd - compileStart).count();

    if (anyFileRecompiled)
        log("Compilation done in " + std::to_string(compileMs) + " ms");

    // ── Linking ───────────────────────────────────────────────────────────────
    if (!anyFileRecompiled) {
        log("Nothing to recompile. All files up to date.");
    }
    // Always run linking regardless
    log("Linking...");
    auto linkStart = std::chrono::high_resolution_clock::now();

    if (!linkObjects()) {
        log("Build failed during linking.");
        return 1;
    }

    auto linkEnd = std::chrono::high_resolution_clock::now();
    long long linkMs = std::chrono::duration_cast<std::chrono::milliseconds>(
        linkEnd - linkStart).count();

    log("Link done in " + std::to_string(linkMs) + " ms");

    // ── Save updated cache ────────────────────────────────────────────────────
    saveCache(report.newTimestamps);

    // ── Total time ────────────────────────────────────────────────────────────
    auto totalEnd = std::chrono::high_resolution_clock::now();
    long long totalMs = std::chrono::duration_cast<std::chrono::milliseconds>(
        totalEnd - totalStart).count();

    log("Build complete in " + std::to_string(totalMs) + " ms");
    if (anyFileRecompiled)
        log("Output: ./" + OUTPUT_BIN);

    // added this summary so i can actually see
    // whats happening during each build
    int totalFiles    = static_cast<int>(SOURCE_FILES.size());
    int compiledFiles = static_cast<int>(report.changed.size());
    int skippedFiles  = static_cast<int>(report.unchanged.size());

    std::cout << "\n=== Build Summary ===\n";
    std::cout << "Files Scanned:   " << totalFiles    << "\n";
    std::cout << "Files Compiled:  " << compiledFiles << "\n";
    std::cout << "Files Skipped:   " << skippedFiles  << "\n";
    std::cout << "Compile Time:    " << compileMs     << " ms\n";
    std::cout << "Link Time:       " << linkMs        << " ms\n";
    std::cout << "Total Time:      " << totalMs       << " ms\n";

    return 0;
}
