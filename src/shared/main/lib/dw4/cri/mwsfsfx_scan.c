// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsfx.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "dw4/cri/sfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfdply_ob.h" /* Outbreak's layout */
#include "dw4/cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "dw4/cri/mwply_ob.h" /* Outbreak's layout of the player handle */
#include "dw4/cri/mwply.h"
#include "dw4/cri/sfx.h"
#include "dw4/string.h"
#include "dw4/cri/cri_mwsfd.h"
#include "dw4/cri/sfd.h"
#include "dw4/cri/sj.h"

void mwsfsfx_SfxErrCbFn(void *ctx, char *msg);
int mwsfsfx_CnvFrmFmtTypeToSfx(unsigned int format);
void mwsfsfx_SetYcc420plnInfToSfx(MwsfdFrm *frm, SfxFrame *prm);
int mwsfsfx_SetNfrm(MwsfdFrm *frm, SfxFrame *prm);
void mwsfsfx_SetSfxBufInf(SfxPlane *plane, int addr, int pitch, int height);
void mwsfsfx_SetSfxInfTag(MwsfdPly *ply, MwsfdFrm *frm, SfxFrame *prm);
void mwsfsfx_SetPicFmtToSfx(MwsfdPly *ply, SfxFrame *prm);
int mwsfsfx_CnvPicStructToSfx(MwsfdPly *ply) __asm__("mwsfsfx_CnvPictureStructure");
int mwsfsfx_CnvPicStructToSfx(MwsfdPly *ply);
SfxChromaFmt mwsfsfx_CnvChromaFmtToSfx(MwsfdPly *ply) __asm__("mwsfsfx_CnvSfxChromaFormat");
SfxChromaFmt mwsfsfx_CnvChromaFmtToSfx(MwsfdPly *ply);
int mwsfsfx_CnvChromaPosToSfx(MwsfdChromaPos position);
void MWSFSFX_SetOutBufSize(MwsfdPly *ply, int a, int b, int c);
void mwsfd_GetCriTags(MwsfdPly *ply) __asm__("mwsftag_GetAinfFromSj");
void mwsfd_GetCriTags(MwsfdPly *ply);
void mwsftag_GetSFXinfFromAinf(MwsfdPly *ply);
int MWSFTAG_ClearUsrSj(MwsfdPly *ply);

void MWSFSFX_Init(void);

void mwsfsfx_SfxErrCbFn(void *ctx, char *msg);

void MWSFSFX_Finish(void);

int MWSFSFX_CalcHnWorkSiz(int width, int height);

SfxHn *MWSFSFX_Create(int work, int wksize, int a2, int a3);

void MWSFSFX_Destroy(void *sfx);

void *MWSFSFX_GetSfxHn(MwsfdPly *ply);

void MWSFSFX_SetSfxHn(MwsfdPly *ply, void *sfx);

void mwsfsfx_CnvFrmInfToSfx(MwsfdPly *ply, MwsfdFrm *frm, SfxFrame *prm);

void MWSFD_CnvFrmInfToSfx(MwsfdPly *ply, MwsfdFrm *frm, SfxFrame *prm);

void mwsfsfx_CnvFrmInfToSfx(MwsfdPly *ply, MwsfdFrm *frm, SfxFrame *prm);

int mwsfsfx_CnvFrmFmtTypeToSfx(unsigned int format);

void mwsfsfx_SetYcc420plnInfToSfx(MwsfdFrm *frm, SfxFrame *prm);

int mwsfsfx_SetNfrm(MwsfdFrm *frm, SfxFrame *prm);

void mwsfsfx_SetSfxBufInf(SfxPlane *plane, int addr, int pitch, int height);

void mwsfsfx_SetSfxInfTag(MwsfdPly *ply, MwsfdFrm *frm, SfxFrame *prm);


// src: DW4 src/cri/mwsfsfx.c mwsfsfx_SetPicFmtToSfx
void mwsfsfx_SetPicFmtToSfx(MwsfdPly *ply, SfxFrame *prm) {
    SfxPicFmt *dst = &prm->fmt;
    MwsfdPicInf *src;

    dst->pictureStructure = mwsfsfx_CnvPicStructToSfx(ply);
    src = &ply->pic;
    dst->chromaFormat = mwsfsfx_CnvChromaFmtToSfx(ply);
    dst->progressiveFrame = src->progressiveFrame;
    dst->topFieldFirst = src->topFieldFirst;
    dst->repeatFirstField = src->repeatFirstField;
    dst->chromaPosH = mwsfsfx_CnvChromaPosToSfx(src->chromaPosH);
    dst->chromaPosV = mwsfsfx_CnvChromaPosToSfx(src->chromaPosV);
}


