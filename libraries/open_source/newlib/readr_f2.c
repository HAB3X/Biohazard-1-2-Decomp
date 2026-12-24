// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > open source > newlib > readr_f2.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/libc/readr.c.
   The functions below compile to the same bytes as Outbreak's. Everything else of the file is a
   declaration here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

#include "libc/newlib.h"
#undef errno

extern int errno;

typedef long _ssize_t;

extern int read(int fd, void *buf, size_t cnt);

/* Reads from a file for the C library, and stores the system's error number in the library's working record if it
   failed. Out: the bytes read, or -1.
   Games: File 2 only.
   Versions: Japanese. */
// src: SOCOM2 src/lib/libc/readr.c _read_r
_ssize_t _read_r(struct _reent *ptr, int fd, void *buf, size_t cnt)  {
	_ssize_t ret;

	errno = 0;
	if ((ret = (_ssize_t)read(fd, buf, cnt)) == -1 && errno != 0)
		ptr->_errno = errno;
	return ret;
}
