# Performance Profiling and Optimization using GPROF and PERF

## Overview

This project analyzes the performance of two sorting algorithms, **Bubble Sort** and **Quick Sort**, using Linux performance analysis tools. The application measures execution time, profiles CPU usage using **GPROF**, and collects hardware performance statistics using **PERF**. The effect of compiler optimization levels (`-O0`, `-O2`, and `-O3`) is also evaluated.

## Objectives

- Implement Bubble Sort and Quick Sort.
- Compare the execution time of both algorithms.
- Profile the application using GPROF.
- Collect hardware performance statistics using PERF.
- Analyze the impact of compiler optimizations.
- Compare algorithm performance for a dataset of approximately 18,250 records.

## Project Structure

```text
Lab01/
├── mysort.c
├── README.md
├── report.pdf
├── myreport.txt
├── report_O2.txt
├── report_O3.txt
└── screenshots/
```

## Requirements

- Ubuntu Linux
- GCC Compiler
- GNU GPROF
- Linux PERF

Verify installation:

```bash
gcc --version
gprof --version
perf --version
```

## Compilation

### Without Optimization

```bash
gcc -O0 -pg mysort.c -o mysort
```

### With Optimization (-O2)

```bash
gcc -O2 -pg mysort.c -o mysort_O2
```

### With Optimization (-O3)

```bash
gcc -O3 -pg mysort.c -o mysort_O3
```

## Execution

Run the executable:

```bash
./mysort
```

Measure execution time:

```bash
time ./mysort
```

## GPROF Analysis

Generate the profiling report:

```bash
gprof mysort gmon.out > myreport.txt
```

View the report:

```bash
cat myreport.txt
```

## PERF Analysis

Collect hardware performance statistics:

```bash
perf stat ./mysort
```

## Optimization Analysis

Repeat profiling and hardware analysis for optimized builds:

### O2

```bash
gcc -O2 -pg mysort.c -o mysort_O2
./mysort_O2
gprof mysort_O2 gmon.out > report_O2.txt
perf stat ./mysort_O2
```

### O3

```bash
gcc -O3 -pg mysort.c -o mysort_O3
./mysort_O3
gprof mysort_O3 gmon.out > report_O3.txt
perf stat ./mysort_O3
```

## Performance Metrics

The following metrics are compared for Bubble Sort and Quick Sort:

- Execution Time
- CPU Cycles
- Instructions
- Instructions Per Cycle (IPC)
- Cache References
- Cache Misses
- Branch Misses
- Hotspot Function

## Summary

- Bubble Sort is used as the baseline algorithm.
- Quick Sort provides significantly better performance for the given dataset.
- Compiler optimizations further improve execution time and overall efficiency.
- GPROF identifies computational hotspots, while PERF provides hardware-level performance statistics.

## Author

**Nishanth Reddy Rajidi**