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

void SFXA_Init(void);


// src: DW4 src/cri/sfxa.c sfxalp_InitLibWork
void sfxalp_InitLibWork(void) {
    memset(&sfxa_lib, 0, sizeof(SfxaLib));
    sfxa_lib.maxhn = 8;
}

void SFXA_Finish(void);

SfxaHn *SFXA_Create(void);


/* matching construct: manual — the in-use word is read through a volatile pointer; retail leaves the loop branch's delay slot empty */
// src: DW4 src/cri/sfxa.c sfxalp_SearchFreeHn
SfxaHn *sfxalp_SearchFreeHn(void) {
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

void sfxalp_InitHn(SfxaHn *hn);

void SFXA_Destroy(volatile int *hn);

void SFXA_MakeAlpLumiTbl(SfxaHn *hn, int unused, CftEntry *table);

void SFXA_MakeAlp3110Tbl(SfxaHn *hn, int unused, CftEntry *table);

void SFXA_MakeAlp3Tbl(SfxaHn *hn, int unused, CftEntry *table);

int SFXA_IsNeedUpdateLumiTbl(SfxaHn *hn);

void SFXA_SetLumiPrm(SfxaHn *hn, int lo, int hi, int mode);

void SFXA_GetLumiPrm(SfxaHn *hn, int *lo, int *hi, int *mode);

void SFXA_SetAlp3Prm(SfxaHn *hn, unsigned char alpha0, unsigned char alpha1, unsigned char alpha2);

void SFXA_GetAlp3Prm(SfxaHn *hn, unsigned char *alpha0, unsigned char *alpha1, unsigned char *alpha2);

void SFX_SetClipping(SfxFrame *frm, int left, int top, int right, int bottom);

void SFX_SetBottomUpBuf(SfxaLineWalk *walk);

void SFX_SetBottomUpPlnBuf(SfxaLineWalk *walk);
