/*
 *          w c s t o m b s
 *
 *  ANSI defined routine for converting a wide character
 *  string to a multi-byte character string.
 *
 *  As far as we are concerned all cahracters are the same!
 *
 *  AMENDMENT HISTORY
 *  ~~~~~~~~~~~~~~~~~
 *  29 Aug 93   DJW   - First Version
 */

#include <errno.h>
#include <limits.h>
#include <stdlib.h>

size_t wcstombs(char *s, const wchar_t *pwc, size_t n)
{
    size_t count = 0;

    if (s == NULL) {
        while (pwc[count] != (wchar_t)0) {
            if (pwc[count] < 0 || (unsigned long)pwc[count] > UCHAR_MAX) {
                errno = EILSEQ;
                return (size_t)-1;
            }
            ++count;
        }
        return count;
    }

    while (count < n && pwc[count] != (wchar_t)0) {
        if (pwc[count] < 0 || (unsigned long)pwc[count] > UCHAR_MAX) {
            errno = EILSEQ;
            return (size_t)-1;
        }
        s[count] = (char)(unsigned char)pwc[count];
        ++count;
    }
    if (count < n)
        s[count] = '\0';
    return count;
}

