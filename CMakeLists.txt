cmake_minimum_required(VERSION 3.10)
project(aoc C)

add_executable(aoc
  src/main.c
  src/aoc.c
  src/day01.c
)

set_target_properties(aoc PROPERTIES
  C_STANDARD 99
  C_STANDARD_REQUIRED ON
)

