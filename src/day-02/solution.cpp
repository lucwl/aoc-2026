#include "day_info.hpp"
#include <map>
#include <string>

using namespace aoc;

constexpr std::string_view waypoints = "roygbv";

int waypoint_dist(i32 dist_a, i32 dist_b) {
  return dist_b > dist_a ? (dist_b - dist_a) : (6 - dist_a + dist_b);
}

std::string part1(std::string_view input) {
  auto ls = lines(input);
  i64 answer = 0;

  std::string_view program = ls[0];
  i32 i = 0;

  for (char c : program) {
    auto new_waypoint = waypoints.find(c);
   
    answer += waypoint_dist(i, new_waypoint);

    i = new_waypoint;
  }

  return std::to_string(answer);
}

std::string part2(std::string_view input) {
  auto ls = lines(input);
  i64 answer = 0;

  std::map<char, int> waypoint_counts;

  for (char c : ls[0]) ++waypoint_counts[c];

  i32 i = 0;

  for (char c : std::string_view{"rvbgyo"}) {
    if (!waypoint_counts.count(c)) continue; 

    i32 new_waypoint = waypoints.find(c); 
    answer += (waypoint_dist(i, new_waypoint)) + (waypoint_counts[c] - 1) * 6;
    i = new_waypoint;
  }

  return std::to_string(answer);
}
