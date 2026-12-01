#include "aoc.h"

#include <stdio.h>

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

void day_01_star_01(AocReader *r)
{
    PairList list = {0};
    size_t length = 0;
    char num[10] = {0};
    size_t digit = 0;

    char end_of_number = 0;

    while (reader_read(r, &length) == AOC_OK && length != 0)
    {
        for (size_t n = 0; n < length; ++n)
        {
            char c = r->buffer[n];
            if (c == '\r' || c == '\n')
            {
                char *end;
                const long l = strtol(num, &end, 10);
                if (end == num)
                {
                    fprintf(stderr, "Failed to parse number\n");
                    return;
                }

                add_number(&list, (int)l);
                memset(num, 0, digit);
                digit = 0;

                if (r->buffer[n + 1] == '\n')
                    n++;
            }
            else
            {
                num[digit] = c;
                digit++;
            }
        }
    }

    if (digit != 0)
    {
        char *end;
        const long l = strtol(num, &end, 10);
        if (end == num)
        {
            fprintf(stderr, "Failed to parse number\n");
            return;
        }

        add_number(&list, (int)l);
    }

    if (list.length < 3)
    {
        fprintf(stderr, "List has less than 3 numbers\n");
        return;
    }

    qsort(list.pairs, list.length, sizeof(Pair), compare_occurrences_desc);

    int answer = list.pairs[0].number;
    for (size_t i = 1; i < 3; ++i)
    {
        answer *= list.pairs[i].number;
    }

    printf("Answer: %i\n", answer);
}

void day_01_star_02(AocReader *r)
{
    PairList list = {0};
    size_t length = 0;
    char num[10] = {0};
    size_t digit = 0;

    char end_of_number = 0;

    while (reader_read(r, &length) == AOC_OK && length != 0)
    {
        for (size_t n = 0; n < length; ++n)
        {
            char c = r->buffer[n];
            if (c == '\r' || c == '\n')
            {
                char *end;
                const long l = strtol(num, &end, 10);
                if (end == num)
                {
                    fprintf(stderr, "Failed to parse number\n");
                    return;
                }

                add_number(&list, (int)l);
                memset(num, 0, digit);
                digit = 0;

                if (r->buffer[n + 1] == '\n')
                    n++;
            }
            else
            {
                num[digit] = c;
                digit++;
            }
        }
    }

    if (digit != 0)
    {
        char *end;
        const long l = strtol(num, &end, 10);
        if (end == num)
        {
            fprintf(stderr, "Failed to parse number\n");
            return;
        }

        add_number(&list, (int)l);
    }

    if (list.length < 3)
    {
        fprintf(stderr, "List has less than 3 numbers\n");
        return;
    }

    qsort(list.pairs, list.length, sizeof(Pair), compare_occurrences_asc);

    int answer = list.pairs[0].number;
    for (size_t i = 1; i < 3; ++i)
    {
        answer *= list.pairs[i].number;
    }

    printf("Answer: %i\n", answer);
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
