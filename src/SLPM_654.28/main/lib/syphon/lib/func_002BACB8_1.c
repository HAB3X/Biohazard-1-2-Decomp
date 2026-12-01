// cc: ee-gcc2.96 -O2 -G0
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/func_00186878.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00186878 func_001868C0
#define func_00187E68 _sceMcCoreWritePage
#include "syphon/types.h"
typedef struct { char pad[0x184]; } R_AD00;
extern char D_00211FC2[];
extern int func_00187E68(int a, int b, int c, int d);

// src: SYPHON src/lib/func_00186878.c func_00186878
int func_00186878(int a, int b, int c, int d) {
    int s = *(unsigned short*)(D_00211FC2 + a * 0x184); return func_00187E68(a, b, c * s, s * d);
}
