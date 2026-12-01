#include "aoc.h"

#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int value_provided(int index, int argc, char *label)
{
    if (index + 1 >= argc)
    {
        fprintf(stderr, "Missing argument value for %s\n", label);
        return 1;
    }

    return 0;
}

static AocStatus parse_day_star(const char *value, int *day, int *star)
{
    if (!value)
        return AOC_PARSE_VALUE_NULL;

    if (!day)
        return AOC_PARSE_DAY_NULL;

    if (!star)
        return AOC_PARSE_STAR_NULL;

    char *end;
    long d = strtol(value, &end, 10);
    if (end == value || d < INT_MIN || d > INT_MAX || *end != '.')
        return AOC_PARSE_BAD_VAL;

    const char *star_start = end + 1;
    long s = strtol(star_start, &end, 10);

    if (end == star_start || s < INT_MIN || s > INT_MAX || *end != '\0')
        return AOC_PARSE_BAD_VAL;

    *day = (int)d;
    *star = (int)s;

    return AOC_OK;
}

AocArguments parse_arguments(int argc, char **argv)
{
    AocArguments args;
    args.status = AOC_OK;
    args.input_path = NULL;
    args.day = 1;
    args.star = 1;

    for (int i = 1; i < argc; ++i)
    {
        if ((strcmp(argv[i], "--problem") == 0 || strcmp(argv[i], "-p") == 0) &&
            value_provided(i, argc, argv[i]) == 0)
        {
            args.status = parse_day_star(argv[i + 1], &args.day, &args.star);
            if (args.status != AOC_OK)
            {
                return args;
            }
            i += 1;
        }
        else if (argv[i][0] != '-')
        {
            args.input_path = malloc(strlen(argv[i]) + 1);
            if (args.input_path == NULL)
            {
                args.status = AOC_ALLOCATION_FAIL;
                return args;
            }

            strcpy(args.input_path, argv[i]);
        }
    }

    if (args.input_path == NULL)
    {
        args.status = AOC_MISSING_INPUT;
    }

    printf("\tInput: %s, Day: %i, Star: %i\n", args.input_path, args.day,
           args.star);

    return args;
}

void handle_error(AocStatus status)
{
    assert(status != AOC_OK);
    switch (status)
    {
        case AOC_OK:
            break;
        case AOC_ALLOCATION_FAIL:
            fprintf(stderr, "Failed to allocate!\n");
            break;
        case AOC_PARSE_VALUE_NULL:
            fprintf(stderr, "parse_day_star: value was NULL\n");
            break;
        case AOC_PARSE_DAY_NULL:
            fprintf(stderr, "parse_day_star: day was NULL\n");
            break;
        case AOC_PARSE_STAR_NULL:
            fprintf(stderr, "parse_day_star: star was NULL\n");
            break;
        case AOC_PARSE_BAD_VAL:
            fprintf(stderr, "parse_day_star: invalid problem format expected "
                            "<day>.<star> (e.g 1.1)\n");
            break;
        case AOC_MISSING_INPUT:
            fprintf(stderr, "parse_arguments: input path is missing\n");
            break;
        case AOC_FOPEN_FAILED:
            fprintf(stderr, "reader_open: Failed to open input file\n");
            break;
        case AOC_FERROR:
            fprintf(stderr, "file i/o error\n");
            break;
        case AOC_READ_NULL:
            fprintf(stderr, "reader_read: Reader NULL\n");
            break;
    }
}

AocStatus reader_open(AocReader *r, const char *path)
{
    r->file = fopen(path, "rb");
    if (r->file == NULL)
        return AOC_FOPEN_FAILED;

    r->position = 0;
    r->length = 0;

    return AOC_OK;
}

AocStatus reader_read(AocReader *r, size_t *bytes_read)
{
    if (r == NULL || r->file == NULL || bytes_read == NULL)
        return AOC_READ_NULL;

    *bytes_read = fread(r->buffer, 1, sizeof r->buffer, r->file);

    return AOC_OK;
}

void reader_close(AocReader *r)
{
    if (r == NULL)
        return;

    if (r->file != NULL)
        fclose(r->file);

    r->file = NULL;
    r->position = 0;
    r->length = 0;
}
