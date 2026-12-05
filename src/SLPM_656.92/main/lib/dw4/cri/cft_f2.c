// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/cft.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#define cft_max_alpha cftlibwork
#include "dw4/cri/cft.h"

extern int cft_max_alpha;

int *CFT_GetVersionStr(void);

// src: DW4 src/cri/cft.c CFT_GetVersionStr
int *CFT_GetVersionStr(void)  {
    return &cft_max_alpha;
}

// src: DW4 src/cri/cft.c CFT_GetMaxAlpha
int CFT_GetMaxAlpha(void)  {
    return *CFT_GetVersionStr();
}
