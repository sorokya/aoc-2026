#include "aoc.h"
#include "error.h"
#include "reader.h"
#include "string.h"

#include <stdbool.h>

static inline AocResultInt color_to_val(char c)
{
    switch (c)
    {
        case 'r':
            return aoc_int_ok(0);
        case 'o':
            return aoc_int_ok(1);
        case 'y':
            return aoc_int_ok(2);
        case 'g':
            return aoc_int_ok(3);
        case 'b':
            return aoc_int_ok(4);
        case 'v':
            return aoc_int_ok(5);
    }

    return aoc_int_err(
        aoc_errf(AOC_PARSE_FAIL, "color_to_val: Unexpected char %c", c));
}

AOC_MUST_USE AocError day_02_star_01(AocReader *reader)
{
    if (reader == NULL)
        return aoc_errf(AOC_NULL_ARGUMENT, "day_02: reader is NULL");

    AocResultRead result = aoc_reader_read_line(reader);
    if (AOC_FAILED(result.error))
        return result.error;

    const AocString *line = result.string;
    if (line->length == 0)
        return aoc_errf(AOC_BAD_INPUT, "day_02: input is blank");

    i32 color = 0;
    i32 distance = 0;

    for (usize i = 0; i < line->length; ++i)
    {
        AocResultInt result_int = color_to_val(line->value[i]);
        if (AOC_FAILED(result_int.error))
            return result_int.error;

        i32 next_color = result_int.value;
        i32 counter = 0;

        if (color == next_color)
        {
            color = color + 1 % 6;
            ++counter;
        }

        while (color != next_color)
        {
            color = (color + 1) % 6;
            ++counter;
        }

        distance += counter;
    }

    printf("Answer: %i\n", distance);

    return aoc_ok();
}

AOC_MUST_USE AocError day_02_star_02(AocReader *reader)
{
    if (reader == NULL)
        return aoc_errf(AOC_NULL_ARGUMENT, "day_02: reader is NULL");

    AocResultRead result = aoc_reader_read_line(reader);
    if (AOC_FAILED(result.error))
        return result.error;

    AocString *line = (AocString *)result.string;
    if (line->length == 0)
        return aoc_errf(AOC_BAD_INPUT, "day_02: input is blank");

    i32 color = 0;
    i32 distance = 0;

    AocResultInt result_int;

    for (usize i = 0; i < line->length; ++i)
    {
        i32 best_color = color;
        bool found = false;
        usize found_index = i;
        while (!found && i < line->length - 1)
        {
            for (usize n = i; n < line->length; ++n)
            {
                result_int = color_to_val(line->value[n]);
                if (AOC_FAILED(result_int.error))
                    return result_int.error;

                i32 next_color = result_int.value;
                if (next_color == best_color)
                {
                    found = true;
                    found_index = n;
                    break;
                }
            }

            --best_color;
            if (best_color < 0)
                best_color = 5;
        }

        // swap next with best
        if (found_index != i)
        {
            char tmp = line->value[i];
            line->value[i] = line->value[found_index];
            line->value[found_index] = tmp;
        }

        result_int = color_to_val(line->value[i]);
        if (AOC_FAILED(result_int.error))
            return result_int.error;

        i32 next_color = result_int.value;
        i32 counter = 0;

        if (color == next_color)
        {
            color = color + 1 % 6;
            ++counter;
        }

        while (color != next_color)
        {
            color = (color + 1) % 6;
            ++counter;
        }

        distance += counter;
    }

    printf("Answer: %i\n", distance);

    return aoc_ok();
}
