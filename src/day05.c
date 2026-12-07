#include "aoc.h"
#include "error.h"
#include "reader.h"
#include "string.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum InstructionType
{
    INSTR_NUM = 0,
    INSTR_MUL = 1,
    INSTR_DIV = 2,
    INSTR_REPL = 3,
    INSTR_OCT = 4,
    INSTR_BKSP = 5,
} InstructionType;

typedef struct Instruction
{
    InstructionType type;
    u8 params[2];
} Instruction;

typedef struct Microwave
{
    Instruction *instructions;
    usize instruction_length;
    usize instruction_capacity;
    u32 value;
    char value_buf[32];
} Microwave;

typedef struct AocResultMicrowave
{
    AocError error;
    Microwave *microwave;
} AocResultMicrowave;

static AOC_MUST_USE AocResultMicrowave microwave_err(AocError error)
{
    AocResultMicrowave result;
    result.error = error;
    result.microwave = NULL;
    return result;
}

static AOC_MUST_USE AocResultMicrowave microwave_ok(Microwave *microwave)
{
    AocResultMicrowave result;
    result.error = aoc_ok();
    result.microwave = microwave;
    return result;
}

#define MICROWAVE_GROW 10
#define MAX_PRESSES 3
#define MAX_VALUE 9999
#define VALUE_COUNT 10000

static AOC_MUST_USE AocResultMicrowave microwave_new(void)
{
    Microwave *microwave = malloc(sizeof(Microwave));
    if (microwave == NULL)
        return microwave_err(
            aoc_errf(AOC_OOM, "microwave_new: failed to allocate microwave"));

    microwave->instruction_length = 0;
    microwave->instruction_capacity = MICROWAVE_GROW;
    microwave->instructions =
        malloc(sizeof(Instruction) * microwave->instruction_capacity);
    microwave->value = 0;
    microwave->value_buf[0] = '0';
    microwave->value_buf[1] = '\0';

    if (microwave->instructions == NULL)
    {
        free(microwave);
        return microwave_err(aoc_errf(
            AOC_OOM, "microwave_new: failed to allocate instructions"));
    }

    return microwave_ok(microwave);
}

static void microwave_reset(Microwave *microwave)
{
    if (microwave == NULL)
        return;

    microwave->value = 0;
    microwave->value_buf[0] = '0';
    microwave->value_buf[1] = '\0';
}

static void microwave_free(Microwave **microwave_ptr)
{
    if (microwave_ptr == NULL)
        return;

    Microwave *microwave = *microwave_ptr;
    if (microwave != NULL)
    {
        free(microwave->instructions);
    }

    free(microwave);
}

static AOC_MUST_USE AocError microwave_ensure_space(Microwave *microwave)
{
    if (microwave->instruction_length < microwave->instruction_capacity)
        return aoc_ok();

    usize new_capacity = microwave->instruction_capacity + MICROWAVE_GROW;
    Instruction *tmp =
        realloc(microwave->instructions, new_capacity * sizeof(Instruction));
    if (tmp == NULL)
        return aoc_errf(
            AOC_OOM, "microwave_ensure_space: failed to realloc instructions");

    microwave->instructions = tmp;
    microwave->instruction_capacity = new_capacity;
    return aoc_ok();
}

