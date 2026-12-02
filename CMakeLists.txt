cmake_minimum_required(VERSION 3.16)
project(aoc C)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

file(GLOB SRC_FILES src/day*.c)
add_executable(aoc
    src/main.c
    src/args.c
    src/reader.c
    src/error.c
    src/string.c
    ${SRC_FILES}
)

target_compile_options(aoc PRIVATE
    -Wall -Wextra -Wpedantic -Wconversion -Wshadow
    -Wstrict-prototypes -Wmissing-prototypes -Wvla
)

