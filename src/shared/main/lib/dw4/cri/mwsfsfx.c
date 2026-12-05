// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsfx.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */

#include "dw4/cri/mwply.h"
#include "dw4/cri/sfx.h"
#include "dw4/string.h"
#include "dw4/cri/cri_mwsfd.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/sj.h"

int mwsfsfx_CnvFrmFmtTypeToSfx(unsigned int format);

void mwsfsfx_SetYcc420plnInfToSfx(MwsfdFrm *frm, SfxFrame *prm);

int mwsfsfx_SetNfrm(MwsfdFrm *frm, SfxFrame *prm);

void mwsfsfx_SetSfxBufInf(SfxPlane *plane, int addr, int pitch, int height);

void mwsfsfx_SetSfxInfTag(MwsfdPly *ply, MwsfdFrm *frm, SfxFrame *prm);

void mwsfsfx_SetPicFmtToSfx(MwsfdPly *ply, SfxFrame *prm);

int mwsfsfx_CnvChromaPosToSfx(MwsfdChromaPos position);

void MWSFSFX_SetOutBufSize(MwsfdPly *ply, int a, int b, int c);

// src: DW4 src/cri/mwsfsfx.c MWSFSFX_CalcHnWorkSiz
int MWSFSFX_CalcHnWorkSiz(int width, int height)  {
    return 6175;
}

// src: DW4 src/cri/mwsfsfx.c MWSFSFX_Create
SfxHn *MWSFSFX_Create(int work, int wksize, int a2, int a3)  {
    return SFX_Create(work, wksize, a2, a3);
}

// src: DW4 src/cri/mwsfsfx.c MWSFSFX_Destroy
void MWSFSFX_Destroy(void *sfx)  {
    SFX_Destroy(sfx);
}

void *MWSFSFX_GetSfxHn(MwsfdPly *ply);

void mwsfsfx_CnvFrmInfToSfx(MwsfdPly *ply, MwsfdFrm *frm, SfxFrame *prm);

// src: DW4 src/cri/mwsfsfx.c MWSFD_CnvFrmInfToSfx
void MWSFD_CnvFrmInfToSfx(MwsfdPly *ply, MwsfdFrm *frm, SfxFrame *prm)  {
    mwsfsfx_CnvFrmInfToSfx(ply, frm, prm);
}

// src: DW4 src/cri/mwsfsfx.c mwsfsfx_CnvFrmInfToSfx
void mwsfsfx_CnvFrmInfToSfx(MwsfdPly *ply, MwsfdFrm *frm, SfxFrame *prm)  {
    prm->frmfmt = mwsfsfx_CnvFrmFmtTypeToSfx(frm->buffmt);
    mwsfsfx_SetYcc420plnInfToSfx(frm, prm);
    mwsfsfx_SetNfrm(frm, prm);
    mwsfsfx_SetSfxInfTag(ply, frm, prm);
    mwsfsfx_SetPicFmtToSfx(ply, prm);
}

extern char D_00221528[];

// src: DW4 src/cri/mwsfsfx.c mwsfsfx_CnvFrmFmtTypeToSfx
int mwsfsfx_CnvFrmFmtTypeToSfx(unsigned int format)  {
    int result;

    switch (format) {
    case 1:
        result = 1;
        break;
    case 2:
        result = 2;
        break;
    case 3:
        result = 3;
        break;
    default:
        MWSFSVM_Error(D_00221528 /* "E201184 : MwsfdBufFmt value is invalid." */);
        result = 3;
        break;
    }
    return result;
}

// src: DW4 src/cri/mwsfsfx.c mwsfsfx_SetYcc420plnInfToSfx
void mwsfsfx_SetYcc420plnInfToSfx(MwsfdFrm *frm, SfxFrame *prm)  {
    int out[6];
    int width = frm->width;
    int height = frm->height;
    int mode = frm->buffmt;

    prm->width = width;
    prm->height = height;
    if (mode != 3) {
        mwsfsfx_SetSfxBufInf(&prm->plane[0], (int)frm->bufadr, width, height);
        return;
    }
    mwPlyCalcYccPlane((int)frm->bufadr, width, height, out);
    mwsfsfx_SetSfxBufInf(&prm->plane[0], out[0], out[3], height);
    mwsfsfx_SetSfxBufInf(&prm->plane[1], out[1], out[4], height);
    mwsfsfx_SetSfxBufInf(&prm->plane[2], out[2], out[5], height);
}