static AOC_MUST_USE AocError microwave_parse_instructions(Microwave *microwave,
                                                          AocReader *reader)
{
    for (;;)
    {
        AocResultRead read_result = aoc_reader_read_till(reader, ' ');
        if (read_result.error.status == AOC_EOF)
            break;

        if (AOC_FAILED(read_result.error))
            return aoc_context(read_result.error,
                               "microwave_parse_instructions");

        AocError realloc_result = microwave_ensure_space(microwave);
        if (AOC_FAILED(realloc_result))
            return aoc_context(realloc_result, "microwave_parse_instructions");

        AocString *instruction_str = (AocString *)read_result.string;
        AocError trim_result = aoc_string_trim(instruction_str);
        if (AOC_FAILED(trim_result))
            return aoc_context(trim_result, "microwave_parse_instructions");

        if (instruction_str->value[0] != '[' ||
            instruction_str->value[instruction_str->length - 1] != ']')
            return aoc_errf(AOC_BAD_INPUT,
                            "microwave_parse_instructions: invalid instruction "
                            "\"%s\" missing wrapping []",
                            instruction_str->value);

        Instruction *instruction =
            &microwave->instructions[microwave->instruction_length++];

        if (instruction_str->length == 3)
        {
            char *start = instruction_str->value + 1;
            char *end;
            long l = strtol(start, &end, 10);
            if (start == end)
                return aoc_errf(
                    AOC_BAD_INPUT,
                    "microwave_parse_instructions: failed to parse int from %s",
                    start);

            instruction->type = INSTR_NUM;
            instruction->params[0] = (u8)l;
            instruction->params[1] = 0;
            continue;
        }

        if (instruction_str->value[1] == '*' && instruction_str->length > 2)
        {
            char *start = instruction_str->value + 2;
            char *end;
            long l = strtol(start, &end, 10);
            if (start == end)
                return aoc_errf(
                    AOC_BAD_INPUT,
                    "microwave_parse_instructions: failed to parse int from %s",
                    start);

            instruction->type = INSTR_MUL;
            instruction->params[0] = (u8)l;
            instruction->params[1] = 0;
            continue;
        }

        if (instruction_str->value[1] == '/' && instruction_str->length > 2)
        {
            char *start = instruction_str->value + 2;
            char *end;
            long l = strtol(start, &end, 10);
            if (start == end)
                return aoc_errf(
                    AOC_BAD_INPUT,
                    "microwave_parse_instructions: failed to parse int from %s",
                    start);

            instruction->type = INSTR_DIV;
            instruction->params[0] = (u8)l;
            instruction->params[1] = 0;
            continue;
        }

        if (instruction_str->length > 3 && instruction_str->value[2] == '-' &&
            instruction_str->value[3] == '>')
        {
            char *start = instruction_str->value + 1;
            char *end;
            long l = strtol(start, &end, 10);
            if (start == end)
                return aoc_errf(
                    AOC_BAD_INPUT,
                    "microwave_parse_instructions: failed to parse int from %s",
                    start);

            u8 from = (u8)l;

            start = instruction_str->value + 4;
            l = strtol(start, &end, 10);
            if (start == end)
                return aoc_errf(
                    AOC_BAD_INPUT,
                    "microwave_parse_instructions: failed to parse int from %s",
                    start);

            instruction->type = INSTR_REPL;
            instruction->params[0] = from;
            instruction->params[1] = (u8)l;
            continue;
        }

        if (instruction_str->value[1] == 'o')
        {
            instruction->type = INSTR_OCT;
            continue;
        }

        if (instruction_str->value[1] == 'b')
        {
            instruction->type = INSTR_BKSP;
            continue;
        }

        return aoc_errf(AOC_BAD_INPUT,
                        "microwave_parse_instructions: unknown instruction %s",
                        instruction_str->value);
    }

    return aoc_ok();
}

static AOC_MUST_USE AocError microwave_exec_num(Microwave *microwave, u8 num)
{
    if (microwave == NULL)
        return aoc_errf(AOC_NULL_ARGUMENT,
                        "microwave_exec_num: microwave is NULL");

    if (microwave->value == 0)
    {
        microwave->value = num;
        microwave->value_buf[0] = num + '0';
        microwave->value_buf[1] = '\0';
    }
    else
    {
        usize length = strlen(microwave->value_buf);
        i32 written = snprintf(microwave->value_buf + length,
                               sizeof microwave->value_buf - length, "%u", num);

        if (written < 0 ||
            (usize)written >= sizeof microwave->value_buf - length)
            return aoc_errf(AOC_PARSE_FAIL,
                            "microwave_exec_num: failed to append to buffer");

        char *end;
        long l = strtol(microwave->value_buf, &end, 10);
        if (microwave->value_buf == end)
            return aoc_errf(AOC_PARSE_FAIL,
                            "microwave_exec_num: failed to parse new value");

        microwave->value = (u32)l;
    }

    return aoc_ok();
}

static AOC_MUST_USE AocError microwave_exec_mul(Microwave *microwave, u8 num)
{
    if (microwave == NULL)
        return aoc_errf(AOC_NULL_ARGUMENT,
                        "microwave_exec_mul: microwave is NULL");

    microwave->value *= num;

    i32 written = snprintf(microwave->value_buf, sizeof microwave->value_buf,
                           "%u", microwave->value);

    if (written < 0 || (usize)written >= sizeof microwave->value_buf)
        return aoc_errf(AOC_PARSE_FAIL,
                        "microwave_exec_mul: failed to append to buffer");

    return aoc_ok();
}

static AOC_MUST_USE AocError microwave_exec_div(Microwave *microwave, u8 num)
{
    if (microwave == NULL)
        return aoc_errf(AOC_NULL_ARGUMENT,
                        "microwave_exec_div: microwave is NULL");

    microwave->value /= num;

    i32 written = snprintf(microwave->value_buf, sizeof microwave->value_buf,
                           "%u", microwave->value);

    if (written < 0 || (usize)written >= sizeof microwave->value_buf)
        return aoc_errf(AOC_PARSE_FAIL,
                        "microwave_exec_mul: failed to append to buffer");

    return aoc_ok();
}

