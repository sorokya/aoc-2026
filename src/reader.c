#include "reader.h"

#include "error.h"
#include "string.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

static AOC_MUST_USE AocResultReader aoc_reader_ok(const AocReader *reader)
{
    AocResultReader result;

    result.reader = reader;
    result.error = aoc_ok();

    return result;
}

static AOC_MUST_USE AocResultReader aoc_reader_err(AocError error)
{
    AocResultReader result;

    result.reader = NULL;
    result.error = error;

    return result;
}

static AOC_MUST_USE AocResultRead aoc_read_ok(const AocString *string)
{
    AocResultRead result;

    result.string = string;
    result.error = aoc_ok();

    return result;
}

static AOC_MUST_USE AocResultRead aoc_read_err(AocError error)
{
    AocResultRead result;

    result.string = NULL;
    result.error = error;

    return result;
}

AOC_MUST_USE AocResultReader aoc_reader_open(const char *path)
{
    if (path == NULL)
        return aoc_reader_err(
            aoc_errf(AOC_NULL_ARGUMENT, "aoc_reader_open: path is NULL"));

    AocReader *r = malloc(sizeof(AocReader));
    if (r == NULL)
        return aoc_reader_err(
            aoc_errf(AOC_OOM, "aoc_reader_open: failed to allocate reader"));

    r->file = fopen(path, "rb");
    if (r->file == NULL)
        return aoc_reader_err(aoc_errf(
            AOC_IO, "aoc_reader_open: failed to open file at %s", path));

    r->position = 0;
    r->length = 0;

    return aoc_reader_ok(r);
}

static AOC_MUST_USE AocError reader_next_chunk(AocReader *reader)
{
    if (reader == NULL)
        return aoc_errf(AOC_NULL_ARGUMENT, "reader_next_chunk: reader is NULL");

    reader->position = 0;
    reader->length =
        fread(reader->buffer, 1, sizeof reader->buffer, reader->file);

    if (reader->length > 0)
        return aoc_ok();

    if (ferror(reader->file))
        return aoc_errf(AOC_IO, "reader_next_chunk: read failed");

    if (feof(reader->file))
        return aoc_err(AOC_EOF);

    return aoc_errf(AOC_IO,
                    "reader_next_chunk: read returned no data without EOF");
}

AOC_MUST_USE AocResultRead aoc_reader_read_line(AocReader *reader)
{
    if (reader == NULL)
        return aoc_read_err(aoc_errf(AOC_NULL_ARGUMENT,
                                     "aoc_reader_read_line: reader is NULL"));

    if (reader->line == NULL)
    {
        AocResultString result = aoc_string_new();
        if (AOC_FAILED(result.error))
            return aoc_read_err(result.error);

        reader->line = (AocString *)result.string;
    }
    else
    {
        reader->line->length = 0;
        reader->line->value[0] = '\0';
    }

    bool pending_cr = false;

    for (;;)
    {
        if (reader->position == reader->length)
        {
            AocError err = reader_next_chunk(reader);
            if (AOC_FAILED(err))
            {
                if (err.status != AOC_EOF)
                    return aoc_read_err(err);

                if (pending_cr || reader->line->length > 0)
                    return aoc_read_ok(reader->line);

                return aoc_read_err(err);
            }
        }

        if (pending_cr)
        {
            pending_cr = false;

            if (reader->buffer[reader->position] == '\n')
                ++reader->position;

            return aoc_read_ok(reader->line);
        }

        usize start = reader->position;

        while (reader->position < reader->length)
        {
            char c = reader->buffer[reader->position];
            if (c == '\r' || c == '\n')
                break;

            ++reader->position;
        }

        usize run_length = reader->position - start;
        if (run_length > 0)
        {
            AocError err = aoc_string_append(
                reader->line, reader->buffer + start, run_length);

            if (AOC_FAILED(err))
                return aoc_read_err(err);
        }

        if (reader->position == reader->length)
            continue;

        char delimiter = reader->buffer[reader->position++];

        if (delimiter == '\n')
            return aoc_read_ok(reader->line);

        if (reader->position < reader->length)
        {
            if (reader->buffer[reader->position] == '\n')
                ++reader->position;

            return aoc_read_ok(reader->line);
        }

        pending_cr = true;
    }
}

AOC_MUST_USE AocResultRead aoc_reader_read_till(AocReader *reader,
                                                char delimiter)
{
    if (reader == NULL)
        return aoc_read_err(aoc_errf(AOC_NULL_ARGUMENT,
                                     "aoc_reader_read_till: reader is NULL"));

    if (reader->line == NULL)
    {
        AocResultString result = aoc_string_new();
        if (AOC_FAILED(result.error))
            return aoc_read_err(result.error);

        reader->line = (AocString *)result.string;
    }
    else
    {
        reader->line->length = 0;
        reader->line->value[0] = '\0';
    }

    for (;;)
    {
        if (reader->position == reader->length)
        {
            AocError err = reader_next_chunk(reader);
            if (AOC_FAILED(err))
            {
                if (err.status != AOC_EOF)
                    return aoc_read_err(err);

                if (reader->line->length > 0)
                    return aoc_read_ok(reader->line);

                return aoc_read_err(err);
            }
        }

        usize start = reader->position;

        while (reader->position < reader->length)
        {
            char c = reader->buffer[reader->position];
            if (c == delimiter)
                break;

            ++reader->position;
        }

        usize run_length = reader->position - start;
        if (run_length > 0)
        {
            AocError err = aoc_string_append(
                reader->line, reader->buffer + start, run_length);

            if (AOC_FAILED(err))
                return aoc_read_err(err);
        }

        if (reader->position == reader->length)
            continue;

        char c = reader->buffer[reader->position++];
        if (c == delimiter)
            return aoc_read_ok(reader->line);
    }
}

AOC_MUST_USE AocError aoc_reader_close(AocReader **reader_ptr)
{
    if (reader_ptr == NULL)
        return aoc_errf(AOC_NULL_ARGUMENT,
                        "aoc_reader_close: reader_ptr is NULL");

    AocReader *reader = *reader_ptr;
    if (reader == NULL)
        return aoc_ok();

    if (reader->file != NULL)
        fclose(reader->file);

    if (reader->line != NULL)
    {
        AocError result = aoc_string_free(&reader->line);
        if (AOC_FAILED(result))
            return result;
    }

    free(reader);
    *reader_ptr = NULL;

    return aoc_ok();
}
