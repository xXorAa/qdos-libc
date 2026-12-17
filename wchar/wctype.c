#include <ctype.h>
#include <limits.h>
#include <string.h>
#include <wctype.h>

enum {
    WC_ALNUM = 1,
    WC_ALPHA,
    WC_BLANK,
    WC_CNTRL,
    WC_DIGIT,
    WC_GRAPH,
    WC_LOWER,
    WC_PRINT,
    WC_PUNCT,
    WC_SPACE,
    WC_UPPER,
    WC_XDIGIT
};

static const int transform_lower = 0;
static const int transform_upper = 1;

static int is_byte(wint_t c)
{
    return (unsigned long)c <= UCHAR_MAX;
}

int iswalnum(wint_t c) { return is_byte(c) ? isalnum((int)c) : 0; }
int iswalpha(wint_t c) { return is_byte(c) ? isalpha((int)c) : 0; }
int iswblank(wint_t c) { return is_byte(c) ? isblank((int)c) : 0; }
int iswcntrl(wint_t c) { return is_byte(c) ? iscntrl((int)c) : 0; }
int iswdigit(wint_t c) { return is_byte(c) ? isdigit((int)c) : 0; }
int iswgraph(wint_t c) { return is_byte(c) ? isgraph((int)c) : 0; }
int iswlower(wint_t c) { return is_byte(c) ? islower((int)c) : 0; }
int iswprint(wint_t c) { return is_byte(c) ? isprint((int)c) : 0; }
int iswpunct(wint_t c) { return is_byte(c) ? ispunct((int)c) : 0; }
int iswspace(wint_t c) { return is_byte(c) ? isspace((int)c) : 0; }
int iswupper(wint_t c) { return is_byte(c) ? isupper((int)c) : 0; }
int iswxdigit(wint_t c) { return is_byte(c) ? isxdigit((int)c) : 0; }

wint_t towlower(wint_t c)
{
    return is_byte(c) ? (wint_t)tolower((int)c) : c;
}

wint_t towupper(wint_t c)
{
    return is_byte(c) ? (wint_t)toupper((int)c) : c;
}

wctype_t wctype(const char *name)
{
    static const char *const names[] = {
        "", "alnum", "alpha", "blank", "cntrl", "digit", "graph",
        "lower", "print", "punct", "space", "upper", "xdigit"
    };
    int i;
    for (i = 1; i <= WC_XDIGIT; ++i) {
        if (strcmp(name, names[i]) == 0)
            return (wctype_t)i;
    }
    return (wctype_t)0;
}

int iswctype(wint_t c, wctype_t desc)
{
    if (!is_byte(c))
        return 0;
    switch (desc) {
    case WC_ALNUM: return iswalnum(c);
    case WC_ALPHA: return iswalpha(c);
    case WC_BLANK: return iswblank(c);
    case WC_CNTRL: return iswcntrl(c);
    case WC_DIGIT: return iswdigit(c);
    case WC_GRAPH: return iswgraph(c);
    case WC_LOWER: return iswlower(c);
    case WC_PRINT: return iswprint(c);
    case WC_PUNCT: return iswpunct(c);
    case WC_SPACE: return iswspace(c);
    case WC_UPPER: return iswupper(c);
    case WC_XDIGIT: return iswxdigit(c);
    default: return 0;
    }
}

wctrans_t wctrans(const char *name)
{
    if (strcmp(name, "tolower") == 0)
        return &transform_lower;
    if (strcmp(name, "toupper") == 0)
        return &transform_upper;
    return (wctrans_t)0;
}

wint_t towctrans(wint_t c, wctrans_t desc)
{
    if (desc == &transform_lower)
        return towlower(c);
    if (desc == &transform_upper)
        return towupper(c);
    return c;
}