static AOC_MUST_USE AocError microwave_exec_repl(Microwave *microwave, u8 find,
                                                 u8 replace)
{
    if (microwave == NULL)
        return aoc_errf(AOC_NULL_ARGUMENT,
                        "microwave_exec_repl: microwave is NULL");

    for (usize i = 0; i < strlen(microwave->value_buf); ++i)
    {
        u8 value = (u8)(microwave->value_buf[i] - '0');
        if (value == find)
        {
            microwave->value_buf[i] = replace + '0';
        }
    }

    char *end;
    long l = strtol(microwave->value_buf, &end, 10);
    if (microwave->value_buf == end)
        return aoc_errf(AOC_PARSE_FAIL,
                        "microwave_exec_repl: failed to parse value");

    microwave->value = (u32)l;

    i32 written = snprintf(microwave->value_buf, sizeof microwave->value_buf,
                           "%u", microwave->value);
    if (written < 0 || (usize)written >= sizeof microwave->value_buf)
        return aoc_errf(AOC_PARSE_FAIL,
                        "microwave_exec_repl: failed to append to buffer");

    return aoc_ok();
}

static AOC_MUST_USE AocError microwave_exec_oct(Microwave *microwave)
{
    if (microwave == NULL)
        return aoc_errf(AOC_NULL_ARGUMENT,
                        "microwave_exec_oct: microwave is NULL");

    i32 written = snprintf(microwave->value_buf, sizeof microwave->value_buf,
                           "%o", microwave->value);
    if (written < 0 || (usize)written >= sizeof microwave->value_buf)
        return aoc_errf(AOC_PARSE_FAIL,
                        "microwave_exec_oct: failed to append to buffer");

    char *end;
    long l = strtol(microwave->value_buf, &end, 10);
    if (microwave->value_buf == end)
        return aoc_errf(AOC_PARSE_FAIL,
                        "microwave_exec_repl: failed to parse value");

    microwave->value = (u32)l;

    return aoc_ok();
}

static AOC_MUST_USE AocError microwave_exec_bksp(Microwave *microwave)
{
    if (microwave == NULL)
        return aoc_errf(AOC_NULL_ARGUMENT,
                        "microwave_exec_bksp: microwave is NULL");

    usize length = strlen(microwave->value_buf);
    if (length <= 1)
    {
        microwave->value = 0;
        microwave->value_buf[0] = '0';
        microwave->value_buf[1] = '\0';
        return aoc_ok();
    }

    microwave->value_buf[length - 1] = '\0';

    char *end;
    long l = strtol(microwave->value_buf, &end, 10);
    if (microwave->value_buf == end)
        return aoc_errf(AOC_PARSE_FAIL,
                        "microwave_exec_bksp: failed to parse value");

    microwave->value = (u32)l;

    return aoc_ok();
}

static AOC_MUST_USE AocError microwave_apply(Microwave *microwave,
                                             const Instruction *instruction)
{
    if (microwave == NULL)
        return aoc_errf(AOC_NULL_ARGUMENT,
                        "microwave_apply: microwave is NULL");

    switch (instruction->type)
    {
        case INSTR_NUM:
            return microwave_exec_num(microwave, instruction->params[0]);
        case INSTR_MUL:
            return microwave_exec_mul(microwave, instruction->params[0]);
        case INSTR_DIV:
            return microwave_exec_div(microwave, instruction->params[0]);
        case INSTR_REPL:
            return microwave_exec_repl(microwave, instruction->params[0],
                                       instruction->params[1]);
        case INSTR_OCT:
            return microwave_exec_oct(microwave);
        case INSTR_BKSP:
            return microwave_exec_bksp(microwave);
    }

    return aoc_ok();
}

static AOC_MUST_USE AocError
microwave_apply_value(Microwave *microwave, u32 value,
                      const Instruction *instruction, u32 *result)
{
    if (microwave == NULL)
        return aoc_errf(AOC_NULL_ARGUMENT,
                        "microwave_apply_value: microwave is NULL");

    if (result == NULL)
        return aoc_errf(AOC_NULL_ARGUMENT,
                        "microwave_apply_value: result is NULL");

    microwave->value = value;

    i32 written = snprintf(microwave->value_buf, sizeof microwave->value_buf,
                           "%u", value);
    if (written < 0 || (usize)written >= sizeof microwave->value_buf)
        return aoc_errf(AOC_PARSE_FAIL,
                        "microwave_apply_value: failed to format value");

    AocError apply_result = microwave_apply(microwave, instruction);
    if (AOC_FAILED(apply_result))
        return aoc_context(apply_result, "microwave_apply_value");

    *result = microwave->value;

    return aoc_ok();
}

static AOC_MUST_USE AocError microwave_run(Microwave *microwave,
                                           const usize *buttons, usize length)
{
    microwave_reset(microwave);

    for (usize i = 0; i < length; ++i)
    {
        AocError result =
            microwave_apply(microwave, &microwave->instructions[buttons[i]]);
        if (AOC_FAILED(result))
            return result;
    }

    return aoc_ok();
}

