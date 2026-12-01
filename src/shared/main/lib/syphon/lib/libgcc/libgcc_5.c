// cc: ee-gcc2.96 -O2 -G0
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libgcc/libgcc_5.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "syphon/types.h"

extern char D_00489738[];
extern void Libc_Abort(void);
extern void Libc_Fiprintf(int, int, int, int, int, int, int, int, float, float, float, float, float, float, float, float);

void __assert(int a0, int a1, int a2, int a3, int t0, int t1, int t2, int t3, float f12, float f13, float f14, float f15, float f16, float f17, float f18, float f19);

extern int strtod(int, int);


// src: SYPHON src/lib/libgcc/libgcc_5.c atof
int atof(int a0) {
    return strtod(a0, 0);
}

extern long strtol(const char* s, char** end, int base);


/* atoi: strtol(s, NULL, 10). */
// src: SYPHON src/lib/libgcc/libgcc_5.c atoi
int atoi(const char* s) {
    return (int)strtol(s, 0, 10);
}

