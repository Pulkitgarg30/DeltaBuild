#include "file_utils.h"
#include <fstream>
#include <sstream>
#include <iostream>

// needed file handling for a mini project

std::string readFile(const std::string& path) {
    std::ifstream f(path);
    if (!f.is_open()) return "";
    std::ostringstream ss;
    ss << f.rdbuf();
    return ss.str();
}

bool writeFile(const std::string& path, const std::string& content) {
    std::ofstream f(path);
    if (!f.is_open()) return false;
    f << content;
    return f.good();
}

int countLines(const std::string& path) {
    std::ifstream f(path);
    if (!f.is_open()) return -1;
    int count = 0;
    std::string line;
    while (std::getline(f, line)) count++;
    return count;
}

bool searchInFile(const std::string& path, const std::string& keyword) {
    std::ifstream f(path);
    if (!f.is_open()) return false;
    std::string line;
    while (std::getline(f, line)) {
        if (line.find(keyword) != std::string::npos)
            return true;
    }
    return false;
}

bool copyFile(const std::string& src, const std::string& dest) {
    std::ifstream in(src, std::ios::binary);
    if (!in.is_open()) return false;
    std::ofstream out(dest, std::ios::binary);
    if (!out.is_open()) return false;
    out << in.rdbuf();
    return in.good() && out.good();
}
