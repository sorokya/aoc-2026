#include "aoc.h"
#include "stdio.h"

int main(int argc, char **argv)
{
    printf("Advent of Code 2026!!!! C99 Edition!!!!\n\n");

    AocArguments args = parse_arguments(argc, argv);
    if (args.status != AOC_OK)
    {
        handle_error(args.status);
        return 1;
    }

    if (args.input_path != NULL)
    {
        free(args.input_path);
    }

    return 0;
}
