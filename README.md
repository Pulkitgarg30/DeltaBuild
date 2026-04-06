# DeltaBuild — Multithreaded C++ Build Engine

DeltaBuild is a C++ build tool that uses content-hash caching to only recompile
files that actually changed — like the delta of your codebase.

---

## Project Layout

```
DeltaBuild/
├── src/
│   ├── main.cpp            # Demo application entry point
│   ├── divisors.cpp        # Divisor utilities
│   ├── math_utils.cpp      # Math utilities (prime, factorial, fibonacci)
│   ├── sorting.cpp         # Sorting algorithms (bubble, merge, quick, ...)
│   ├── matrix.cpp          # Matrix class (add, multiply, transpose)
│   ├── graph.cpp           # Graph (BFS, DFS, cycle detection)
│   ├── linked_list.cpp     # Linked list with Floyd's cycle detection
│   ├── string_utils.cpp    # String functions (palindrome, LCS, compress, ...)
│   ├── stack_queue.cpp     # Stack, Queue, MinStack implementations
│   ├── binary_tree.cpp     # BST with traversals, height, LCA
│   ├── dynamic_prog.cpp    # DP problems (knapsack, LIS, coin change, ...)
│   ├── math_advanced.cpp   # Number theory (gcd, lcm, sieve, fast power, nCr)
│   └── file_utils.cpp      # File I/O utilities
├── include/                # Header files for all modules
├── build/                  # Object files (.o) go here — created automatically
├── deltabuild.cpp             # DeltaBuild build engine (compile this first)
└── README.md
```

---

## Quick Start

**Step 1 — Compile the build engine**

```bash
g++ -std=c++17 -pthread deltabuild.cpp -o buildtool
```

> On Windows with MinGW you can omit `-pthread`.

**Step 2 — Run DeltaBuild to build your project**

```bash
./buildtool        # Linux / macOS / Git Bash on Windows
buildtool.exe      # Windows CMD / PowerShell
```

**Step 3 — Run the compiled app**

```bash
./deltarun
```

---

## How DeltaBuild Works — Phase by Phase

This section explains exactly what happens every time you run `./buildtool`,
from start to finish.

---

### Phase 1 — Scan for source files

The first thing DeltaBuild does is scan the `src/` folder and automatically find
every `.cpp` file inside it. There is no hardcoded list of files anywhere —
DeltaBuild discovers them on its own using `std::filesystem`. This means if you
add a new `.cpp` file to the project, DeltaBuild will find it and compile it on
the next run without you having to change anything.

---

### Phase 2 — Load the cache and hash every file

DeltaBuild then tries to read a file called `.buildcache` from the project root.
This file is created by DeltaBuild after every successful build and stores a
**hash** for each source file and its headers.

**What is a hash?**
A hash is a unique number generated from the entire content of a file. If even
one character changes — even just adding a comment — the hash becomes a
completely different number. This makes hashing a reliable way to detect
whether a file truly changed or not.

The `.buildcache` file looks like this:

```
src/main.cpp:4738573920193847162
src/divisors.cpp:9182736450192837465
include/divisors.h:1827364501928374650
```

DeltaBuild hashes every `.cpp` file and every `.h` header it includes, then
compares each hash against the stored value.

---

### Phase 3 — Decide what needs to be recompiled

After hashing, DeltaBuild compares current hashes with cached ones:

- **Hash matches** → file has not changed → skip it, save time
- **Hash is different** → file changed → mark it for recompilation
- **No cached hash** → file is new → mark it for recompilation

DeltaBuild also checks headers. If a `.h` file changes, every `.cpp` that includes
it is automatically marked for recompilation — even if the `.cpp` itself did
not change. This is important because a change in a header affects all files
that use it.

---

### Phase 4 — Compile changed files in parallel

DeltaBuild compiles only the files that were marked as changed. It spawns one
thread per file so all compilations run at the same time instead of one after
another. Each thread runs this command:

```
g++ -std=c++17 -c src/<file>.cpp -Iinclude -o build/<file>.o
```

The result is a `.o` object file in the `build/` folder for each compiled source.
A mutex ensures that log messages from different threads do not overlap on screen.
DeltaBuild then waits for all threads to finish before moving on.

---

