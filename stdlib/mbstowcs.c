/*
 *          m b s t o w c s
 *
 *  ANSI defined routine for converting a multi-byte character
 *  string to a wide character string.
 *
 *  As far as we are concerned all cahracters are the same!
 */

#include <stdlib.h>

size_t mbstowcs(wchar_t *pwc, const char *s, size_t n)
{
    size_t count = 0;

    if (pwc == NULL) {
        while (s[count] != '\0')
            ++count;
        return count;
    }

    while (count < n && s[count] != '\0') {
        pwc[count] = (wchar_t)(unsigned char)s[count];
        ++count;
    }
    if (count < n)
        pwc[count] = (wchar_t)0;
    return count;
}

