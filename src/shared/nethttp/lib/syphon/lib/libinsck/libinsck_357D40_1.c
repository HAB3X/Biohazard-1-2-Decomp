// cc: ee-gcc2.9-991111-01 -O2 -G0
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libinsck/libinsck_357D40.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_005335D8 sceHTTPLibReallocFunction
#define Libc_Malloc realloc
#include "syphon/types.h"

extern char D_00492CE0[];
extern char D_005335D8[];
extern int Libc_Malloc(int);

int sceInsockGetErrnoMode(void);


// src: SYPHON src/lib/libinsck/libinsck_357D40.c my_malloc
int my_malloc(void) __asm__("xrealloc");
int my_malloc(void) {
    /* match: goto-shaped loop, kept as matched; no natural loop form has been shown to match. */
    int a0, v0;
    int cond;

    v0 = *(int*)(char*)D_005335D8;
    cond = v0 == 0;
    if (cond) goto L00357D74;
    v0 = ((int (*)(void))v0)();
    goto L00357D80;
L00357D74:;
    v0 = Libc_Malloc(a0);
L00357D80:;
    goto ret;
ret:
    return v0;
}
