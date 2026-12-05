#include "string.h"

#include "error.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static AOC_MUST_USE AocResultString aoc_string_err(AocError error)
{
    AocResultString result;

    result.error = error;
    result.string = NULL;

    return result;
}

static AOC_MUST_USE AocResultString aoc_string_ok(const AocString *string)
{
    AocResultString result;

    result.error = aoc_ok();
    result.string = string;

    return result;
}

AOC_MUST_USE AocResultString aoc_string_new(void)
{
    AocString *string = malloc(sizeof(AocString));
    if (string == NULL)
        return aoc_string_err(
            aoc_errf(AOC_OOM, "aoc_string_new: failed to allocate string"));

    string->length = 0;
    string->capacity = AOC_STRING_GROW;
    string->value = malloc(string->capacity);

    if (string->value == NULL)
        return aoc_string_err(aoc_errf(
            AOC_OOM, "aoc_string_new: failed to allocate string value"));

    return aoc_string_ok(string);
}

AOC_MUST_USE AocError aoc_string_append(AocString *string, char *source,
                                        usize length)
{
    if (string == NULL)
        return aoc_errf(AOC_NULL_ARGUMENT, "aoc_string_append: string is NULL");

    if (source == NULL)
        return aoc_errf(AOC_NULL_ARGUMENT, "aoc_string_append: source is NULL");

    if (length == 0)
        return aoc_errf(AOC_BAD_ARGUMENT, "aoc_string_append: length is 0");

    usize required = string->length + length + 1;
    if (required > string->capacity)
    {
        usize new_capacity = string->capacity;
        while (new_capacity < required)
            new_capacity += AOC_STRING_GROW;

        char *tmp = realloc(string->value, new_capacity);
        if (tmp == NULL)
            return aoc_errf(AOC_OOM,
                            "aoc_string_append: failed to reallocate string");

        string->value = tmp;
    }

    memcpy(string->value + string->length, source, length);
    string->length += length;
    string->value[string->length] = '\0';

    return aoc_ok();
}

AOC_MUST_USE AocError aoc_string_trim(AocString *string)
{
    if (string == NULL || string->value == NULL)
        return aoc_errf(AOC_NULL_ARGUMENT,
                        "aoc_string_trim: null string or value");

    usize start = 0;
    usize end = string->length;

    while (start < end && isspace((unsigned char)string->value[start]))
    {
        ++start;
    }

    while (end > start && isspace((unsigned char)string->value[end - 1]))
    {
        --end;
    }

    usize trimmed_length = end - start;

    if (start > 0)
        memmove(string->value, string->value + start, trimmed_length);

    string->value[trimmed_length] = '\0';
    string->length = trimmed_length;

    return aoc_ok();
}

AOC_MUST_USE AocError aoc_string_free(AocString **string_ptr)
{
    if (string_ptr == NULL)
        return aoc_errf(AOC_NULL_ARGUMENT,
                        "aoc_string_free: string_ptr is NULL");

    AocString *string = *string_ptr;
    if (string == NULL)
        return aoc_ok();

    free(string->value);
    free(string);
    *string_ptr = NULL;

    return aoc_ok();
}