extern char D_00221550[];
// src: DW4 src/cri/mwsfsfx.c mwsfsfx_CnvPicStructToSfx
int mwsfsfx_CnvPicStructToSfx(MwsfdPly *ply) {
    int result = 3;

    switch (ply->pic.pictureStructure) {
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
        MWSFSVM_Error(D_00221550 /* "E301272 : picture_structure is invalid." */);
        break;
    }
    return result;
}


extern char D_00221578[];
// src: DW4 src/cri/mwsfsfx.c mwsfsfx_CnvChromaFmtToSfx
SfxChromaFmt mwsfsfx_CnvChromaFmtToSfx(MwsfdPly *ply) {
    SfxChromaFmt result = SFX_CHROMA_FMT_1;

    switch (ply->pic.chromaFormat) {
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
        MWSFSVM_Error(D_00221578 /* "E301273 : chroma_format is invalid." */);
        break;
    }
    return result;
}

int mwsfsfx_CnvChromaPosToSfx(MwsfdChromaPos position);

void MWSFD_SetSfxCnvTbl(MwsfdPly *ply, int index, int value);

int MWSFD_GetSfxCnvTbl(MwsfdPly *ply, int index);

void mwPlyFxCnvFrmZ16(MwsfdPly *ply, MwsfdFrm *frm, int arg);

void mwPlyFxCnvFrmZ32(MwsfdPly *ply, MwsfdFrm *frm, int arg);

void mwPlyFxSetCompoMode(MwsfdPly *ply, int mode);

void MWSFSFX_SetCompoMode(MwsfdPly *ply, int mode);

int mwPlyFxGetCompoMode(MwsfdPly *ply);

void MWSFSFX_SetFxType(MwsfdPly *ply, int value);

void MWSFSFX_SetColAdj(MwsfdPly *ply, int value);

void MWSFD_SetColAdj(MwsfdPly *ply, int value);

void MWSFD_GetColAdj(MwsfdPly *ply);

void mwPlyFxSetOutBufPitchHeight(MwsfdPly *ply, int a, int b);

void mwPlyFxGetOutBufPitchHeight(MwsfdPly *ply, int *width, int *height);

void mwPlyFxSetOutBufSize(MwsfdPly *ply, int a, int b);

void mwPlyFxGetOutBufSize(MwsfdPly *ply, int *width, int *height);

void MWSFSFX_SetOutBufSize(MwsfdPly *ply, int a, int b, int c);

void mwPlyFxSetOutZscale(MwsfdPly *ply, int value);

int mwPlyFxGetOutZscale(MwsfdPly *ply);

void mwPlyFxSetOutZoffset(MwsfdPly *ply, int value);

int mwPlyFxGetOutZoffset(MwsfdPly *ply);

int mwsftag_IsPlayM1V(MwsfdPly *ply);

int MWSFTAG_IsUseAinfSj(MwsfdCreInf *cre);


extern char D_00221B00[];
// src: DW4 src/cri/mwsfsfx.c MWSFTAG_CreateAinfSj
SfdSj *MWSFTAG_CreateAinfSj(MwsfdPly *ply) {
    SfdSj *sj;

    if (MWSFTAG_IsUseAinfSj(&ply->cre) == 0) {
        return 0;
    }
    sj = SJRBF_Create(ply->addInfBase, ply->addInfSize, 0);
    if (sj == 0) {
        MWSFSVM_Error(D_00221B00 /* "E201211 mwPlyCreate: can't create AddInfSJ" */);
        mwSfdDestroy(ply);
        return 0;
    }
    return sj;
}


// src: DW4 src/cri/mwsfsfx.c MWSFTAG_DestroyAinfSj
void MWSFTAG_DestroyAinfSj(MwsfdPly *ply) {
    SfdSj *sj = ply->addInfSj;

    if (sj != 0) {
        sj->vtbl->destroy(sj);
    }
}


