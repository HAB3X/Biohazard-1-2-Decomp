// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > newlib > newlib_fclose_0011B380.c */
/* From Marvel vs. Capcom 2's decomp (g-guthrie/mvc2-ps2-decomp, used with the author's permission): src/newlib_fclose_0011B380.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "other/newlib_stdio_types.h"
extern Reent *_impure_ptr;
extern void __sinit(Reent *);
extern int fflush(FILE *);
extern void _free_r(void *, void *);
#define __SWR 0x0008
#define __SMBF 0x0080
#define EOF (-1)
#define CHECK_INIT(fp) do { \
    if ((fp)->_data == 0) (fp)->_data = _impure_ptr; \
    if (!(fp)->_data->__sdidinit) __sinit((fp)->_data); \
} while (0)
#define HASUB(fp) ((fp)->_ub._base != 0)
#define FREEUB(fp) do { \
    if ((fp)->_ub._base != (fp)->_ubuf) \
        _free_r((fp)->_data, (char *)(fp)->_ub._base); \
    (fp)->_ub._base = 0; \
} while (0)
#define HASLB(fp) ((fp)->_lb._base != 0)
#define FREELB(fp) do { \
    _free_r((fp)->_data, (char *)(fp)->_lb._base); \
    (fp)->_lb._base = 0; \
} while (0)

/* Closes a file of the C library. It does what fclose does. In: `fp`, the file. Out: 0, or -1 when writing out or
   closing failed.
   Name: the C library's own name, as Marvel vs. Capcom 2's decomp has it. The online code's security library (SSL)
   closes its files with it (file_free).
   Games: Both games.
   Versions: Japanese. */
// src: MVC2 src/newlib_fclose_0011B380.c fclose
int fclose(register FILE *fp) {
    int r;
    /* No file, or a record not in use: nothing to do. */
    if (fp == 0) return 0;
    CHECK_INIT(fp);
    if (fp->_flags == 0) return 0;
    /* Step 1. Write out anything still waiting, when the file was being written. */
    r = fp->_flags & __SWR ? fflush(fp) : 0;
    /* Step 2. Close the file with its own close function. */
    if (fp->_close != 0 && (*fp->_close)(fp->_cookie) < 0)
        r = EOF;
    /* Step 3. Free its holding memory and the two smaller areas it may have (pushed-back characters, a long line). */
    if (fp->_flags & __SMBF)
        _free_r(fp->_data, (char *)fp->_bf._base);
    if (HASUB(fp)) FREEUB(fp);
    if (HASLB(fp)) FREELB(fp);
    /* Step 4. Mark the record as free. */
    fp->_flags = 0;
    return r;
}
