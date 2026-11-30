# Advent of Code 2026

My Advent of Code 2026 solutions in C++.

## Usage

```sh
./scripts/new_day.sh 2                   # creates src/day-02/solution.cpp + inputs/day-02.txt
cmake -B build                           # once
cmake --build build                      # builds every day
./build/day-02                           # runs with inputs/day-02.txt
./build/day-02 inputs/day-02-example.txt # or any other input file
cmake --build build --target run-day-02  # build + run in one step
cmake -B build-asan -DAOC_SANITIZE=ON -DCMAKE_BUILD_TYPE=Debug   # sanitizer build
```

To automatically download input, create a .env file and set
AOC_SESSION_COOKIE to your adventofcode.com session cookie.
