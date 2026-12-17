#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <inttypes.h>
#include <float.h>
#include <limits.h>
#include <wchar.h>
#include <wctype.h>
#include <iso646.h>

typedef char check_int8_width[(sizeof(int8_t) == 1) ? 1 : -1];
typedef char check_int16_width[(sizeof(int16_t) == 2) ? 1 : -1];
typedef char check_int32_width[(sizeof(int32_t) == 4) ? 1 : -1];
typedef char check_int64_width[(sizeof(int64_t) == 8) ? 1 : -1];
typedef char check_intptr_width[(sizeof(intptr_t) == sizeof(void *)) ? 1 : -1];
typedef char check_wchar_width[(sizeof(wchar_t) == sizeof(int)) ? 1 : -1];
typedef char check_wchar_range[(WCHAR_MAX == INT_MAX && WCHAR_MIN == INT_MIN) ? 1 : -1];
typedef char check_wint_range[(WINT_MIN == 0 && WINT_MAX == UINT_MAX) ? 1 : -1];
typedef char check_sig_atomic_limits[(SIG_ATOMIC_MIN == INT_MIN && SIG_ATOMIC_MAX == INT_MAX) ? 1 : -1];
typedef char check_long_double_width[(sizeof(long double) == 12) ? 1 : -1];
typedef char check_float_mantissa[(FLT_MANT_DIG == 24) ? 1 : -1];
typedef char check_double_mantissa[(DBL_MANT_DIG == 53) ? 1 : -1];
typedef char check_long_double_mantissa[(LDBL_MANT_DIG == 64) ? 1 : -1];
typedef char check_decimal_digits[(DECIMAL_DIG == 21) ? 1 : -1];
typedef char check_eval_method[(FLT_EVAL_METHOD == 0) ? 1 : -1];

bool c99_header_smoke(intmax_t value)
{
    int64_t fixed = INT64_C(42);
    uintmax_t unsigned_value = UINTMAX_C(42);
    return value == fixed && unsigned_value != 0 && true && !false;
}

const char *c99_format_smoke(void)
{
    return "%" PRId64 " %" PRIuMAX;
}
