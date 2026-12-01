#include "aoc.h"
#include "stdio.h"

#include <stdlib.h>

int main(int argc, char **argv)
{
    printf("Advent of Code 2026!!!! C99 Edition!!!!\n\n");

    AocArguments args = parse_arguments(argc, argv);
    if (args.status != AOC_OK)
    {
        handle_error(args.status);
        return 1;
    }

    AocReader reader = {0};
    AocStatus status = reader_open(&reader, args.input_path);
    if (status != AOC_OK)
    {
        handle_error(status);
        return 1;
    }

    if (args.day == 1 && args.star == 1)
        day_01_star_01(&reader);

    if (args.day == 1 && args.star == 2)
        day_01_star_02(&reader);

    if (args.input_path != NULL)
    {
        free(args.input_path);
    }

    reader_close(&reader);

    return 0;
}
