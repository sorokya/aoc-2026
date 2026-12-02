#include "args.h"

#include "error.h"

#include <limits.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static AOC_MUST_USE AocResultArgs aoc_args_ok(const AocArgs *args)
{
    AocResultArgs result;

    result.args = args;
    result.error = aoc_ok();

    return result;
}

static AOC_MUST_USE AocResultArgs aoc_args_err(AocError error)
{
    AocResultArgs result;

    result.args = 0;
    result.error = error;

    return result;
}

AOC_MUST_USE AocResultArgs aoc_args_parse(int argc, char **argv)
{
    AocArgs *args = malloc(sizeof(AocArgs));
    if (args == NULL)
        return aoc_args_err(
            aoc_errf(AOC_OOM, "aoc_args_parse: Failed to allocate args"));

    args->input_path = NULL;
    args->day = 1;
    args->star = 1;

    for (int i = 1; i < argc; ++i)
    {
        if ((strcmp(argv[i], "--problem") == 0 || strcmp(argv[i], "-p") == 0) &&
            argc > i + 1)
        {
            const char *val = argv[i + 1];
            char *end;
            long day = strtol(val, &end, 10);
            if (end == val)
            {
                return aoc_args_err(aoc_errf(
                    AOC_INVALID_FORMAT, "Could not parse day from %s", val));
            }

            if (day > UINT8_MAX || day < 0)
            {
                return aoc_args_err(aoc_errf(AOC_INVALID_FORMAT,
                                             "Day value %li does not fit in u8",
                                             day));
            }

            if (*end != '.')
            {
                return aoc_args_err(aoc_errf(AOC_INVALID_FORMAT,
                                             "Expected . in value %s (e.g 1.1)",
                                             val));
            }

            const char *star_start = end + 1;
            long star = strtol(star_start, &end, 10);

            if (end == star_start)
            {
                return aoc_args_err(aoc_errf(AOC_INVALID_FORMAT,
                                             "Could not parse day from %s",
                                             star_start));
            }

            if (star > UINT8_MAX || star < 0)
            {
                return aoc_args_err(
                    aoc_errf(AOC_INVALID_FORMAT,
                             "Star value %li does not fit in u8", star));
            }

            args->day = (u8)day;
            args->star = (u8)star;

            i += 1;
        }
        else if (argv[i][0] != '-')
        {
            args->input_path = malloc(strlen(argv[i]) + 1);
            if (args->input_path == NULL)
            {
                return aoc_args_err(aoc_errf(
                    AOC_OOM, "aoc_args_parse: Failed to allocate input_path"));
            }

            strcpy(args->input_path, argv[i]);
        }
    }

    return aoc_args_ok(args);
}

AOC_MUST_USE AocError aoc_args_free(AocArgs **args_ptr)
{
    if (!args_ptr)
        return aoc_errf(AOC_NULL_ARGUMENT, "aoc_args_free: args_ptr is NULL");

    AocArgs *args = *args_ptr;
    if (args == NULL)
        return aoc_ok();

    free(args->input_path);
    free(args);

    *args_ptr = NULL;

    return aoc_ok();
}
