# kernel-lab

Educational simulations of CPU scheduling and page replacement. Every run uses fixed, fictional data and performs no operating-system operations.

## Features

- FCFS and non-preemptive SJF scheduling
- Round Robin scheduling with a configurable time quantum
- FIFO and LRU page-replacement fault counts

## Requirements

A C++17 compiler and CMake 3.16 or newer.

## Installation

```bash
cmake -S . -B build
cmake --build build
```

## Usage

```bash
./build/kernel-lab --help
./build/kernel-lab fcfs
./build/kernel-lab sjf
./build/kernel-lab rr 3
./build/kernel-lab fifo 4
./build/kernel-lab lru 3
```

On Windows, run `build\Debug\kernel-lab.exe` or the matching configuration path.

## Author

Astafofo — [GitHub](https://github.com/astafofo) · [Website](https://astafofo-site.vercel.app)
