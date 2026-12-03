#include "day_info.hpp"

using namespace aoc;

std::string part1(std::string_view input) {
  auto ls = lines(input);

  i64 answer = 0;
  i32 width = ls[0].size();
  i32 height = ls.size();

  for (i32 j = 0; j < height; j++) {
    for (i32 i = 0; i < width; i++) {
      if (ls[j][i] != '#')
        continue;

      i32 k = 0;

      while ((i + k + 1) < width && (j + k + 1) < height) {
        k++;

        if (ls[j + k][i + k] != '#' || ls[j + k][i] != '#' ||
            ls[j][i + k] != '#') {
          continue;
        }

        answer++;
      }
    }
  }

  return std::to_string(answer);
}

std::string part2(std::string_view input) {
  auto ls = lines(input);

  i64 answer = 0;
  i32 width = ls[0].size();
  i32 height = ls.size();

  for (i32 j = 0; j < height; j++) {
    for (i32 i = 0; i < width; i++) {
      i32 k = 0;

      while ((i + k + 1) < width && (j + k + 1) < height) {
        k++;

        i32 l = -1;

        while (l + 1 < k) {
          l++;
          if (ls[j][i+l] != '#' || ls[j+l][i+k] != '#' || ls[j+k-l][i] != '#' || ls[j+k][i+k-l] != '#') continue;
          answer++;
        }
      }
    }
  }

  return std::to_string(answer);
}
