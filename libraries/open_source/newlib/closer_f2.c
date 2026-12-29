// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > open source > newlib > closer_f2.c */
/* newlib: closing a file.
   From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/libc/closer.c.
   The words these comments use are explained in libraries/README.md. */

#include "libc/newlib.h"
#undef errno

extern int errno;

extern int close(int fd);

/* Closes a file for the C library, and stores the system's error number in the library's working record if it failed.
   In: `ptr`, the working record; `fd`, the file. Out: 0, or -1. */
// src: SOCOM2 src/lib/libc/closer.c _close_r
int _close_r(struct _reent *ptr, int fd)  {
	int ret;

	errno = 0;
	if ((ret = close(fd)) == -1 && errno != 0)
		ptr->_errno = errno;
	return ret;
}
