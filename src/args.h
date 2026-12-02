#ifndef AOC_H_ARGS
#define AOC_H_ARGS

#include "error.h"
#include "numbers.h"

#include <stddef.h>
#include <stdint.h>

typedef struct AocArgs
{
    u8 day;
    u8 star;
    char *input_path;
} AocArgs;

typedef struct AocArgsResult
{
    const AocArgs *args;
    AocError error;
} AocResultArgs;

AOC_MUST_USE AocResultArgs aoc_args_ok(const AocArgs *args);
AOC_MUST_USE AocResultArgs aoc_args_err(AocError err);
AOC_MUST_USE AocResultArgs aoc_args_parse(usize argc, const char **argv);
AOC_MUST_USE AocError aoc_args_free(AocArgs *args);

#endif
