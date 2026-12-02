// cc: ee-gcc2.96 -O2 -G0
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/libc/fstatr.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#include "socom2/lib/libc/newlib.h"

#undef errno
extern int errno;

extern struct stat;
typedef long off_t;
typedef int _ssize_t;
typedef int ptrdiff_t;

extern int fstat(int fd, struct stat *pstat);

// src: SOCOM2 src/lib/libc/fstatr.c _fstat_r
int _fstat_r(struct _reent *ptr, int fd, struct stat *pstat) __asm__("Newlib_FstatR");
int _fstat_r(struct _reent *ptr, int fd, struct stat *pstat) {
	int ret;

	errno = 0;
	if ((ret = fstat(fd, pstat)) == -1 && errno != 0)
		ptr->_errno = errno;
	return ret;
}