// src: DW4 src/cri/mwsfsfx.c mwsfsfx_SetNfrm
int mwsfsfx_SetNfrm(MwsfdFrm *frm, SfxFrame *prm)  {
    return prm->fno = frm->fno_per_file;
}

// src: DW4 src/cri/mwsfsfx.c mwsfsfx_SetSfxBufInf
void mwsfsfx_SetSfxBufInf(SfxPlane *plane, int addr, int pitch, int height)  {
    /* matching construct: variant search — stmt order [1, 2, 0]; the unit compiler (Sony EE GCC 2.96 -O2 -G0) keeps independent stores in source order, so the statements follow the retail store order */
    plane->addr = addr;
    plane->pitch = pitch;
    plane->height = height;
}

void mwsfsfx_SetSfxInfTag(MwsfdPly *ply, MwsfdFrm *frm, SfxFrame *prm);

void mwsfsfx_SetPicFmtToSfx(MwsfdPly *ply, SfxFrame *prm);

extern char D_002215A0[];

// src: DW4 src/cri/mwsfsfx.c mwsfsfx_CnvChromaPosToSfx
int mwsfsfx_CnvChromaPosToSfx(MwsfdChromaPos position)  {
    int result = 1;

    switch (position) {
    case 0:
        result = 0;
        break;
    case 1:
        result = 1;
        break;
    default:
        MWSFSVM_Error(D_002215A0 /* "E301274 : chromapos is invalid." */);
        break;
    }
    return result;
}

void MWSFSFX_SetCompoMode(MwsfdPly *ply, int mode);

int mwPlyFxGetCompoMode(MwsfdPly *ply);

void MWSFSFX_SetColAdj(MwsfdPly *ply, int value);

// src: DW4 src/cri/mwsfsfx.c MWSFD_SetColAdj
void MWSFD_SetColAdj(MwsfdPly *ply, int value)  {
    MWSFSFX_SetColAdj(ply, value);
}

// src: DW4 src/cri/mwsfsfx.c mwPlyFxSetOutBufPitchHeight
void mwPlyFxSetOutBufPitchHeight(MwsfdPly *ply, int a, int b)  {
    MWSFSFX_SetOutBufSize(ply, a, b, 0);
}

extern char D_002219A8[];

// src: DW4 src/cri/mwsfsfx.c mwPlyFxGetOutBufPitchHeight
void mwPlyFxGetOutBufPitchHeight(MwsfdPly *ply, int *width, int *height)  {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_002219A8 /* "E307092: mwPlyFxGetOutBufPitchHeight: handle is invalid." */);
        return;
    }
    SFX_GetOutBufSize(MWSFSFX_GetSfxHn(ply), width, height);
}

// src: DW4 src/cri/mwsfsfx.c mwPlyFxSetOutBufSize
void mwPlyFxSetOutBufSize(MwsfdPly *ply, int a, int b)  {
    MWSFSFX_SetOutBufSize(ply, a, b, 0);
}

// src: DW4 src/cri/mwsfsfx.c mwPlyFxGetOutBufSize
void mwPlyFxGetOutBufSize(MwsfdPly *ply, int *width, int *height)  {
    mwPlyFxGetOutBufPitchHeight(ply, width, height);
}

extern char D_002219E8[];

// src: DW4 src/cri/mwsfsfx.c MWSFSFX_SetOutBufSize
void MWSFSFX_SetOutBufSize(MwsfdPly *ply, int a, int b, int c)  {
    void *sfx;

    if (!MWSFD_IsEnableHndl(ply)) {
        MWSFSVM_Error(D_002219E8 /* "E306091: MWSFSFX_SetOutBufSize: handle is invalid." */);
        return;
    }
    sfx = MWSFSFX_GetSfxHn(ply);
    SFX_SetOutBufSize(sfx, a, b);
    SFX_SetUnitWidth(sfx, c);
}

extern char D_00221A20[];

// src: DW4 src/cri/mwsfsfx.c mwPlyFxSetOutZscale
void mwPlyFxSetOutZscale(MwsfdPly *ply, int value)  {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221A20 /* "E2011918: mwPlyFxSetOutZscale: handle is invalid." */);
        return;
    }
    SFX_SetOutZscale(MWSFSFX_GetSfxHn(ply), value);
}

extern char D_00221A58[];

// src: DW4 src/cri/mwsfsfx.c mwPlyFxGetOutZscale
int mwPlyFxGetOutZscale(MwsfdPly *ply)  {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221A58 /* "E2011919: mwPlyFxGetOutZscale: handle is invalid." */);
        return 0;
    }
    return SFX_GetOutZscale(MWSFSFX_GetSfxHn(ply));
}

