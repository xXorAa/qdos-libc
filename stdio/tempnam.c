/*
 *  Build a temporary pathname using TMPDIR, the requested directory,
 *  RAM1_, or /tmp, in that order.
 */

#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

char *tempnam(const char *directory, const char *prefix)
{
    static const char hex[] = "0123456789abcdef";
    static long sequence = -1;
    static unsigned long timestamp;
    struct stat status;
    const char *tmpdir = getenv("TMPDIR");
    char *name;
    char *suffix;
    char *out;
    unsigned long value;
    int i;

    if (tmpdir != NULL)
        directory = tmpdir;

    /*
     * The original accepts a successful stat, or a directory mode
     * supplied by stat even when it reports failure.
     */
    status.st_mode = 0;
    if (directory == NULL ||
        (stat(directory, &status) < 0 && !S_ISDIR(status.st_mode))) {
        directory = "ram1_";
        if (stat(directory, &status) < 0 && !S_ISDIR(status.st_mode)) {
            directory = "/tmp";
            if (stat(directory, &status) < 0 && !S_ISDIR(status.st_mode))
                return NULL;
        }
    }

    if (prefix == NULL)
        prefix = "";
    name = malloc(strlen(directory) + strlen(prefix) + 11);
    if (name == NULL)
        return NULL;

    strcpy(name, directory);
    suffix = name + strlen(name);
    *suffix++ = '/';
    strcpy(suffix, prefix);
    suffix += strlen(prefix);

    if (sequence < 0)
        sequence = getpid();
    if (timestamp == 0)
        timestamp = time(NULL);

    do {
        out = suffix;
        value = timestamp;
        for (i = 0; i < 3; ++i) {
            *out++ = hex[value & 15];
            value >>= 4;
        }
        value = sequence++;
        for (i = 0; i < 6; ++i) {
            *out++ = hex[value & 15];
            value >>= 4;
        }
        *out = '\0';
    } while (stat(name, &status) >= 0);

    return name;
}
