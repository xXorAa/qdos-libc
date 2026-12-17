/*
 *          m b t o w c
 *
 *  ANSI defined routine for converting multi-byte
 *  character to a wide character
 *
 *  AMENDMENT HISTORY
 *  ~~~~~~~~~~~~~~~~~
 *  29 Sep 94   DJW   - Corrected check on 'pwc' being NULL
 */

#include <stdlib.h>

int mbtowc(wchar_t *pwc, const char *s, size_t n)
{
    unsigned char byte;

    if (s == NULL)
        return 0;               /* The QDOS execution encoding is stateless. */
    if (n == 0)
        return -1;

    byte = (unsigned char)*s;
    if (pwc != NULL)
        *pwc = (wchar_t)byte;
    return byte == 0 ? 0 : 1;
}

