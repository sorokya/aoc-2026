#include "aoc.h"
#include "error.h"
#include "numbers.h"
#include "reader.h"
#include "string.h"

#include <malloc/_malloc.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#define UNK 0
#define RED 1
#define ORGANGE 2
#define YELLOW 3
#define GREEN 4
#define BLUE 5
#define VIOLET 6

#define BARCODES_GROWTH 64

typedef struct Barcode
{
    u8 *value;
    usize length;
} Barcode;

typedef struct Barcodes
{
    Barcode *values;
    usize length;
    usize capacity;
} Barcodes;

typedef struct AocResultBarcodes
{
    Barcodes *barcodes;
    AocError error;
} AocResultBarcodes;

static AOC_MUST_USE AocResultBarcodes barcodes_err(AocError error)
{
    AocResultBarcodes result;
    result.error = error;
    result.barcodes = NULL;
    return result;
}

static AOC_MUST_USE AocResultBarcodes barcodes_ok(Barcodes *barcodes)
{
    AocResultBarcodes result;
    result.error = aoc_ok();
    result.barcodes = barcodes;
    return result;
}

static AOC_MUST_USE AocResultBarcodes barcodes(void)
{
    Barcodes *barcodes = malloc(sizeof(Barcodes));
    if (barcodes == NULL)
        return barcodes_err(
            aoc_errf(AOC_OOM, "barcodes: failed to allocate barcodes"));

    barcodes->length = 0;
    barcodes->capacity = BARCODES_GROWTH;
    barcodes->values = malloc(barcodes->capacity * sizeof(Barcode));

    if (barcodes->values == NULL)
    {
        free(barcodes);
        return barcodes_err(
            aoc_errf(AOC_OOM, "barcodes: failed to allocate values"));
    }

    return barcodes_ok(barcodes);
}

static u8 color_from_char(char c)
{
    switch (c)
    {
        case 'r':
            return RED;
        case 'o':
            return ORGANGE;
        case 'y':
            return YELLOW;
        case 'g':
            return GREEN;
        case 'b':
            return BLUE;
        case 'v':
            return VIOLET;
        default:
            return UNK;
    }
}

static char char_from_color(u8 c)
{
    switch (c)
    {
        case RED:
            return 'r';
        case ORGANGE:
            return 'o';
        case YELLOW:
            return 'y';
        case GREEN:
            return 'g';
        case BLUE:
            return 'b';
        case VIOLET:
            return 'v';
        default:
            return '?';
    }
}

static AOC_MUST_USE AocError barcodes_append(Barcodes *barcodes,
                                             const AocString *line)
{
    if (barcodes == NULL)
        return aoc_errf(AOC_NULL_ARGUMENT, "barcodes_append: barcodes is NULL");

    if (line == NULL)
        return aoc_errf(AOC_NULL_ARGUMENT, "barcodes_append: line is NULL");

    if (line->length == 0)
        return aoc_errf(AOC_BAD_ARGUMENT, "barcodes_append: line is empty");

    if (barcodes->length + 1 > barcodes->capacity)
    {
        usize new_cap = barcodes->capacity + BARCODES_GROWTH;
        Barcode *tmp = realloc(barcodes->values, new_cap * sizeof(Barcode));
        if (tmp == NULL)
            return aoc_errf(AOC_OOM,
                            "barcodes_append: failed to reallocate values");

        barcodes->capacity = new_cap;
        barcodes->values = tmp;
    }

    printf("Adding barcode from %s\n", line->value);

    Barcode *barcode = &barcodes->values[barcodes->length++];
    barcode->length = line->length;
    barcode->value = malloc(sizeof(u8) * barcode->length);

    if (barcode->value == NULL)
        return aoc_errf(AOC_OOM,
                        "barcodes_append: failed to allocate barcode value");

    for (usize i = 0; i < line->length; ++i)
    {
        barcode->value[i] = color_from_char(line->value[i]);
    }

    return aoc_ok();
}

static void barcodes_free(Barcodes **barcodes_ptr)
{
    if (barcodes_ptr == NULL)
        return;

    Barcodes *barcodes = *barcodes_ptr;
    if (barcodes != NULL)
    {
        for (usize i = 0; i < barcodes->length; ++i)
        {
            free(barcodes->values[i].value);
        }
        free(barcodes->values);
    }

    free(barcodes);
    *barcodes_ptr = NULL;
}

