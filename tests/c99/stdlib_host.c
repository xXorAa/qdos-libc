#include <ctype.h>
#undef isblank
#include <errno.h>
#include <inttypes.h>
#include <limits.h>
#include <stdlib.h>

int main(void)
{
    char *end;
    long long signed_value;
    unsigned long long unsigned_value;
    lldiv_t quotient;

    signed_value = strtoll(" -9223372036854775808x", &end, 10);
    if (signed_value != LLONG_MIN || *end != 'x')
        return 1;

    errno = 0;
    signed_value = strtoll("9223372036854775808!", &end, 10);
    if (signed_value != LLONG_MAX || errno != ERANGE || *end != '!')
        return 2;

    errno = 0;
    unsigned_value = strtoull("18446744073709551615x", &end, 10);
    if (unsigned_value != ULLONG_MAX || *end != 'x')
        return 3;

    unsigned_value = strtoull("-1", &end, 10);
    if (unsigned_value != ULLONG_MAX || *end != '\0')
        return 4;

    (void)strtoll("no digits", &end, 10);
    if (end[0] != 'n')
        return 5;

    quotient = lldiv(-17LL, 5LL);
    if (quotient.quot != -3LL || quotient.rem != -2LL)
        return 6;

    if (strtoimax("123", &end, 10) != 123 || *end != '\0' ||
        strtoumax("456", &end, 10) != 456 || *end != '\0')
        return 7;

    if (!isblank(' ') || !isblank('\t') || isblank('\n'))
        return 8;

    return 0;
}
