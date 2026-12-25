// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > open source > newlib > lseekr_f2.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/lib/libc/lseekr.c.
   The function below compiles to the same bytes as Outbreak's. SOCOM II's decomp has it as _lseek_r, but in
   Outbreak it is _open_r: the same few steps around a different system routine (fopen's helper calls it).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

#include "libc/newlib.h"
#undef errno

extern int errno;

int report_libc_io_error_five_and_return_minus_one_candidate(const char *file, int flags, int mode);

/* Opens a file for the C library (newlib's _open_r), and keeps the system's error number in the library's working
   record if it failed. In File 2 the routine it calls (our name for it, a guess from what it does) only reports error 5
   and gives -1, so opening a file this way always fails. In: `ptr`, the working record; `file`, `flags`, `mode`, as for
   open. Out: the file number, or -1.
   Name: newlib's own name, the symbol it is linked under (SOCOM II's decomp has the same bytes as _lseek_r). fopen's
   worker (Newlib_FopenR) calls it.
   Games: File 2 only.
   Versions: Japanese. */
// src: SOCOM2 src/lib/libc/lseekr.c _lseek_r (the same bytes as this function, under the donor's name)
int _open_r(struct _reent *ptr, const char *file, int flags, int mode)  {
	int ret;

	errno = 0;                                     /* clear the last error first */
	if ((ret = report_libc_io_error_five_and_return_minus_one_candidate(file, flags, mode)) == -1 && errno != 0)
		ptr->_errno = errno;                       /* a failure: keep its error number */
	return ret;
}
