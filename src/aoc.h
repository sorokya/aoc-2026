#ifndef AOC_H
#define AOC_H

#include "assert.h"
#include "limits.h"
#include "stdio.h"
#include "stdlib.h"
#include "string.h"

typedef enum
{
    AOC_OK = 0,
    AOC_ALLOCATION_FAIL,
    AOC_PARSE_VALUE_NULL,
    AOC_PARSE_DAY_NULL,
    AOC_PARSE_STAR_NULL,
    AOC_PARSE_BAD_VAL,
    AOC_MISSING_INPUT,
    AOC_FOPEN_FAILED,
    AOC_FERROR,
    AOC_READ_NULL,
} AocStatus;

typedef struct
{
    AocStatus status;
    int day;
    int star;
    char *input_path;
} AocArguments;

#define AOC_READER_BUF_SIZE 4096

typedef struct
{
    FILE *file;
    char buffer[AOC_READER_BUF_SIZE];
    size_t position;
    size_t length;
} AocReader;

AocArguments parse_arguments(int argc, char **argv);
void handle_error(AocStatus status);

AocStatus reader_open(AocReader *r, const char *path);
AocStatus reader_read(AocReader *r, size_t *bytes_read);
void reader_close(AocReader *r);

void day_01_star_01(AocReader *r);
void day_01_star_02(AocReader *r);

#endif
