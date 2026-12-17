#include <ctype.h>
#include <errno.h>
#include <inttypes.h>
#include <limits.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>

#define CHECK(name, expression) typedef char name[(expression) ? 1 : -1]
CHECK(char_is_8_bits, CHAR_BIT == 8);
CHECK(int16_is_16_bits, sizeof(int16_t) == 2);
CHECK(int32_is_32_bits, sizeof(int32_t) == 4);
CHECK(int64_is_64_bits, sizeof(int64_t) == 8);
CHECK(size_matches_pointer, sizeof(size_t) == sizeof(void *));
CHECK(pointer_integer_matches_pointer, sizeof(intptr_t) == sizeof(void *));
CHECK(max_integer_is_64_bits, sizeof(intmax_t) == 8);
CHECK(wchar_has_target_width, sizeof(wchar_t) == sizeof(int));

static int format_variadic(char *buffer, size_t size, const char *format, ...)
{
    int result;
    va_list args;
    va_list copy;
    va_start(args, format);
    va_copy(copy, args);
    va_end(args);
    result = vsnprintf(buffer, size, format, copy);
    va_end(copy);
    return result;
}

int main(void)
{
    char *end;
    char buffer[5];
    signed char small_signed;
    unsigned char small_unsigned;
    wchar_t wide[4];
    char multibyte[4];
    size_t converted;
    lldiv_t quotient;
    long long signed_value;
    long long scanned_value;
    unsigned long long unsigned_value;

    if (!isblank(' ') || !isblank('\t') || isblank('\n'))
        return 1;
    if (!true || false)
        return 2;

    if (mbstowcs(wide, "A\351", 3) != 2 || wide[0] != L'A' ||
        wide[1] != 0xe9 || wide[2] != L'\0')
        return 15;
    wide[0] = L'A';
    wide[1] = 0x100;
    wide[2] = L'B';
    errno = 0;
    converted = wcstombs(multibyte, wide, sizeof(multibyte));
    if (converted != (size_t)-1 || errno != EILSEQ || wctomb(multibyte, 0x100) != -1)
        return 16;

    if (snprintf(buffer, sizeof(buffer), "value=%d", 42) != 8 ||
        buffer[0] != 'v' || buffer[3] != 'u' || buffer[4] != '\0')
        return 10;
    if (format_variadic(buffer, sizeof(buffer), "%lld", -17LL) != 3 ||
        buffer[0] != '-' || buffer[1] != '1' || buffer[2] != '7')
        return 11;
    if (snprintf((char *)0, 0, "%lld", LLONG_MIN) != 20)
        return 12;
    if (sscanf("-9223372036854775808", "%lld", &scanned_value) != 1 ||
        scanned_value != LLONG_MIN)
        return 13;
    if (sscanf("-128 255", "%hhd %hhu", &small_signed, &small_unsigned) != 2 ||
        small_signed != -128 || small_unsigned != 255)
        return 14;

    errno = 0;
    signed_value = strtoll("-9223372036854775808x", &end, 10);
    if (signed_value != LLONG_MIN || *end != 'x')
        return 3;

    errno = 0;
    signed_value = strtoll("9223372036854775808", &end, 10);
    if (signed_value != LLONG_MAX || errno != ERANGE || *end != '\0')
        return 4;

    errno = 0;
    unsigned_value = strtoull("18446744073709551615!", &end, 10);
    if (unsigned_value != ULLONG_MAX || *end != '!')
        return 5;

    errno = 0;
    unsigned_value = strtoull("-1", &end, 10);
    if (unsigned_value != ULLONG_MAX || *end != '\0')
        return 6;

    quotient = lldiv(-17LL, 5LL);
    if (quotient.quot != -3LL || quotient.rem != -2LL)
        return 7;
    if (llabs(-17LL) != 17LL || atoll("42") != 42LL)
        return 8;

    if (strtoimax("123", &end, 10) != 123 || strtoumax("456", &end, 10) != 456)
        return 9;
    return 0;
}