extern char D_00221A90[];

// src: DW4 src/cri/mwsfsfx.c mwPlyFxSetOutZoffset
void mwPlyFxSetOutZoffset(MwsfdPly *ply, int value)  {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221A90 /* "E2011920: mwPlyFxSetOutZoffset: handle is invalid." */);
        return;
    }
    SFX_SetOutZoffset(MWSFSFX_GetSfxHn(ply), value);
}

extern char D_00221AC8[];

// src: DW4 src/cri/mwsfsfx.c mwPlyFxGetOutZoffset
int mwPlyFxGetOutZoffset(MwsfdPly *ply)  {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221AC8 /* "E2011921: mwPlyFxGetOutZoffset: handle is invalid." */);
        return 0;
    }
    return SFX_GetOutZoffset(MWSFSFX_GetSfxHn(ply));
}

// src: DW4 src/cri/mwsfsfx.c mwsftag_IsPlayM1V
int mwsftag_IsPlayM1V(MwsfdPly *ply)  {
    return ply->cre.type == 2;
}

// src: DW4 src/cri/mwsfsfx.c MWSFTAG_IsUseAinfSj
int MWSFTAG_IsUseAinfSj(MwsfdCreInf *cre)  {
    int result;

    switch (cre->addInfMode) {
    case 0:
    case 0x101:
        result = 1;
        break;
    default:
        result = 0;
        break;
    }
    return result;
}

// src: DW4 src/cri/mwsfsfx.c MWSFD_GetZfrmRange
void MWSFD_GetZfrmRange(MwsfdPly *ply, MwsfdFrm *frm, int *first, int *second)  {
    SfxFrame prm;
    void *sfx = MWSFSFX_GetSfxHn(ply);

    mwsfsfx_CnvFrmInfToSfx(ply, frm, &prm);
    SFX_GetZfrmRange(sfx, &prm, first, second);
}

// src: DW4 src/cri/mwsfsfx.c mwPlyFxSetLumiPrm
void mwPlyFxSetLumiPrm(MwsfdPly *ply, int a, int b, int mode)  {
    SFX_SetALumiPrm(MWSFSFX_GetSfxHn(ply), a, b, mode == 1);
}

extern char D_00221B88[];

extern char D_00221BB8[];

// src: DW4 src/cri/mwsfsfx.c MWSFD_MakeTblZ16
void MWSFD_MakeTblZ16(MwsfdPly *ply, MwsfdFrm *frm)  {
    SfxFrame prm;
    void *sfx;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221B88 /* "E202283: MWSFD_MakeTblZ16: handle is invalid." */);
        return;
    }
    if (frm->bufadr == 0) {
        MWSFSVM_Error(D_00221BB8 /* "E202284: MWSFD_MakeTblZ16: getfrm is failed." */);
        return;
    }
    sfx = MWSFSFX_GetSfxHn(ply);
    mwsfsfx_CnvFrmInfToSfx(ply, frm, &prm);
    SFX_MakeTblZ16(sfx, &prm);
}

int SFX_GetMaxAlpha__as_SFX_GetCompoMode(SfxHn *hn) __asm__("SFX_GetCompoMode");

extern char D_00221970[];

// src: DW4 src/cri/mwsfsfx.c MWSFD_GetMaxAlpha
int MWSFD_GetMaxAlpha(MwsfdPly *ply) __asm__("mwPlyFxGetCompoMode");

int MWSFD_GetMaxAlpha(MwsfdPly *ply)  {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221970 /* "E304161: MWSFD_GetMaxAlpha: handle is invalid." */);
        return 0;
    }
    return SFX_GetMaxAlpha__as_SFX_GetCompoMode(MWSFSFX_GetSfxHn(ply));
}

void SFX_SetZTblCbFn__as_SFX_SetCompoMode(SfxHn *hn, SfxZCbFn fn) __asm__("SFX_SetCompoMode");

// src: DW4 src/cri/mwsfsfx.c MWSFD_SetZTblCbFn
void MWSFD_SetZTblCbFn(MwsfdPly *ply, SfxZCbFn fn) __asm__("MWSFSFX_SetCompoMode");

void MWSFD_SetZTblCbFn(MwsfdPly *ply, SfxZCbFn fn)  {
    SFX_SetZTblCbFn__as_SFX_SetCompoMode(MWSFSFX_GetSfxHn(ply), fn);
}
