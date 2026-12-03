#include "aoc.h"
#include "error.h"
#include "numbers.h"
#include "reader.h"
#include "string.h"

#include <stdbool.h>
#include <stdlib.h>

#define FOREST_GROWTH 64

typedef struct Coord
{
    i32 x;
    i32 y;
} Coord;

static Coord coord(i32 x, i32 y)
{
    Coord c;
    c.x = x;
    c.y = y;
    return c;
}

typedef struct Forest
{
    Coord *trees;
    usize length;
    usize capacity;
} Forest;

typedef struct AocResultForest
{
    AocError error;
    Forest *forest;
} AocResultForest;

static AOC_MUST_USE AocResultForest forest_err(AocError error)
{
    AocResultForest result;
    result.error = error;
    result.forest = NULL;
    return result;
}

static AOC_MUST_USE AocResultForest forest_ok(Forest *forest)
{
    AocResultForest result;
    result.error = aoc_ok();
    result.forest = forest;
    return result;
}

static AOC_MUST_USE AocResultForest forest(void)
{
    Forest *forest = malloc(sizeof(Forest));
    if (forest == NULL)
        return forest_err(
            aoc_errf(AOC_OOM, "forest: failed to allocate forest"));

    forest->length = 0;
    forest->capacity = FOREST_GROWTH;

    forest->trees = malloc(sizeof(Coord) * forest->capacity);
    if (forest->trees == NULL)
    {
        free(forest);
        return forest_err(
            aoc_errf(AOC_OOM, "forest: failed to allocate trees"));
    }

    return forest_ok(forest);
}

static AOC_MUST_USE AocError forest_add_tree(Forest *forest, Coord tree)
{
    if (forest == NULL)
        return aoc_errf(AOC_NULL_ARGUMENT, "forest_add_tree: forest is NULL");

    if (forest->length + 1 > forest->capacity)
    {
        usize new_cap = forest->capacity + FOREST_GROWTH;
        Coord *tmp = realloc(forest->trees, new_cap * sizeof(Coord));
        if (tmp == NULL)
            return aoc_errf(AOC_OOM, "forest_add_tree: failed to grow forest");

        forest->capacity = new_cap;
        forest->trees = tmp;
    }

    forest->trees[forest->length++] = tree;

    return aoc_ok();
}

static void forest_free(Forest **forest_ptr)
{
    if (forest_ptr == NULL)
        return;

    Forest *forest = *forest_ptr;
    if (forest != NULL)
        free(forest->trees);

    free(forest);
    *forest_ptr = NULL;
}

static AOC_MUST_USE AocResultInt forest_contains(Forest *forest, Coord *coord)
{
    if (forest == NULL)
        return aoc_int_err(
            aoc_errf(AOC_NULL_ARGUMENT, "forest_contains: forest is NULL"));

    for (usize i = 0; i < forest->length; ++i)
    {
        if (forest->trees[i].x == coord->x && forest->trees[i].y == coord->y)
            return aoc_int_ok(true);
    }

    return aoc_int_ok(false);
}

static AOC_MUST_USE AocError day_03(AocReader *reader, bool rotated)
{
    if (reader == NULL)
        return aoc_errf(AOC_NULL_ARGUMENT, "day_03: reader is NULL");

    AocResultForest forest_result = forest();

    if (AOC_FAILED(forest_result.error))
        return aoc_context(forest_result.error, "day_03");

    Forest *forest = forest_result.forest;
    AocError result = aoc_ok();

    i32 y = 0;
    for (;;)
    {
        AocResultRead read_result = aoc_reader_read_line(reader);
        if (read_result.error.status == AOC_EOF)
            break;

        if (AOC_FAILED(read_result.error))
        {
            result = aoc_context(read_result.error, "day_03");
            goto cleanup;
        }

        const AocString *line = read_result.string;
        for (usize x = 0; x < line->length; ++x)
        {
            char c = line->value[x];
            if (c == '#')
            {
                AocError error = forest_add_tree(forest, coord((i32)x, y));
                if (AOC_FAILED(error))
                {
                    result = aoc_context(error, "day_03");
                    goto cleanup;
                }
            }
        }

        ++y;
    }

    i32 squares = 0;

    for (usize i = 0; i < forest->length; ++i)
    {
        for (usize n = 0; n < forest->length; ++n)
        {
            Coord tl = forest->trees[i];
            Coord tr = forest->trees[n];

            if (tl.y == tr.y && tr.x > tl.x)
            {
                i32 side = tr.x - tl.x;

                Coord bl = coord(tl.x, tl.y + side);
                Coord br = coord(tr.x, tl.y + side);

                AocResultInt bl_result = forest_contains(forest, &bl);
                if (AOC_FAILED(bl_result.error))
                {
                    result = aoc_context(bl_result.error, "day_03");
                    goto cleanup;
                }

                AocResultInt br_result = forest_contains(forest, &br);
                if (AOC_FAILED(br_result.error))
                {
                    result = aoc_context(br_result.error, "day_03");
                    goto cleanup;
                }

                if (bl_result.value && br_result.value)
                    ++squares;
            }
            else if (rotated && tr.x > tl.x && tr.y > tl.y)
            {
                i32 dx = tr.x - tl.x;
                i32 dy = tr.y - tl.y;

                Coord bl = coord(tl.x - dy, tl.y + dx);
                Coord br = coord(tr.x - dy, tr.y + dx);

                AocResultInt bl_result = forest_contains(forest, &bl);
                if (AOC_FAILED(bl_result.error))
                {
                    result = aoc_context(bl_result.error, "day_03");
                    goto cleanup;
                }

                AocResultInt br_result = forest_contains(forest, &br);
                if (AOC_FAILED(br_result.error))
                {
                    result = aoc_context(br_result.error, "day_03");
                    goto cleanup;
                }

                if (bl_result.value && br_result.value)
                    ++squares;
            }
        }
    }

    printf("Squares: %i\n", squares);

cleanup:
    forest_free(&forest);

    return result;
}

AOC_MUST_USE AocError day_03_star_01(AocReader *reader)
{
    return day_03(reader, false);
}

AOC_MUST_USE AocError day_03_star_02(AocReader *reader)
{
    return day_03(reader, true);
}