// src: DW4 src/cri/mwsfsfx.c MWSFTAG_SetAinfSj
int MWSFTAG_SetAinfSj(MwsfdPly *ply) {
    SfdSj *sj;

    if (mwsftag_IsPlayM1V(ply) == 1) {
        return 0;
    }
    sj = ply->addInfSj;
    if (sj == 0) {
        return 0;
    }
    if (SFD_SetUsrSj(ply->sfd, 2, sj, 0) != 0) {
        return -1;
    }
    return 0;
}

void mwsfsfx_ResetAddInf(MwsfdPly *ply);


// src: DW4 src/cri/mwsfsfx.c MWSFTAG_ResetAinfSj
void MWSFTAG_ResetAinfSj(MwsfdPly *ply) {
    SfdSj *sj = ply->addInfSj;

    if (sj != 0) {
        sj->vtbl->reset(sj);
    }
}


// src: DW4 src/cri/mwsfsfx.c MWSFTAG_SetTagInf
void MWSFTAG_SetTagInf(MwsfdPly *ply) {
    MwsfdAddInf *inf = &ply->addInf;

    if (ply->addInfSj != 0 && inf->valid != 1) {
        mwsfd_GetCriTags(ply);
        mwsftag_GetSFXinfFromAinf(ply);
    }
}


// src: DW4 src/cri/mwsfsfx.c mwsfsfx_UpdateAddInf
void mwsfsfx_UpdateAddInf(MwsfdPly *ply) __asm__("MWSFTAG_UpdateTagInf");
void mwsfsfx_UpdateAddInf(MwsfdPly *ply) {
    if (ply->addInfSj == 0) {
        return;
    }
    mwsfd_GetCriTags(ply);
    mwsftag_GetSFXinfFromAinf(ply);
}


extern char D_00221B30[];
extern char D_00221B38[];
// src: DW4 src/cri/mwsfsfx.c mwsfd_GetCriTags
void mwsfd_GetCriTags(MwsfdPly *ply) {
    SfdSjChunk in;
    SfdSjChunk out;
    SfdSjChunk chunk;
    MwsfdAddInf *inf = &ply->addInf;
    SfdSj *sj = ply->addInfSj;
    MwsfdUsrBuf *ub;
    int size;

    size = sj->vtbl->getNumData(sj, 1);
    if (size == 0) {
        inf->addr = 0;
        inf->size = 0;
        inf->valid = 1;
        return;
    }
    in.data = ply->addInfBase;
    in.len = size;
    if (SJ_SearchTag(&in, D_00221B30 /* "CRITAGS" */, D_00221B38 /* "CRITAGE" */, &out) == 0) {
        inf->addr = 0;
        inf->size = 0;
        inf->valid = 1;
        return;
    }
    ub = &ply->usrBuf;
    if (ub->buf != 0) {
        memcpy(ub->buf, out.data, out.len);
        inf->addr = ub->buf;
        inf->size = out.len;
        inf->valid = 1;
        sj->vtbl->getChunk(sj, 1, 0x7FFFFFFF, &chunk);
        sj->vtbl->putChunk(sj, 0, &chunk);
        sj->vtbl->reset(sj);
        return;
    }
    inf->addr = out.data;
    inf->size = out.len;
    inf->valid = 1;
    MWSFTAG_ClearUsrSj(ply);
}


extern char D_00221B40[];
// src: DW4 src/cri/mwsfsfx.c mwPlyAttachAddInfBuf
void mwPlyAttachAddInfBuf(MwsfdPly *ply, char *buf, int size) {
    MwsfdUsrBuf *ub = &ply->usrBuf;

    if (size < 0x20000) {
        MWSFSVM_Error(D_00221B40 /* "W2121001 : mwPlyAttachAddInfBuf(): bufsize is short." */);
    }
    ub->buf = buf;
    ub->size = size;
}


