#pragma once

#include <charconv>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

std::string part1(std::string_view input);
std::string part2(std::string_view input);

namespace aoc {

using i32 = std::int32_t;
using i64 = std::int64_t;
using u64 = std::uint64_t;

// Split into lines
inline std::vector<std::string_view> lines(std::string_view s) {
  std::vector<std::string_view> out;
  while (!s.empty()) {
    auto pos = s.find('\n');
    out.push_back(s.substr(0, pos));
    if (pos == std::string_view::npos) break;
    s.remove_prefix(pos + 1);
  }
  return out;
}

// Split on an arbitrary delimiter
inline std::vector<std::string_view> split(std::string_view s, std::string_view delim) {
  std::vector<std::string_view> out;
  std::size_t start = 0;
  while (true) {
    auto pos = s.find(delim, start);
    out.push_back(s.substr(start, pos - start));
    if (pos == std::string_view::npos) break;
    start = pos + delim.size();
  }
  return out;
}

inline i64 to_int(std::string_view s) {
  i64 v{};
  std::from_chars(s.data(), s.data() + s.size(), v);
  return v;
}

// Replace all instances of a substring with another substring
inline std::string replace_all(std::string input, std::string_view s, std::string_view r) {
  size_t pos = input.find(s);

  while (pos != std::string::npos) {
      input.replace(pos, s.size(), r);
      pos = input.find(s, pos + r.size());
  }
  return input;
}
    
} // namespace aoc