static int compare_u32(const void *left, const void *right)
{
    u32 a = *(const u32 *)left;
    u32 b = *(const u32 *)right;
    return (a > b) - (a < b);
}

#define DEBUG 0

AOC_MUST_USE AocError day_05_star_01(AocReader *reader)
{
    AocError result = aoc_ok();
    AocResultMicrowave microwave_result = microwave_new();
    if (AOC_FAILED(microwave_result.error))
        return aoc_context(microwave_result.error, "day_05");

    Microwave *microwave = microwave_result.microwave;
    u32 *values = NULL;
    AocError parse_result = microwave_parse_instructions(microwave, reader);
    if (AOC_FAILED(parse_result))
    {
        result = parse_result;
        goto cleanup;
    }

    if (DEBUG)
    {
        for (usize i = 0; i < microwave->instruction_length; ++i)
        {
            printf("Instruction %i, %i, %i\n", microwave->instructions[i].type,
                   microwave->instructions[i].params[0],
                   microwave->instructions[i].params[1]);
        }
    }

    usize button_count = microwave->instruction_length;
    usize capacity = 0;
    usize level = 1;

    for (usize depth = 0; depth <= MAX_PRESSES; ++depth)
    {
        capacity += level;
        level *= button_count;
    }

    values = malloc(sizeof(u32) * capacity);
    if (values == NULL)
    {
        result = aoc_errf(AOC_OOM, "day_05_star_01: failed to allocate values");
        goto cleanup;
    }

    usize value_length = 0;
    usize buttons[MAX_PRESSES];

    values[value_length++] = microwave->value;

    for (usize i = 0; i < button_count; ++i)
    {
        buttons[0] = i;

        AocError run_result = microwave_run(microwave, buttons, 1);
        if (AOC_FAILED(run_result))
        {
            result = run_result;
            goto cleanup;
        }

        values[value_length++] = microwave->value;

        for (usize j = 0; j < button_count; ++j)
        {
            buttons[1] = j;

            run_result = microwave_run(microwave, buttons, 2);
            if (AOC_FAILED(run_result))
            {
                result = run_result;
                goto cleanup;
            }

            values[value_length++] = microwave->value;

            for (usize k = 0; k < button_count; ++k)
            {
                buttons[2] = k;

                run_result = microwave_run(microwave, buttons, 3);
                if (AOC_FAILED(run_result))
                {
                    result = run_result;
                    goto cleanup;
                }

                values[value_length++] = microwave->value;
            }
        }
    }

    qsort(values, value_length, sizeof(u32), compare_u32);

    u64 total = 0;
    for (usize i = 0; i < value_length; ++i)
    {
        if (i == 0 || values[i] != values[i - 1])
            total += values[i];
    }

    printf("Answer: %llu\n", (unsigned long long)total);

cleanup:
    free(values);
    microwave_free(&microwave);
    return result;
}

AOC_MUST_USE AocError day_05_star_02(AocReader *reader)
{
    AocError result = aoc_ok();
    AocResultMicrowave microwave_result = microwave_new();
    if (AOC_FAILED(microwave_result.error))
        return aoc_context(microwave_result.error, "day_05");

    Microwave *microwave = microwave_result.microwave;
    bool *visited = NULL;
    u32 *queue = NULL;
    AocError parse_result = microwave_parse_instructions(microwave, reader);
    if (AOC_FAILED(parse_result))
    {
        result = parse_result;
        goto cleanup;
    }

    visited = calloc(VALUE_COUNT, sizeof(bool));
    if (visited == NULL)
    {
        result =
            aoc_errf(AOC_OOM, "day_05_star_02: failed to allocate visited");
        goto cleanup;
    }

    queue = malloc(sizeof(u32) * VALUE_COUNT);
    if (queue == NULL)
    {
        result = aoc_errf(AOC_OOM, "day_05_star_02: failed to allocate queue");
        goto cleanup;
    }

    usize head = 0;
    usize tail = 0;
    u64 total = 0;

    visited[0] = true;
    queue[tail++] = 0;

    while (head < tail)
    {
        u32 value = queue[head++];
        total += value;

        for (usize i = 0; i < microwave->instruction_length; ++i)
        {
            u32 next = 0;
            AocError apply_result = microwave_apply_value(
                microwave, value, &microwave->instructions[i], &next);
            if (AOC_FAILED(apply_result))
            {
                result = apply_result;
                goto cleanup;
            }

            if (next > MAX_VALUE)
                continue;

            if (!visited[next])
            {
                visited[next] = true;
                queue[tail++] = next;
            }
        }
    }

    printf("Answer: %llu\n", (unsigned long long)total);

cleanup:
    free(queue);
    free(visited);
    microwave_free(&microwave);
    return result;
}
