#ifndef AOC_H_RESULT
#define AOC_H_RESULT

#include "numbers.h"

#include <stdint.h>
typedef enum AocStatus
{
    AOC_OK = 0,
    AOC_OOM = 1,
    AOC_NULL_ARGUMENT = 2,
    AOC_BAD_ARGUMENT = 3,
    AOC_INVALID_FORMAT = 4,
    AOC_IO = 5,
    AOC_EOF = 6,
    AOC_PARSE_FAIL = 7,
    AOC_BAD_INPUT = 8,
} AocStatus;

#define AOC_ERROR_DETAILS_SIZE 64

typedef struct AocError
{
    AocStatus status;
    char details[AOC_ERROR_DETAILS_SIZE];
} AocError;

#if defined(__GNUC__) || defined(__clang__)

#define AOC_MUST_USE __attribute__((warn_unused_result))
#define AOC_PRINTF(fmt_index, arg_index)                                       \
    __attribute__((format(printf, fmt_index, arg_index)))

#else

#define AOC_MUST_USE
#define AOC_PRINTF(fmt_index, arg_index)

#endif

#define AOC_FAILED(err) (err.status != AOC_OK)

AocError aoc_ok(void);
AocError aoc_err(AocStatus status);
AOC_MUST_USE AocError aoc_errf(AocStatus status, const char *fmt, ...)
    AOC_PRINTF(2, 3);
AOC_MUST_USE AocError aoc_context(AocError cause, const char *fmt, ...)
    AOC_PRINTF(2, 3);

const char *aoc_status_name(AocStatus status);
const char *aoc_error_message(const AocError *error);

typedef struct AocResultInt
{
    i32 value;
    AocError error;
} AocResultInt;

AOC_MUST_USE AocResultInt aoc_int_ok(i32 value);
AOC_MUST_USE AocResultInt aoc_int_err(AocError err);

#endif
