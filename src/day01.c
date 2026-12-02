#include "aoc.h"

#include <stdlib.h>
#include <string.h>

typedef struct
{
    int number;
    int occurrences;
} Pair;

typedef struct
{
    Pair *pairs;
    size_t length;
    size_t capacity;
} PairList;

void add_number(PairList *list, int number);

static int compare_occurrences_desc(const void *a, const void *b)
{
    int x = ((Pair *)a)->occurrences;
    int y = ((Pair *)b)->occurrences;
    return (x < y) - (x > y);
}

static int compare_occurrences_asc(const void *a, const void *b)
{
    int x = ((Pair *)a)->occurrences;
    int y = ((Pair *)b)->occurrences;
    return (x > y) - (x < y);
}

static AocError day_01(AocReader *reader,
                       int (*comp)(const void *, const void *))
{
    PairList list = {0};

    for (;;)
    {
        AocResultRead result = aoc_reader_read_line(reader);
        if (result.error.status == AOC_EOF)
            break;

        if (AOC_FAILED(result.error))
            return result.error;

        const AocString *line = result.string;
        char *end;
        const long l = strtol(line->value, &end, 10);
        if (end == line->value)
        {
            return aoc_errf(AOC_PARSE_FAIL,
                            "day_01: failed to parse integer from %s",
                            line->value);
        }
        add_number(&list, (int)l);
    }

    if (list.length < 3)
        return aoc_errf(AOC_BAD_INPUT, "day_01: list has less than 3 numbers");

    qsort(list.pairs, list.length, sizeof(Pair), comp);

    int answer = list.pairs[0].number;
    for (size_t i = 1; i < 3; ++i)
    {
        answer *= list.pairs[i].number;
    }

    printf("Answer: %i\n", answer);

    return aoc_ok();
}

AOC_MUST_USE AocError day_01_star_01(AocReader *reader)
{
    return day_01(reader, compare_occurrences_desc);
}

AOC_MUST_USE AocError day_01_star_02(AocReader *reader)
{
    return day_01(reader, compare_occurrences_asc);
}

void add_number(PairList *list, int number)
{
    if (list == NULL)
    {
        fprintf(stderr, "add_number: list is NULL\n");
        return;
    }

    for (size_t i = 0; i < list->length; ++i)
    {
        if (list->pairs[i].number == number)
        {
            list->pairs[i].occurrences++;
            return;
        }
    }

    if (list->capacity <= list->length)
    {
        if (list->capacity == 0)
        {
            list->capacity = 10;
            list->pairs = malloc(list->capacity * sizeof(Pair));
            if (list->pairs == NULL)
            {
                fprintf(stderr, "add_number: Failed to allocate pairs\n");
                return;
            }
        }
        else
        {
            list->capacity += 10;
            list->pairs = realloc(list->pairs, list->capacity * sizeof(Pair));
            if (list->pairs == NULL)
            {
                fprintf(stderr, "add_number: Failed to realloc pairs\n");
                return;
            }
        }
    }

    Pair p;
    p.number = number;
    p.occurrences = 1;
    list->pairs[list->length] = p;
    list->length++;
}
