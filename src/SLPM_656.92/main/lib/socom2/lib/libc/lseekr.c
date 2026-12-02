// cc: ee-gcc2.96 -O2 -G0
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/libc/lseekr.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data. */
#define lseek func_001149A0

#include "socom2/lib/libc/newlib.h"

#undef errno
extern int errno;

extern struct stat;
typedef long off_t;
typedef int _ssize_t;
typedef int ptrdiff_t;

extern off_t lseek(int fd, off_t pos, int whence);

// src: SOCOM2 src/lib/libc/lseekr.c _lseek_r
off_t _lseek_r(struct _reent *ptr, int fd, off_t pos, int whence) __asm__("Newlib_OpenR");
off_t _lseek_r(struct _reent *ptr, int fd, off_t pos, int whence) {
	off_t ret;

	errno = 0;
	if ((ret = lseek(fd, pos, whence)) == -1 && errno != 0)
		ptr->_errno = errno;
	return ret;
}