AOC_MUST_USE AocError day_04_star_01(AocReader *reader)
{
    AocResultBarcodes result_barcodes = barcodes();

    if (AOC_FAILED(result_barcodes.error))
        return aoc_context(result_barcodes.error, "day_04");

    Barcodes *barcodes = result_barcodes.barcodes;
    AocError result = aoc_ok();

    for (;;)
    {
        AocResultRead read_result = aoc_reader_read_line(reader);
        if (read_result.error.status == AOC_EOF)
            break;

        if (AOC_FAILED(read_result.error))
        {
            result = aoc_context(read_result.error, "day_04");
            goto cleanup;
        }

        AocError append_result = barcodes_append(barcodes, read_result.string);
        if (AOC_FAILED(append_result))
        {
            result = aoc_context(append_result, "day_04");
            goto cleanup;
        }
    }

    u32 total = 0;
    u8 instructions[12] = {0};

    for (usize i = 0; i < barcodes->length; ++i)
    {
        Barcode barcode = barcodes->values[i];
        printf("Barcode ");
        for (usize n = 0; n < barcode.length; ++n)
        {
            printf("%c", char_from_color(barcode.value[n]));
        }
        printf(" == ");

        for (u32 instruction_count = 1; instruction_count < 12;
             ++instruction_count)
        {
            memset(&instructions, 0, 12);
            bool match = true;
            for (usize n = 0; n < barcode.length; ++n)
            {
                u8 val = barcode.value[n];
                if (val == UNK)
                    continue;

                u8 current_instruction = instructions[n % instruction_count];
                if (current_instruction == UNK)
                {
                    instructions[n % instruction_count] = val;
                    continue;
                }

                if (current_instruction != val)
                {
                    match = false;
                    break;
                }
            }

            if (match == true)
            {
                for (usize n = 0; n < instruction_count; ++n)
                {
                    printf("%c", char_from_color(instructions[n]));
                }
                printf("\n");

                total += instruction_count;
                break;
            }
        }
    }

    printf("\nTotal instructions = %i\n", total);

cleanup:
    barcodes_free(&barcodes);

    return result;
}

AOC_MUST_USE AocError day_04_star_02(AocReader *reader)
{
    AocResultBarcodes result_barcodes = barcodes();

    if (AOC_FAILED(result_barcodes.error))
        return aoc_context(result_barcodes.error, "day_04");

    Barcodes *barcodes = result_barcodes.barcodes;
    AocError result = aoc_ok();
    AocResultString string_result = aoc_string_new();
    if (AOC_FAILED(string_result.error))
    {
        result = aoc_context(string_result.error, "day_04");
        goto cleanup;
    }

    AocString *long_barcode = (AocString *)string_result.string;

    for (;;)
    {
        AocResultRead read_result = aoc_reader_read_line(reader);
        if (read_result.error.status == AOC_EOF)
            break;

        if (AOC_FAILED(read_result.error))
        {
            result = aoc_context(read_result.error, "day_04");
            goto cleanup;
        }

        AocError append_result =
            aoc_string_append(long_barcode, read_result.string->value,
                              read_result.string->length);

        if (AOC_FAILED(append_result))
        {
            result = aoc_context(append_result, "day_04");
            goto cleanup;
        }
    }

    AocError append_result = barcodes_append(barcodes, long_barcode);
    if (AOC_FAILED(append_result))
    {
        result = append_result;
        goto cleanup;
    }

    u32 total = 0;
    u8 instructions[4096] = {0};

    for (usize i = 0; i < barcodes->length; ++i)
    {
        Barcode barcode = barcodes->values[i];
        printf("Barcode ");
        for (usize n = 0; n < barcode.length; ++n)
        {
            printf("%c", char_from_color(barcode.value[n]));
        }
        printf(" == ");

        for (u32 instruction_count = 1; instruction_count < 4096;
             ++instruction_count)
        {
            memset(&instructions, 0, 4096);
            bool match = true;
            for (usize n = 0; n < barcode.length; ++n)
            {
                u8 val = barcode.value[n];
                if (val == UNK)
                    continue;

                u8 current_instruction = instructions[n % instruction_count];
                if (current_instruction == UNK)
                {
                    instructions[n % instruction_count] = val;
                    continue;
                }

                if (current_instruction != val)
                {
                    match = false;
                    break;
                }
            }

            if (match == true)
            {
                for (usize n = 0; n < instruction_count; ++n)
                {
                    printf("%c", char_from_color(instructions[n]));
                }
                printf("\n");

                total += instruction_count;
                break;
            }
        }
    }

    printf("\nTotal instructions = %i\n", total);

cleanup:
    barcodes_free(&barcodes);

    return result;
}
