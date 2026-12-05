#ifndef AOC_H_READER
#define AOC_H_READER

#include "error.h"
#include "numbers.h"
#include "string.h"

#include <stdio.h>

#define AOC_READER_BUF_SIZE 4096

typedef struct
{
    FILE *file;
    char buffer[AOC_READER_BUF_SIZE];
    AocString *line;
    usize position;
    usize length;
} AocReader;

typedef struct AocResultReader
{
    AocError error;
    const AocReader *reader;
} AocResultReader;

typedef struct AocResultRead
{
    AocError error;
    const AocString *string;
} AocResultRead;

AOC_MUST_USE AocResultReader aoc_reader_open(const char *path);
AOC_MUST_USE AocResultRead aoc_reader_read_line(AocReader *reader);
AOC_MUST_USE AocResultRead aoc_reader_read_till(AocReader *reader,
                                                char delimiter);
AOC_MUST_USE AocError aoc_reader_close(AocReader **reader_ptr);

#endif
