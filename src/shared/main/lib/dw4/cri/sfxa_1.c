// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfxa.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define sfxalp_InitLibWork sfxcnv_CnvFrmARGB8888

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
void SFXA_Init(void) __asm__("SFX_CnvFrmARGB8888");
void SFXA_Init(void) {
    sfxalp_InitLibWork();
}

void sfxalp_InitLibWork(void);


// src: DW4 src/cri/sfxa.c SFXA_Finish
void SFXA_Finish(void) __asm__("SFXZ_Finish");
void SFXA_Finish(void) {
}

SfxaHn *SFXA_Create(void);

SfxaHn *sfxalp_SearchFreeHn(void);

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
