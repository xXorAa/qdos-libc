#include "stdiolib.h"
#include <stdarg.h>
#include <string.h>

#define SNPRINTF_BUFSIZE 64

typedef struct {
    char *output;
    size_t size;
    size_t stored;
} snprintf_context;

static int snprintf_flush(FILE *fp)
{
    snprintf_context *context = (snprintf_context *)fp->__next;
    size_t pending = (size_t)(fp->__wptr - fp->__base);
    size_t available = 0;
    size_t copy_count;

    if (context->size != 0 && context->stored < context->size - 1)
        available = context->size - 1 - context->stored;
    copy_count = pending < available ? pending : available;
    if (copy_count != 0) {
        memcpy(context->output + context->stored, fp->__base, copy_count);
        context->stored += copy_count;
    }

    fp->__wptr = fp->__base;
    fp->__wend = fp->__base + fp->__bufsiz;
    return 0;
}

int vsnprintf(char *output, size_t size, const char *format, va_list args)
{
    FILE stream;
    char work[SNPRINTF_BUFSIZE];
    snprintf_context context;
    int result;

    context.output = output;
    context.size = size;
    context.stored = 0;

    stream.__rptr = work;
    stream.__rend = work;
    stream.__wptr = work;
    stream.__wend = work + sizeof(work);
    stream.__base = work;
    stream.__bufsiz = sizeof(work);
    stream.__flag = _IOWRITE | _IOSTRING;
    stream.__file = 0;
    stream.__buf = 0;
    stream.__filbuf = __bffil;
    stream.__flsbuf = __bffls;
    stream.__flush = snprintf_flush;
    stream.__next = (FILE *)&context;

    result = __vfprintf(&stream, format, args);
    if (snprintf_flush(&stream) == 0 && size != 0)
        output[context.stored] = '\0';
    return result;
}

int snprintf(char *output, size_t size, const char *format, ...)
{
    int result;
    va_list args;

    va_start(args, format);
    result = vsnprintf(output, size, format, args);
    va_end(args);
    return result;
}
