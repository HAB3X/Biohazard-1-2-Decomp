// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfxz.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/cri/sfx_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfx.h"
#include "dw4/stdio.h"
#include "dw4/string.h"
#include "dw4/cri/sj.h"
#include "dw4/support/softfloat.h"

void sfxzmv_GetZfrmInf(SfxZHn *zhn, char *tag, char *endtag, char **data, int *size);

extern char D_002230D0[];

extern char D_002230E0[];

extern char D_002230E8[];

extern char D_002230F0[];

extern char D_002230F8[];

// src: DW4 src/cri/sfxz.c SFXZ_GetZfrmRange
void SFXZ_GetZfrmRange(SfxZHn *zhn, int frame, int *first, int *second)  {
    char *p;
    int len;
    int n; /* 32-bit in Outbreak's */
    int x, y, z;
    char *str;
    sfxzmv_GetZfrmInf(zhn, D_002230E0 /* "ZMFSIZE" */, D_002230D0 /* "SFXINFE" */, &p, &len);
    if (p == 0) {
        *first = 0;
        *second = 0x7FFFFFFF;
        return;
    }
    sscanf(p, D_002230E8 /* "%lx" */, &n);
    sfxzmv_GetZfrmInf(zhn, D_002230F0 /* "ZMFDATA" */, D_002230D0 /* "SFXINFE" */, &p, &len);
    str = p;
    if (str == 0) {
        *first = 0x7FFFFFFF;
        return;
    }
    sscanf(str + n * frame, D_002230F8 /* "%lx %lx %lx" */, &x, &y, &z);
    *first = y;
    *second = z;
}
