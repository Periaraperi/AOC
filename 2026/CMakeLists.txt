cmake_minimum_required(VERSION 3.20)

project(aoc2026)
set (CMAKE_EXPORT_COMPILE_COMMANDS ON)

set (CMAKE_CXX_STANDARD 23)

add_executable(d1p1 day1/part1.cpp)

add_executable(d2p1 day2/part1.cpp)
add_executable(d2p2 day2/part2.cpp)

add_executable(d3p1 day3/part1.cpp)
add_executable(d3p2 day3/part2.cpp)
add_executable(d3simplified day3/simplified.cpp)

add_executable(d4p1 day4/part1.cpp)
add_executable(d4p2 day4/part2.cpp)

add_executable(d5p1 day5/part1.cpp)
add_executable(d5p2 day5/part2.cpp)

add_executable(d6p1 day6/part1.cpp)
add_executable(d6p2 day6/part2.cpp)

add_executable(d7p1 day7/part1.cpp)
