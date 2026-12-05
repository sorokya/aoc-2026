#ifndef AOC_H_STRING
#define AOC_H_STRING

#include "error.h"
#include "numbers.h"

#include <stddef.h>

#define AOC_STRING_GROW 64

typedef struct AocString
{
    char *value;
    usize length;
    usize capacity;
} AocString;

typedef struct AocResultString
{
    AocError error;
    const AocString *string;
} AocResultString;

AOC_MUST_USE AocResultString aoc_string_new(void);
AOC_MUST_USE AocError aoc_string_append(AocString *string, char *source,
                                        usize length);
AOC_MUST_USE AocError aoc_string_trim(AocString *string);
AOC_MUST_USE AocError aoc_string_free(AocString **string_ptr);

#endif
