#include <stdint.h>
#include <wchar.h>

wchar_t *wcscpy(wchar_t *dest, const wchar_t *src)
{
    wchar_t *result = dest;
    while ((*dest++ = *src++) != (wchar_t)0)
        ;
    return result;
}

wchar_t *wcsncpy(wchar_t *dest, const wchar_t *src, size_t n)
{
    wchar_t *result = dest;
    size_t i = 0;

    while (i < n && src[i] != (wchar_t)0) {
        dest[i] = src[i];
        ++i;
    }
    while (i < n)
        dest[i++] = (wchar_t)0;
    return result;
}

wchar_t *wcscat(wchar_t *dest, const wchar_t *src)
{
    wchar_t *result = dest;
    while (*dest != (wchar_t)0)
        ++dest;
    while ((*dest++ = *src++) != (wchar_t)0)
        ;
    return result;
}

wchar_t *wcsncat(wchar_t *dest, const wchar_t *src, size_t n)
{
    wchar_t *result = dest;
    while (*dest != (wchar_t)0)
        ++dest;
    while (n != 0 && *src != (wchar_t)0) {
        *dest++ = *src++;
        --n;
    }
    *dest = (wchar_t)0;
    return result;
}

int wcscmp(const wchar_t *left, const wchar_t *right)
{
    while (*left == *right && *left != (wchar_t)0) {
        ++left;
        ++right;
    }
    return *left < *right ? -1 : (*left > *right ? 1 : 0);
}

int wcsncmp(const wchar_t *left, const wchar_t *right, size_t n)
{
    while (n != 0 && *left == *right && *left != (wchar_t)0) {
        ++left;
        ++right;
        --n;
    }
    if (n == 0)
        return 0;
    return *left < *right ? -1 : (*left > *right ? 1 : 0);
}

int wcscoll(const wchar_t *left, const wchar_t *right)
{
    return wcscmp(left, right);
}

size_t wcslen(const wchar_t *s)
{
    const wchar_t *p = s;
    while (*p != (wchar_t)0)
        ++p;
    return (size_t)(p - s);
}

size_t wcsxfrm(wchar_t *dest, const wchar_t *src, size_t n)
{
    size_t length = wcslen(src);
    size_t i = 0;

    if (n != 0) {
        while (i + 1 < n && src[i] != (wchar_t)0) {
            dest[i] = src[i];
            ++i;
        }
        dest[i] = (wchar_t)0;
    }
    return length;
}

wchar_t *wcschr(const wchar_t *s, wchar_t c)
{
    for (;;) {
        if (*s == c)
            return (wchar_t *)s;
        if (*s == (wchar_t)0)
            return (wchar_t *)0;
        ++s;
    }
}

wchar_t *wcsrchr(const wchar_t *s, wchar_t c)
{
    const wchar_t *last = (const wchar_t *)0;
    for (;;) {
        if (*s == c)
            last = s;
        if (*s == (wchar_t)0)
            return (wchar_t *)last;
        ++s;
    }
}

static int contains(const wchar_t *set, wchar_t c)
{
    while (*set != (wchar_t)0) {
        if (*set++ == c)
            return 1;
    }
    return 0;
}

size_t wcscspn(const wchar_t *s, const wchar_t *reject)
{
    size_t n = 0;
    while (s[n] != (wchar_t)0 && !contains(reject, s[n]))
        ++n;
    return n;
}

size_t wcsspn(const wchar_t *s, const wchar_t *accept)
{
    size_t n = 0;
    while (s[n] != (wchar_t)0 && contains(accept, s[n]))
        ++n;
    return n;
}

wchar_t *wcspbrk(const wchar_t *s, const wchar_t *accept)
{
    while (*s != (wchar_t)0) {
        if (contains(accept, *s))
            return (wchar_t *)s;
        ++s;
    }
    return (wchar_t *)0;
}

wchar_t *wcsstr(const wchar_t *haystack, const wchar_t *needle)
{
    size_t needle_length = wcslen(needle);

    if (needle_length == 0)
        return (wchar_t *)haystack;
    while (*haystack != (wchar_t)0) {
        size_t i = 0;
        while (i < needle_length && haystack[i] == needle[i])
            ++i;
        if (i == needle_length)
            return (wchar_t *)haystack;
        ++haystack;
    }
    return (wchar_t *)0;
}

wchar_t *wcstok(wchar_t *s, const wchar_t *delim, wchar_t **saveptr)
{
    wchar_t *token;

    if (s == (wchar_t *)0)
        s = *saveptr;
    while (*s != (wchar_t)0 && contains(delim, *s))
        ++s;
    if (*s == (wchar_t)0) {
        *saveptr = s;
        return (wchar_t *)0;
    }

    token = s;
    while (*s != (wchar_t)0 && !contains(delim, *s))
        ++s;
    if (*s == (wchar_t)0)
        *saveptr = s;
    else {
        *s = (wchar_t)0;
        *saveptr = s + 1;
    }
    return token;
}

wchar_t *wmemchr(const wchar_t *s, wchar_t c, size_t n)
{
    while (n != 0) {
        if (*s == c)
            return (wchar_t *)s;
        ++s;
        --n;
    }
    return (wchar_t *)0;
}

int wmemcmp(const wchar_t *left, const wchar_t *right, size_t n)
{
    while (n != 0) {
        if (*left != *right)
            return *left < *right ? -1 : 1;
        ++left;
        ++right;
        --n;
    }
    return 0;
}

wchar_t *wmemcpy(wchar_t *dest, const wchar_t *src, size_t n)
{
    wchar_t *result = dest;
    while (n != 0) {
        *dest++ = *src++;
        --n;
    }
    return result;
}

wchar_t *wmemmove(wchar_t *dest, const wchar_t *src, size_t n)
{
    wchar_t *result = dest;
    if ((uintptr_t)dest < (uintptr_t)src) {
        while (n != 0) {
            *dest++ = *src++;
            --n;
        }
    } else {
        dest += n;
        src += n;
        while (n != 0) {
            *--dest = *--src;
            --n;
        }
    }
    return result;
}

wchar_t *wmemset(wchar_t *dest, wchar_t c, size_t n)
{
    wchar_t *result = dest;
    while (n != 0) {
        *dest++ = c;
        --n;
    }
    return result;
}
