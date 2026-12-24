// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > newlib > newlib_fclose_0011B380.c */
/* From Marvel vs. Capcom 2's decomp (g-guthrie/mvc2-ps2-decomp, used with the author's permission): src/newlib_fclose_0011B380.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define D_0043B6F8 _impure_ptr
#define func_0011B380 fclose
#define func_0011B480 fflush
#define func_0011B7A8 __sinit
#define func_0011BAE0 _free_r

#include "other/newlib_stdio_types.h"
extern Reent *D_0043B6F8;
extern void func_0011B7A8(Reent *);
extern int func_0011B480(FILE *);
extern void func_0011BAE0(void *, void *);
#define __SWR 0x0008
#define __SMBF 0x0080
#define EOF (-1)
#define CHECK_INIT(fp) do { \
    if ((fp)->_data == 0) (fp)->_data = D_0043B6F8; \
    if (!(fp)->_data->__sdidinit) func_0011B7A8((fp)->_data); \
} while (0)
#define HASUB(fp) ((fp)->_ub._base != 0)
#define FREEUB(fp) do { \
    if ((fp)->_ub._base != (fp)->_ubuf) \
        func_0011BAE0((fp)->_data, (char *)(fp)->_ub._base); \
    (fp)->_ub._base = 0; \
} while (0)
#define HASLB(fp) ((fp)->_lb._base != 0)
#define FREELB(fp) do { \
    func_0011BAE0((fp)->_data, (char *)(fp)->_lb._base); \
    (fp)->_lb._base = 0; \
} while (0)

/* Closes a file of the C library. It does what fclose does. In: `fp`, the file. Out: 0, or -1 when writing out or
   closing failed.
   Games: Both games.
   Versions: Japanese. */
// src: MVC2 src/newlib_fclose_0011B380.c func_0011B380
int func_0011B380(register FILE *fp) {
    int r;
    /* No file, or a record not in use: nothing to do. */
    if (fp == 0) return 0;
    CHECK_INIT(fp);
    if (fp->_flags == 0) return 0;
    /* Step 1. Write out anything still waiting, when the file was being written. */
    r = fp->_flags & __SWR ? func_0011B480(fp) : 0;
    /* Step 2. Close the file with its own close function. */
    if (fp->_close != 0 && (*fp->_close)(fp->_cookie) < 0)
        r = EOF;
    /* Step 3. Free its holding memory and the two smaller areas it may have (pushed-back characters, a long line). */
    if (fp->_flags & __SMBF)
        func_0011BAE0(fp->_data, (char *)fp->_bf._base);
    if (HASUB(fp)) FREEUB(fp);
    if (HASLB(fp)) FREELB(fp);
    /* Step 4. Mark the record as free. */
    fp->_flags = 0;
    return r;
}
