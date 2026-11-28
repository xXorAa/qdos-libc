#include <sys/times.h>

/*
 *  QDOS does not provide process accounting.
 */
clock_t times(struct tms *buffer)
{
    buffer->tms_utime = 0;
    buffer->tms_stime = 0;
    buffer->tms_cutime = 0;
    buffer->tms_cstime = 0;
    return 0;
}