### Phase 5 — Link everything into the final binary

After compilation, DeltaBuild links all the `.o` files that exist in `build/` into
the final executable:

```
g++ -std=c++17 build/main.o build/divisors.o build/math_utils.o ... -o app
```

Only `.o` files that actually exist on disk are included, so if one file failed
to compile the linker still runs cleanly with the rest.

---

### Phase 6 — Save the cache and print results

DeltaBuild writes the updated hashes back to `.buildcache` so the next run knows
the current state of every file. Then it prints a full build summary:

```
=== Build Summary ===
Files Scanned:   13
Files Compiled:  2
Files Skipped:   11
Compile Time:    847 ms
Link Time:       198 ms
Total Time:      1045 ms
```

---

## Example Output

### First run (no cache exists yet)

```
[DeltaBuild] Starting build...
[DeltaBuild] Found 13 source file(s) in src/
[DeltaBuild] Detected changes in: main.cpp, divisors.cpp, math_utils.cpp, ...
[DeltaBuild] Compiling 13 file(s) in parallel...
[DeltaBuild] Compilation done in 1218 ms
[DeltaBuild] Linking...
[DeltaBuild] Link done in 233 ms
[DeltaBuild] Build complete in 1451 ms
[DeltaBuild] Output: ./deltarun

=== Build Summary ===
Files Scanned:   13
Files Compiled:  13
Files Skipped:   0
Compile Time:    1218 ms
Link Time:       233 ms
Total Time:      1451 ms
```

### Second run (nothing changed)

```
[DeltaBuild] Starting build...
[DeltaBuild] Found 13 source file(s) in src/
[DeltaBuild] Skipping unchanged: main.cpp
[DeltaBuild] Skipping unchanged: divisors.cpp
...
[DeltaBuild] Nothing to recompile. All files up to date.
[DeltaBuild] Linking...
[DeltaBuild] Link done in 198 ms
[DeltaBuild] Build complete in 232 ms

=== Build Summary ===
Files Scanned:   13
Files Compiled:  0
Files Skipped:   13
Compile Time:    0 ms
Link Time:       198 ms
Total Time:      232 ms
```

### Third run (one file changed)

```
[DeltaBuild] Starting build...
[DeltaBuild] Found 13 source file(s) in src/
[DeltaBuild] Detected changes in: main.cpp
[DeltaBuild] Skipping unchanged: divisors.cpp
...
[DeltaBuild] Compiling 1 file(s) in parallel...
[DeltaBuild] Compilation done in 805 ms
[DeltaBuild] Linking...
[DeltaBuild] Link done in 198 ms
[DeltaBuild] Build complete in 1003 ms
[DeltaBuild] Output: ./deltarun

=== Build Summary ===
Files Scanned:   13
Files Compiled:  1
Files Skipped:   12
Compile Time:    805 ms
Link Time:       198 ms
Total Time:      1003 ms
```

---

## Real Benchmark Results

These numbers were measured on actual runs of DeltaBuild building this project
(13 source files) on a real machine.

| Run | Scenario | Time |
|-----|----------|------|
| 1st run | Cold build — no cache, compiled all 13 files in parallel | **1451 ms** |
| 2nd run | Cached build — nothing changed, only linking ran | **232 ms** |
| 3rd run | Partial rebuild — added a comment to `main.cpp`, recompiled 1 file | **1003 ms** |

### Speedup calculation

```
Cached build speedup  = (1451 - 232) / 1451 × 100 = 84% faster
Partial rebuild speedup = (1451 - 1003) / 1451 × 100 = 31% faster
```

- A **cached build** (nothing changed) is **84% faster** than a full cold build.
  DeltaBuild skips all 13 compilations and only runs the linker.

- A **partial rebuild** (1 file changed out of 13) is **31% faster** than a full
  cold build. Only the changed file is recompiled; the other 12 object files are
  reused from the previous build.

- The hash-based cache correctly detected that adding `// test` to `main.cpp`
  was a real content change and recompiled only that one file — not all 13.

---

## Requirements

- C++17-capable compiler (`g++ 9+` recommended, tested on GCC 15.2.0)
- `std::filesystem` and `std::regex` support (both included in C++17 stdlib)
- `g++` available on `PATH` (used to compile the demo source files)
