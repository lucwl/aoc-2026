cmake_minimum_required(VERSION 3.20)
project(aoc2026 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# Shared helpers
add_library(aoc_util STATIC src/util/runner.cpp)
target_include_directories(aoc_util PUBLIC src/util)
target_compile_options(aoc_util PUBLIC
  -Wall
  -Wextra
  -Wpedantic
  -fsanitize=address,undefined
  -g
)

target_link_options(aoc_util PUBLIC -fsanitize=address,undefined)

# Auto-discover days
file(GLOB DAY_FILES CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/src/day-[0-9][0-9]/*.cpp")

set(DAY_DIRS "")
foreach(f IN LISTS DAY_FILES)
  get_filename_component(d ${f} DIRECTORY)
  list(APPEND DAY_DIRS ${d})
endforeach()
list(REMOVE_DUPLICATES DAY_DIRS)
list(SORT DAY_DIRS)

set(ALL_DAYS "")
foreach(dir IN LISTS DAY_DIRS)
  get_filename_component(day ${dir} NAME)
  string(SUBSTRING ${day} 4 2 day_num)
  math(EXPR day_num "1${day_num} - 100")

  file(GLOB srcs CONFIGURE_DEPENDS "${dir}/*.cpp")
  add_executable(${day} ${srcs})
  target_link_libraries(${day} PRIVATE aoc_util)
  target_compile_definitions(${day} PRIVATE
    AOC_DAY=${day_num}
    AOC_DEFAULT_INPUT="${CMAKE_SOURCE_DIR}/inputs/${day}.txt")

  # cmake --build build --target run-day-01
  add_custom_target(run-${day}
    COMMAND ${day}
    DEPENDS ${day}
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
    USES_TERMINAL)

  list(APPEND ALL_DAYS ${day})
endforeach()

list(LENGTH ALL_DAYS n_days)
message(STATUS "AoC 2026: found ${n_days} day(s): ${ALL_DAYS}")
