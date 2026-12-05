// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfx.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */

#include "dw4/cri/sfx_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfx.h"
#include "dw4/cri/sud.h"
#include "dw4/string.h"
#include "dw4/cri/sj.h"

typedef struct SfxCbSlot {
    SfxErrFn fn;
    void *obj;
    int count;
} SfxCbSlot;

typedef struct SfxLib {
    int nhn;
    int maxhn;
    SfxCbSlot err;
    int ccirFx;
    SfxHn hn[8];
    int pad984[4];
} SfxLib;

extern SfxLib sfx_libwork;

// src: DW4 src/cri/sfx.c SFX_SetCcirFx
void SFX_SetCcirFx(int value)  {
    sfx_libwork.ccirFx = value;
}

// src: DW4 src/cri/sfx.c SFX_GetCcirFx
int SFX_GetCcirFx(void)  {
    return sfx_libwork.ccirFx;
}

// src: DW4 src/cri/sfx.c SFX_SetOutBufSize
void SFX_SetOutBufSize(SfxHn *hn, int width, int height)  {
    /* matching construct: variant search — stmt order [1, 0]; the unit compiler (Sony EE GCC 2.96 -O2 -G0) keeps independent stores in source order, so the statements follow the retail store order */
    hn->width = width;
    hn->height = height;
}

// src: DW4 src/cri/sfx.c SFX_GetOutBufSize
int SFX_GetOutBufSize(SfxHn *hn, int *width, int *height)  {
    int t = hn->width;
    *width = t;
    *height = hn->height;
    return t;
}

// src: DW4 src/cri/sfx.c SFX_GetCnvTable
int SFX_GetCnvTable(SfxHn *hn, int index)  {
    return hn->tbl[index];
}

// src: DW4 src/cri/sfx.c SFX_SetOutZscale
void SFX_SetOutZscale(SfxHn *hn, int value)  {
    hn->zscale = value;
}

// src: DW4 src/cri/sfx.c SFX_SetZclip
void SFX_SetZclip(SfxHn *hn, float zmin, float zmax)  {
    SFXZ_SetZclip(hn->zhn, zmin, zmax);
}

// src: DW4 src/cri/sfx.c SFX_GetZclip
void SFX_GetZclip(SfxHn *hn, float *zmin, float *zmax)  {
    SFXZ_GetZclip(hn->zhn, zmin, zmax);
}

// src: DW4 src/cri/sfx.c SFX_GetZfrmRange
void SFX_GetZfrmRange(SfxHn *hn, SfxFrame *frm, int *first, int *second)  {
    SFXZ_GetZfrmRange(hn->zhn, frm->fno, first, second);
}

// src: DW4 src/cri/sfx.c SFX_SetPicUsrDat
void SFX_SetPicUsrDat(SfxHn *hn, char *ud, int size)  {
    int *sud = hn->sud;
    sud[0] = (int)ud;
    sud[1] = size;
}

// src: DW4 src/cri/sfx.c SFX_IsEnablePicUsr
int SFX_IsEnablePicUsr(SfxHn *hn)  {
    return hn->sud[0] != 0;
}
