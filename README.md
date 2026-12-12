# CutPlan

Plan how to divide stock boards into furniture parts. I implemented a best-fit packing algorithm and a bounded search that can prove when the board count is minimal.

![Board cutting optimizer example](preview.png)

## Build and test

CMake 3.16+, a C++17 compiler and Python 3.10+ for tests. Run these commands in the repository root on Linux.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
```

## Try it

Use fresh output paths for the following example.

```sh
build/cutplan < order.txt > boards.json
```

The example fits 14 parts on five 2,400 mm boards with 3 mm between adjacent pieces. Five is the minimum for this order.

[Example output](sample/boards.json) · [Tests](tests/test_project.py) · [Source](main.cpp)

## Input and output

First line is stock length and spacing in millimeters. Following rows contain an ASCII label, length and quantity. Output lists each board, its cut sequence and remaining length. `minimum_proven` marks results certified by a lower bound or complete search.

## Scope

One-dimensional stock, with a gap only between adjacent pieces. End trims and the gap to a leftover are excluded. Maximum 5,000 parts. The search runs on at most 40 parts with a 250,000-node budget. Larger jobs use best-fit decreasing.
