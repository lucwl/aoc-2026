#include "day_info.hpp"
#include <algorithm>
#include <unordered_map>

using namespace aoc;

std::string part1(std::string_view input) {
  auto ls = lines(input);

  std::unordered_map<i64, i64> ids;

  for (auto l : ls) {
    ++ids[to_int(l)];
  }

  using pi = std::pair<i64, i64>;

  std::vector<pi> pairs(ids.begin(), ids.end());

  std::partial_sort(pairs.begin(), pairs.begin() + 3, pairs.end(),
            [](const pi &a, const pi &b) { return a.second > b.second; });

  return std::to_string(pairs[0].first * pairs[1].first * pairs[2].first);
}

std::string part2(std::string_view input) {
  auto ls = lines(input);

  std::unordered_map<i64, i64> ids;

  for (auto l : ls) {
    ++ids[to_int(l)];
  }

  using pi = std::pair<i64, i64>;

  std::vector<pi> pairs(ids.begin(), ids.end());

  std::partial_sort(pairs.begin(), pairs.begin() + 3, pairs.end(),
            [](const pi &a, const pi &b) { return a.second < b.second; });

  return std::to_string(pairs[0].first * pairs[1].first * pairs[2].first);
}
