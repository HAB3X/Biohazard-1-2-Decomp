// cc: ee-gcc2.96 -O2 -G0
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/libc/readr.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */

#include "socom2/lib/libc/newlib.h"

#undef errno
extern int errno;

extern struct stat;
typedef long off_t;
typedef long _ssize_t;
typedef int ptrdiff_t;

extern int read(int fd, void *buf, size_t cnt);

// src: SOCOM2 src/lib/libc/readr.c _read_r
_ssize_t _read_r(struct _reent *ptr, int fd, void *buf, size_t cnt) {
	_ssize_t ret;

	errno = 0;
	if ((ret = (_ssize_t)read(fd, buf, cnt)) == -1 && errno != 0)
		ptr->_errno = errno;
	return ret;
}
