// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > open source > newlib > fstatr_f2.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/libc/fstatr.c.
   The functions below compile to the same bytes as Outbreak's. Everything else of the file is a
   declaration here, and its data stays in the game's data.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

#include "libc/newlib.h"
#undef errno

extern int errno;

extern int fstat(int fd, struct stat *pstat);

// src: SOCOM2 src/lib/libc/fstatr.c _fstat_r
int _fstat_r(struct _reent *ptr, int fd, struct stat *pstat) __asm__("Newlib_FstatR");

/* Gets a file's details (size, kind) for the C library, and stores the system's error number in the library's working
   record if it failed. In: `ptr`, the working record; `fd`, the file; `pstat`, where to put the details. Out: 0, or
   -1.
   Name: newlib's own name, as SOCOM II's decomp has it. The C library calls it when it sets up a file's holding
   memory (the online code's security library opens such files).
   Games: File 2 only.
   Versions: Japanese. */
// src: SOCOM2 src/lib/libc/fstatr.c _fstat_r
int _fstat_r(struct _reent *ptr, int fd, struct stat *pstat)  {
	int ret;

	errno = 0;
	if ((ret = fstat(fd, pstat)) == -1 && errno != 0)
		ptr->_errno = errno;
	return ret;
}
