/*
 *  Free the strings and vector allocated by argunpack.
 */

#define __LIBRARY__
#include <stdlib.h>
#include <qdos.h>

void argfree(char ***argvptr)
{
    char **arg;

    for (arg = *argvptr; *arg != NULL; ++arg)
        free(*arg);

    free(*argvptr);
    *argvptr = NULL;
}
