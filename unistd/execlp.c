/*
 *              e x e c l p
 *
 * Routine to fork off another process. Waits for the new
 * process to finish and returns its error code.
 * _oserr == 0 if new job error code returned, _oserr !=0
 * means job failed to start.
 *
 * Arguments passed as separate parameters.
 *
 *  AMENDMENT HISTORY
 *  ~~~~~~~~~~~~~~~~~
 *  28 Aug 94   DJW   - Amended to work with _forkexec() routine instead of
 *                      previous _fex() routine which changes last parameter.
 */

#define __LIBRARY__

#include <unistd.h>
#include <qdos.h>

int execlp( const char * name, int * chans, const char * argvs, ...)
{
    /*
     *  Fork off another process, searching directory
     *  _pdir_ then _dir_ and returning the new job exit code
     */
    /* _forkexec and argpack only read the variadic argument vector. */
    return (int)_forkexec(name, 3, chans,
                          (char * const *)(void *)&argvs, (jobid_t)0);
}

