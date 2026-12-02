#include "error.h"

#include <stdarg.h>
#include <stdio.h>

AocError aoc_ok(void)
{
    AocError err;

    err.status = AOC_OK;
    err.details[0] = '\0';

    return err;
}

AocError aoc_err(AocStatus status)
{
    AocError err;

    err.status = status;
    err.details[0] = '\0';

    return err;
}

AOC_MUST_USE AocError aoc_errf(AocStatus status, const char *fmt, ...)
{
    AocError err;
    va_list args;

    err.status = status;
    err.details[0] = '\0';

    va_start(args, fmt);
    vsnprintf(err.details, sizeof err.details, fmt, args);
    va_end(args);

    return err;
}

AOC_MUST_USE AocError aoc_context(AocError cause, const char *fmt, ...)
{
    char context[AOC_ERROR_DETAILS_SIZE];
    va_list args;

    if (!AOC_FAILED(cause))
        return cause;

    va_start(args, fmt);
    vsnprintf(context, sizeof context, fmt, args);
    va_end(args);

    return aoc_errf(cause.status, "%s: %s", context, aoc_error_message(&cause));
}

const char *aoc_status_name(AocStatus status)
{
    switch (status)
    {
        case AOC_OK:
            return "OK";
        case AOC_OOM:
            return "Out of memory";
        case AOC_NULL_ARGUMENT:
            return "Null argument";
        case AOC_BAD_ARGUMENT:
            return "Bad argument";
        case AOC_INVALID_FORMAT:
            return "Invalid format";
        case AOC_IO:
            return "I/O";
        case AOC_EOF:
            return "End of file";
        case AOC_PARSE_FAIL:
            return "Parse failure";
        case AOC_BAD_INPUT:
            return "Ban input";
    }

    return "unknown error";
}

const char *aoc_error_message(const AocError *error)
{
    return error->details[0] == '\0' ? aoc_status_name(error->status)
                                     : error->details;
}

AOC_MUST_USE AocResultInt aoc_int_ok(i32 value)
{
    AocResultInt result;

    result.value = value;
    result.error = aoc_ok();

    return result;
}

AOC_MUST_USE AocResultInt aoc_int_err(AocError error)
{
    AocResultInt result;

    result.value = 0;
    result.error = error;

    return result;
}

