#include "aoc.hpp"

#include <chrono>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <sstream>

extern const char* const aoc_default_input;
extern const int aoc_day;

namespace {
template <class F>
void run(const char* name, F&& f, std::string_view input) {
  auto t0 = std::chrono::steady_clock::now();
  std::string result = f(input);
  auto t1 = std::chrono::steady_clock::now();
  double ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
  std::printf("%s: %-20s (%.3f ms)\n", name, result.c_str(), ms);
}
} // namespace

int main(int argc, char** argv) {
  const char* path = argc > 1 ? argv[1] : aoc_default_input;
  std::ifstream file(path, std::ios::binary);
  if (!file) {
    std::cerr << "Could not open input: " << path << '\n';
    return 1;
  }
  std::stringstream ss;
  ss << file.rdbuf();
  std::string input = ss.str();

  std::printf("--- Day %02d ---\n", aoc_day);
  run("Part 1", part1, input);
  run("Part 2", part2, input);
}
