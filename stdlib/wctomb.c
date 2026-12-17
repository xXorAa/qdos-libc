/*
 *          w c t o m b
 *
 *  ANSI defined routine for converting a wide character
 *  to a multi-byte character.
 *
 *  As far as we are concerned all cahracters are the same!
 */

#include <errno.h>
#include <limits.h>
#include <stdlib.h>

int wctomb(char *s, wchar_t pwc)
{
    if (s == NULL)
        return 0;           /* The QDOS execution encoding is stateless. */

    if (pwc < 0 || (unsigned long)pwc > UCHAR_MAX) {
        errno = EILSEQ;
        return -1;
    }

    *s = (char)(unsigned char)pwc;
    return 1;
}

