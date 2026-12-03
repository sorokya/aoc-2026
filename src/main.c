#include "aoc.h"
#include "args.h"
#include "error.h"

#include <stdio.h>
#include <stdlib.h>

static void log_error(AocError err)
{
    fprintf(stderr, "%s: %s \n", aoc_status_name(err.status),
            err.details[0] == '\0' ? "" : err.details);
}

int main(int argc, char **argv)
{
    printf("Advent of Code 2026!!!! C99 Edition!!!!\n\n");

    AocResultArgs args_result = aoc_args_parse(argc, argv);
    if (AOC_FAILED(args_result.error))
        goto cleanup;

    AocArgs *args = (AocArgs *)args_result.args;

    AocResultReader reader_result = aoc_reader_open(args->input_path);
    if (AOC_FAILED(reader_result.error))
        goto cleanup;

    AocReader *reader = (AocReader *)reader_result.reader;
    AocError err = aoc_ok();

    if (args->day == 1 && args->star == 1)
        err = day_01_star_01(reader);

    if (args->day == 1 && args->star == 2)
        err = day_01_star_02(reader);

    if (args->day == 2 && args->star == 1)
        err = day_02_star_01(reader);

    if (args->day == 2 && args->star == 2)
        err = day_02_star_02(reader);

    if (args->day == 3 && args->star == 1)
        err = day_03_star_01(reader);

cleanup:
    if (AOC_FAILED(err))
    {
        log_error(err);
    }

    err = aoc_args_free(&args);
    if (AOC_FAILED(err))
    {
        log_error(err);
    }

    err = aoc_reader_close(&reader);
    if (AOC_FAILED(err))
    {
        log_error(err);
    }

    if (AOC_FAILED(err))
        return 1;

    return 0;
}

