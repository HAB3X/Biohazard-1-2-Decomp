// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfxa.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/cri/sfx_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfx.h"
#include "dw4/string.h"

typedef struct SfxaLib {
    int nhn;
    int maxhn;
    SfxaHn hn[8];
} SfxaLib;

extern SfxaLib sfxa_lib;

SfxaHn *sfxalp_SearchFreeHn(void);

void sfxalp_InitLibWork(void);

// src: DW4 src/cri/sfxa.c sfxalp_InitLibWork
void sfxalp_InitLibWork(void)  {
    memset(&sfxa_lib, 0, sizeof(SfxaLib));
    sfxa_lib.maxhn = 8;
}

/* matching construct: manual — the in-use word is read through a volatile pointer; retail leaves the loop branch's delay slot empty */
// src: DW4 src/cri/sfxa.c sfxalp_SearchFreeHn
SfxaHn *sfxalp_SearchFreeHn(void)  {
    int maxhn = sfxa_lib.maxhn;
    SfxaHn *tbl = sfxa_lib.hn;
    volatile SfxaHn *hn;
    int i;

    for (i = 0; i < maxhn; i++) {
        hn = &tbl[i];
        if (hn->used == 0) {
            return (SfxaHn *)hn;
        }
    }
    return 0;
}

void sfxalp_InitHn(int *hn) {
    int *p = hn + 2;

    p[0] = 0;
    p[1] = 31;
    p[2] = 100;
    hn[1] = 1;
}
