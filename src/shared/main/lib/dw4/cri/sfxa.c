// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfxa.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/sfx.h"
#include "dw4/string.h"

typedef struct SfxaLib {
    int nhn;
    int maxhn;
    SfxaHn hn[8];
} SfxaLib;

typedef struct SfxaLineWalk {
    int addr;
    int pad4;
    int lines;
    int pitch;
} SfxaLineWalk;

extern SfxaLib sfxa_lib;

SfxaHn *sfxalp_SearchFreeHn(void);
void sfxalp_InitHn(SfxaHn *hn);
void sfxalp_InitLibWork(void);


// src: DW4 src/cri/sfxa.c SFXA_Init
void SFXA_Init(void) {
    sfxalp_InitLibWork();
}

void sfxalp_InitLibWork(void);


// src: DW4 src/cri/sfxa.c SFXA_Finish
void SFXA_Finish(void) {
}


// src: DW4 src/cri/sfxa.c SFXA_Create
SfxaHn *SFXA_Create(void) {
    SfxaHn *hn = sfxalp_SearchFreeHn();

    if (hn == 0) {
        return 0;
    }
    sfxalp_InitHn(hn);
    sfxa_lib.nhn++;
    hn->used = 1;
    return hn;
}

SfxaHn *sfxalp_SearchFreeHn(void);

void sfxalp_InitHn(SfxaHn *hn);


/* matching construct: manual — the in-use word is written through a volatile pointer; retail leaves the branch delay slot empty */
// src: DW4 src/cri/sfxa.c SFXA_Destroy
void SFXA_Destroy(volatile int *hn) {
    if (hn != 0) {
        *hn = 0;
        sfxa_lib.nhn--;
    }
}


// src: DW4 src/cri/sfxa.c SFXA_MakeAlpLumiTbl
void SFXA_MakeAlpLumiTbl(SfxaHn *hn, int unused, CftEntry *table) {
    SfxaPrm *prm = &hn->prm;

    cft_MakeYccTbl(prm->mode, prm->lo, prm->hi, table);
    hn->changed = 0;
}

void SFXA_MakeAlp3110Tbl(SfxaHn *hn, int unused, CftEntry *table);

void SFXA_MakeAlp3Tbl(SfxaHn *hn, int unused, CftEntry *table);


// src: DW4 src/cri/sfxa.c SFXA_IsNeedUpdateLumiTbl
int SFXA_IsNeedUpdateLumiTbl(SfxaHn *hn) {
    return hn->changed;
}


// src: DW4 src/cri/sfxa.c SFXA_SetLumiPrm
void SFXA_SetLumiPrm(SfxaHn *hn, int lo, int hi, int mode) {
    SfxaPrm *prm = &hn->prm;

    prm->mode = mode;
    prm->lo = lo;
    prm->hi = hi;
    hn->changed = 1;
}


// src: DW4 src/cri/sfxa.c SFXA_GetLumiPrm
void SFXA_GetLumiPrm(SfxaHn *hn, int *lo, int *hi, int *mode) {
    SfxaPrm *prm = &hn->prm;

    *mode = prm->mode;
    *lo = prm->lo;
    *hi = prm->hi;
}

void SFXA_SetAlp3Prm(SfxaHn *hn, unsigned char alpha0, unsigned char alpha1, unsigned char alpha2);

void SFXA_GetAlp3Prm(SfxaHn *hn, unsigned char *alpha0, unsigned char *alpha1, unsigned char *alpha2);

void SFX_SetClipping(SfxFrame *frm, int left, int top, int right, int bottom);

void SFX_SetBottomUpBuf(SfxaLineWalk *walk);

void SFX_SetBottomUpPlnBuf(SfxaLineWalk *walk);
