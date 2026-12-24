// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > open source > newlib > closer_f2.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/libc/closer.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the block
   below gives each name the Outbreak name it has there. Everything else of the file is a declaration
   here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

#define close func_001149C8
#include "libc/newlib.h"
#undef errno

extern int errno;

extern int close(int fd);

/* Closes a file for the C library, and stores the system's error number in the library's working record if it failed.
   In: `ptr`, the working record; `fd`, the file. Out: 0, or -1.
   Games: File 2 only.
   Versions: Japanese. */
// src: SOCOM2 src/lib/libc/closer.c _close_r
int _close_r(struct _reent *ptr, int fd)  {
	int ret;

	errno = 0;
	if ((ret = close(fd)) == -1 && errno != 0)
		ptr->_errno = errno;
	return ret;
}
