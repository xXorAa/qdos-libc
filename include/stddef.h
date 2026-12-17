#ifndef _STDDEF_H
#define _STDDEF_H
#ifndef _SYS_TYPES_H
#include <sys/types.h>
#endif
#ifndef NULL
#define NULL ((void *)0)
#endif
#ifndef offsetof
#define offsetof(type,identifier) __builtin_offsetof(type,identifier)
#endif
#endif
