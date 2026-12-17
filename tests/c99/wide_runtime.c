#include <errno.h>
#include <stdlib.h>
#include <wchar.h>
#include <wctype.h>

int main(void)
{
    wchar_t wide[4];
    wchar_t decoded = 0;
    wchar_t text[16];
    wchar_t *saveptr;
    wchar_t *token;
    char bytes[4];
    size_t result;
    wctype_t digit_type;
    wctrans_t uppercase;

    if (mbstowcs(NULL, "AZ", 0) != 2)
        return 1;
    wide[0] = wide[1] = wide[2] = wide[3] = 0;
    result = mbstowcs(wide, "A\351", 3);
    if (result != 2 || wide[0] != L'A' || wide[1] != 0xe9 || wide[2] != L'\0')
        return 2;

    wide[0] = wide[1] = 0;
    wide[2] = 0x55;
    if (mbstowcs(wide, "AB", 2) != 2 || wide[2] != 0x55)
        return 3;

    wide[0] = L'A';
    wide[1] = 0xe9;
    wide[2] = L'\0';
    if (wcstombs(NULL, wide, 0) != 2)
        return 4;
    if (wcstombs(bytes, wide, sizeof(bytes)) != 2 ||
        bytes[0] != 'A' || (unsigned char)bytes[1] != 0xe9 || bytes[2] != '\0')
        return 5;

    wide[1] = 0x100;
    errno = 0;
    result = wcstombs(bytes, wide, sizeof(bytes));
    if (result != (size_t)-1 || errno != EILSEQ)
        return 6;
    errno = 0;
    if (wctomb(bytes, 0x100) != -1 || errno != EILSEQ)
        return 7;
    if (wctomb(bytes, L'Q') != 1 || bytes[0] != 'Q')
        return 8;

    if (mbtowc(&decoded, "\351", 1) != 1 || decoded != 0xe9)
        return 9;
    decoded = 0x55;
    if (mbtowc(&decoded, "Q", 0) != -1 || decoded != 0x55)
        return 10;
    if (mbtowc(NULL, "", 1) != 0 || mbtowc(NULL, NULL, 0) != 0)
        return 11;

    wcscpy(text, L"one two");
    if (wcslen(text) != 7 || wcscmp(text, L"one two") != 0 ||
        wcsstr(text, L"two") != text + 4)
        return 12;
    wcsncat(text, L"!", 1);
    if (wcscmp(text, L"one two!") != 0)
        return 13;
    wmemmove(text + 1, text, 9);
    if (wcscmp(text, L"oone two!") != 0)
        return 14;

    wcscpy(text, L"a,b");
    token = wcstok(text, L",", &saveptr);
    if (token == NULL || wcscmp(token, L"a") != 0)
        return 15;
    token = wcstok(NULL, L",", &saveptr);
    if (token == NULL || wcscmp(token, L"b") != 0 || wcstok(NULL, L",", &saveptr) != NULL)
        return 16;

    if (!iswblank(L' ') || iswblank(L'A') || !iswdigit(L'7') || iswdigit(WEOF))
        return 17;
    digit_type = wctype("digit");
    uppercase = wctrans("toupper");
    if (digit_type == (wctype_t)0 || !iswctype(L'9', digit_type) ||
        iswctype(L'x', digit_type) || towctrans(L'a', uppercase) != L'A')
        return 18;
    return 0;
}
