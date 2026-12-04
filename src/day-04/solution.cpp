#include "day_info.hpp"

using namespace aoc;

std::string part1(std::string_view input) {
  auto ls = lines(input);
  i64 answer = 0;

  for (std::string_view l : ls) {
    i32 min_length = l.size();
    std::string pattern;

    // we look for repeating patterns of length 1, 2...
    for (std::size_t i = 1; i < l.size(); ++i) {
      pattern.assign(i, '?');
      bool valid = true;

      for (std::size_t j = 0; j < l.size() && valid; ++j) {
        if (l[j] == '?')
          continue; // ? characters can be anything
        char &m = pattern[j % i];
        if (m == '?')
          m = l[j];
        else if (m != l[j])
          valid = false; // pattern contradiction
      }

      if (valid) {
        min_length = i;
        break;
      }
    }

    answer += min_length;
  }

  return std::to_string(answer);
}

std::string part2(std::string_view input) {
  std::string combined;

  for (std::string_view l : lines(input)) {
    combined += l;
  }

  // part 2 is part 1 but with all lines combined
  return part1(combined);
}