extern char D_00221B78[];
extern char D_00221B80[];
// src: DW4 src/cri/mwsfsfx.c mwsftag_GetSFXinfFromAinf
void mwsftag_GetSFXinfFromAinf(MwsfdPly *ply) {
    SfdSjChunk in;
    SfdSjChunk out;
    MwsfdAddInf *inf = &ply->addInf;
    void *sfx = ply->sfx;

    if (inf->addr == 0) {
        SFX_SetTagInf(sfx, 0, 0);
        return;
    }
    in.data = inf->addr;
    in.len = inf->size;
    if (SJ_SearchTag(&in, D_00221B78 /* "SFXINFS" */, D_00221B80 /* "SFXINFE" */, &out) == 0) {
        SFX_SetTagInf(sfx, 0, 0);
        return;
    }
    SFX_SetTagInf(sfx, out.data, out.len);
}


// src: DW4 src/cri/mwsfsfx.c MWSFTAG_ClearUsrSj
int MWSFTAG_ClearUsrSj(MwsfdPly *ply) {
    if (mwsftag_IsPlayM1V(ply) == 1) {
        return 0;
    }
    if (ply->addInfSj == 0) {
        return 0;
    }
    if (SFD_SetUsrSj(ply->sfd, 2, 0, 0) != 0) {
        return -1;
    }
    return 0;
}

void mwPlyFxSetZclip(MwsfdPly *ply, float zmin, float zmax);

void mwPlyFxGetZclip(MwsfdPly *ply, float *zmin, float *zmax);

void MWSFD_GetAinfAll(MwsfdPly *ply, char **addr, int *size);


// src: DW4 src/cri/mwsfsfx.c MWSFD_GetAinfFx
void MWSFD_GetAinfFx(MwsfdPly *ply, char **data, int *size) {
    SfdSjChunk zinf;

    SFX_GetTagInf(ply->sfx, &zinf.data, &zinf.len);
    *data = zinf.data;
    *size = zinf.len;
}

void MWSFD_GetZfrmRange(MwsfdPly *ply, MwsfdFrm *frm, int *first, int *second);

void mwPlyFxSetLumiPrm(MwsfdPly *ply, int a, int b, int mode);

void mwPlyFxGetLumiPrm(MwsfdPly *ply, int *first, int *second, MwsfdLumiKey *flag);

void mwPlyFxSetAlp3Prm(MwsfdPly *ply, unsigned char a, unsigned char b, unsigned char c);

void mwPlyFxGetAlp3Prm(MwsfdPly *ply, unsigned char *a, unsigned char *b, unsigned char *c);

void MWSFD_MakeTblZ16(MwsfdPly *ply, MwsfdFrm *frm);

void MWSFD_MakeTblZ32(MwsfdPly *ply, MwsfdFrm *frm);

void MWSFSFX_SetPicUsrDat(MwsfdPly *ply, char *ud, int size);

int MWSFSFX_IsFrmCcs(MwsfdPly *ply);

void MWSFSFX_GetSudVersion(MwsfdPly *ply);

int MWSFD_IsFrmDivField(MwsfdPly *ply);

void MWSFD_IsFrmCcs(MwsfdPly *ply);

int MWSFD_IsFrmIntl(MwsfdPly *ply);

int MWSFD_GetFrmExtScan(MwsfdPly *ply);

int MWSFD_GetFrmExtFlag(MwsfdPly *ply);

int MWSFD_GetFrmExtVal0(MwsfdPly *ply);

int MWSFD_GetFrmExtVal1(MwsfdPly *ply);

int MWSFD_GetFrmExtVal2(MwsfdPly *ply);

int MWSFD_GetFrmExtVal3(MwsfdPly *ply);

void MWSFD_SetSplitField(MwsfdPly *ply, int value);

int MWSFD_GetSplitField(MwsfdPly *ply);

void MWSFD_SetProgOut(MwsfdPly *ply, int value);

int MWSFD_GetProgOut(MwsfdPly *ply);

void MWSFD_SetCcirFx(int value);

int MWSFD_GetCcirFx(void);

void MWSFD_SetMaxAlpha(MwsfdPly *ply, int value);

int MWSFD_GetMaxAlpha(MwsfdPly *ply);

void MWSFD_SetZTblCbFn(MwsfdPly *ply, SfxZCbFn fn);

void mwsfsfx_SetCompoMode(MwsfdPly *ply);

void mwPlySetCnvBottomUp(MwsfdPly *ply, int value);

int mwPlyGetCnvBottomUp(MwsfdPly *ply);

void MWSFD_SetOptimizeSpeed(int sw);
