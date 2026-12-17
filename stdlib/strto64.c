#define __LIBRARY__
#include <stdlib.h>
#include <inttypes.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>

static unsigned long long parse_ull(const char *nptr, char **endptr,
                                    int base, unsigned long long limit,
                                    int *negative, int *converted,
                                    int *overflow)
{
    const char *p = nptr;
    unsigned long long value = 0;
    unsigned long long cutoff;
    unsigned int cutlim;
    int digit;

    *negative = 0;
    *converted = 0;
    *overflow = 0;

    while (isspace((unsigned char)*p))
        ++p;
    if (*p == '+' || *p == '-') {
        *negative = (*p == '-');
        ++p;
    }

    if (base != 0 && (base < 2 || base > 36)) {
        if (endptr != 0)
            *endptr = (char *)nptr;
        return 0;
    }

    if ((base == 0 || base == 16) && p[0] == '0' &&
        (p[1] == 'x' || p[1] == 'X') &&
        ((p[2] >= '0' && p[2] <= '9') ||
         (p[2] >= 'a' && p[2] <= 'f') ||
         (p[2] >= 'A' && p[2] <= 'F'))) {
        p += 2;
        base = 16;
    } else if (base == 0) {
        base = (*p == '0') ? 8 : 10;
    }

    cutoff = limit / (unsigned int)base;
    cutlim = (unsigned int)(limit % (unsigned int)base);
    for (;;) {
        if (*p >= '0' && *p <= '9')
            digit = *p - '0';
        else if (*p >= 'a' && *p <= 'z')
            digit = *p - 'a' + 10;
        else if (*p >= 'A' && *p <= 'Z')
            digit = *p - 'A' + 10;
        else
            break;
        if (digit >= base)
            break;

        *converted = 1;
        if (!*overflow) {
            if (value > cutoff || (value == cutoff && (unsigned int)digit > cutlim)) {
                *overflow = 1;
            } else {
                value = value * (unsigned int)base + (unsigned int)digit;
            }
        }
        ++p;
    }

    if (!*converted) {
        if (endptr != 0)
            *endptr = (char *)nptr;
        return 0;
    }
    if (endptr != 0)
        *endptr = (char *)p;
    return value;
}

unsigned long long strtoull(const char *nptr, char **endptr, int base)
{
    int negative, converted, overflow;
    unsigned long long value;

    value = parse_ull(nptr, endptr, base, ULLONG_MAX,
                      &negative, &converted, &overflow);
    if (!converted)
        return 0;
    if (overflow) {
        errno = ERANGE;
        return ULLONG_MAX;
    }
    if (negative)
        value = 0ULL - value;
    return value;
}

long long strtoll(const char *nptr, char **endptr, int base)
{
    int negative, converted, overflow;
    unsigned long long limit;
    unsigned long long value;

    /* Parse against the sign-specific magnitude limit. */
    {
        const char *p = nptr;
        while (isspace((unsigned char)*p))
            ++p;
        negative = (*p == '-');
    }
    limit = negative ? ((unsigned long long)LLONG_MAX + 1ULL)
                     : (unsigned long long)LLONG_MAX;
    value = parse_ull(nptr, endptr, base, limit,
                      &negative, &converted, &overflow);
    if (!converted)
        return 0;
    if (overflow) {
        errno = ERANGE;
        return negative ? LLONG_MIN : LLONG_MAX;
    }
    if (!negative)
        return (long long)value;
    if (value == (unsigned long long)LLONG_MAX + 1ULL)
        return LLONG_MIN;
    return -(long long)value;
}

long long atoll(const char *nptr)
{
    return strtoll(nptr, (char **)0, 10);
}

long long llabs(long long value)
{
    return value < 0 ? -value : value;
}

lldiv_t lldiv(long long numer, long long denom)
{
    lldiv_t result;
    result.quot = numer / denom;
    result.rem = numer % denom;
    return result;
}

intmax_t imaxabs(intmax_t value)
{
    return llabs(value);
}

imaxdiv_t imaxdiv(intmax_t numer, intmax_t denom)
{
    lldiv_t quotient = lldiv(numer, denom);
    imaxdiv_t result;
    result.quot = quotient.quot;
    result.rem = quotient.rem;
    return result;
}

intmax_t strtoimax(const char *nptr, char **endptr, int base)
{
    return strtoll(nptr, endptr, base);
}

uintmax_t strtoumax(const char *nptr, char **endptr, int base)
{
    return strtoull(nptr, endptr, base);
}
