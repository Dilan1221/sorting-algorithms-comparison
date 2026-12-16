# Sorting Algorithms Comparison in C++

A C++17 console benchmark comparing **Merge Sort, Quick Sort, Radix Sort, and Insertion Sort** on random integer datasets. It reports runtime in milliseconds for **37 input sizes**, from **10 to 100,000 elements**. All four algorithms sort the same input at each size, and their output is checked against `std::sort`.

## Algorithms

| Algorithm | Implementation | Average time | Worst time | Auxiliary space |
| --- | --- | --- | --- | --- |
| Merge Sort | Recursive divide-and-conquer; one reusable buffer | O(n log n) | O(n log n) | O(n) |
| Quick Sort | Hoare partition; middle pivot; smaller partition recurses first | O(n log n) | O(n²) | O(log n) stack in this implementation |
| Radix Sort | Stable LSD radix sort; four 8-bit passes for 32-bit signed integers | O(n) for fixed-width integers | O(n) for fixed-width integers | O(n) |
| Insertion Sort | In-place insertion | O(n²) | O(n²) | O(1) |

Insertion Sort takes O(n) on already sorted input. Radix Sort processes 256 buckets per pass and supports negative integers as well as non-negative ones. The benchmark itself generates non-negative values.

## Build and run

Requires a C++17 compiler such as GCC (`g++`) or Clang (`clang++`). No external libraries or build tools are required.

### Linux / macOS

```bash
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -o sort-benchmark main.cpp
./sort-benchmark
```

### Windows (PowerShell, with `g++` available)

```powershell
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic -o sort-benchmark.exe main.cpp
.\sort-benchmark.exe
```

The optional self-test checks empty and single-element inputs, duplicates, sorted and reverse-sorted inputs, signed integer limits, and seeded random inputs:

```bash
./sort-benchmark --self-test
```

On Windows, use `.\sort-benchmark.exe --self-test`. Use `--help` to see available commands. A failed correctness check exits with a nonzero status.

## Benchmark method

- Input sizes: `10, 20, …, 100`; `200, 300, …, 1,000`; `2,000, 3,000, …, 10,000`; and `20,000, 30,000, …, 100,000` (37 sizes total).
- Data: uniformly distributed integers in `[0, 1,000,000]`, generated with `std::mt19937` and a fixed seed of `12345`.
- The same generated vector is copied for each algorithm at a given size. Copying and reference sorting are outside the timed region.
- Timing uses `std::chrono::steady_clock` and is reported in milliseconds to three decimal places. Internal algorithm allocations are included; output and correctness checks are not.
- Output is printed to the console. No result files are written, and no measured timings are hard-coded into the project.
- Timings vary with hardware, compiler, and system load. The fixed seed gives repeatable input on the same standard-library implementation; it is not a guarantee of identical timings or cross-platform random sequences.

## Repository structure

```text
01-sorting-algorithms-comparison-cpp/
├── main.cpp
└── README.md
```

## Author

Dilan Jamini — B.Sc. Student in Computer Engineering, University of Kurdistan  
Contact: [dilan.1021.dilan@gmail.com](mailto:dilan.1021.dilan@gmail.com)
