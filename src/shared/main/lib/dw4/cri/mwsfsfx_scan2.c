// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsfx.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#include "dw4/cri/sfx_ob.h" /* Outbreak's layout */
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
int mwsfsfx_CnvPicStructToSfx(MwsfdPly *ply);
SfxChromaFmt mwsfsfx_CnvChromaFmtToSfx(MwsfdPly *ply);
int mwsfsfx_CnvChromaPosToSfx(MwsfdChromaPos position);
void MWSFSFX_SetOutBufSize(MwsfdPly *ply, int a, int b, int c);
void mwsfd_GetCriTags(MwsfdPly *ply);
void mwsftag_GetSFXinfFromAinf(MwsfdPly *ply);
int MWSFTAG_ClearUsrSj(MwsfdPly *ply);

void MWSFSFX_Init(void);

void mwsfsfx_SfxErrCbFn(void *ctx, char *msg);

void MWSFSFX_Finish(void);

int MWSFSFX_CalcHnWorkSiz(int width, int height);

SfxHn *MWSFSFX_Create(int work, int wksize, int a2, int a3);

void MWSFSFX_Destroy(void *sfx);


// src: DW4 src/cri/mwsfsfx.c MWSFSFX_GetSfxHn
void *MWSFSFX_GetSfxHn(MwsfdPly *ply) {
    return ply->sfx;
}


// src: DW4 src/cri/mwsfsfx.c MWSFSFX_SetSfxHn
void MWSFSFX_SetSfxHn(MwsfdPly *ply, void *sfx) {
    ply->sfx = sfx;
}

void mwsfsfx_CnvFrmInfToSfx(MwsfdPly *ply, MwsfdFrm *frm, SfxFrame *prm);

void MWSFD_CnvFrmInfToSfx(MwsfdPly *ply, MwsfdFrm *frm, SfxFrame *prm);

void mwsfsfx_CnvFrmInfToSfx(MwsfdPly *ply, MwsfdFrm *frm, SfxFrame *prm);

int mwsfsfx_CnvFrmFmtTypeToSfx(unsigned int format);

void mwsfsfx_SetYcc420plnInfToSfx(MwsfdFrm *frm, SfxFrame *prm);

int mwsfsfx_SetNfrm(MwsfdFrm *frm, SfxFrame *prm);

void mwsfsfx_SetSfxBufInf(SfxPlane *plane, int addr, int pitch, int height);

void mwsfsfx_SetSfxInfTag(MwsfdPly *ply, MwsfdFrm *frm, SfxFrame *prm);

void mwsfsfx_SetPicFmtToSfx(MwsfdPly *ply, SfxFrame *prm);

int mwsfsfx_CnvPicStructToSfx(MwsfdPly *ply);

SfxChromaFmt mwsfsfx_CnvChromaFmtToSfx(MwsfdPly *ply);

int mwsfsfx_CnvChromaPosToSfx(MwsfdChromaPos position);


// src: DW4 src/cri/mwsfsfx.c MWSFD_SetSfxCnvTbl
void MWSFD_SetSfxCnvTbl(MwsfdPly *ply, int index, int value) {
    SFX_SetCnvTable(ply->sfx, index, value);
}


// src: DW4 src/cri/mwsfsfx.c MWSFD_GetSfxCnvTbl
int MWSFD_GetSfxCnvTbl(MwsfdPly *ply, int index) {
    return SFX_GetCnvTable(ply->sfx, index);
}

void mwPlyFxCnvFrmZ16(MwsfdPly *ply, MwsfdFrm *frm, int arg);

void mwPlyFxCnvFrmZ32(MwsfdPly *ply, MwsfdFrm *frm, int arg);

void mwPlyFxSetCompoMode(MwsfdPly *ply, int mode);

void MWSFSFX_SetCompoMode(MwsfdPly *ply, int mode);

int mwPlyFxGetCompoMode(MwsfdPly *ply);

void MWSFSFX_SetFxType(MwsfdPly *ply, int value);


// src: DW4 src/cri/mwsfsfx.c MWSFSFX_SetColAdj
void MWSFSFX_SetColAdj(MwsfdPly *ply, int value) {
    SFX_SetColAdj(ply->sfx, value);
}

void MWSFD_SetColAdj(MwsfdPly *ply, int value);


// src: DW4 src/cri/mwsfsfx.c MWSFD_GetColAdj
void MWSFD_GetColAdj(MwsfdPly *ply) {
    SFX_GetColAdj(ply->sfx);
}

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

SfdSj *MWSFTAG_CreateAinfSj(MwsfdPly *ply);

void MWSFTAG_DestroyAinfSj(MwsfdPly *ply);

int MWSFTAG_SetAinfSj(MwsfdPly *ply);

void mwsfsfx_ResetAddInf(MwsfdPly *ply);

void MWSFTAG_ResetAinfSj(MwsfdPly *ply);

void MWSFTAG_SetTagInf(MwsfdPly *ply);

void mwsfsfx_UpdateAddInf(MwsfdPly *ply);

void mwsfd_GetCriTags(MwsfdPly *ply);

void mwPlyAttachAddInfBuf(MwsfdPly *ply, char *buf, int size);

void mwsftag_GetSFXinfFromAinf(MwsfdPly *ply);

int MWSFTAG_ClearUsrSj(MwsfdPly *ply);


// src: DW4 src/cri/mwsfsfx.c mwPlyFxSetZclip
void mwPlyFxSetZclip(MwsfdPly *ply, float zmin, float zmax) {
    SFX_SetZclip(ply->sfx, zmin, zmax);
}


// src: DW4 src/cri/mwsfsfx.c mwPlyFxGetZclip
void mwPlyFxGetZclip(MwsfdPly *ply, float *zmin, float *zmax) {
    SFX_GetZclip(ply->sfx, zmin, zmax);
}


// src: DW4 src/cri/mwsfsfx.c MWSFD_GetAinfAll
void MWSFD_GetAinfAll(MwsfdPly *ply, char **addr, int *size) {
    MwsfdAddInf *inf = &ply->addInf;

    *addr = inf->addr;
    *size = inf->size;
}

void MWSFD_GetAinfFx(MwsfdPly *ply, char **data, int *size);

void MWSFD_GetZfrmRange(MwsfdPly *ply, MwsfdFrm *frm, int *first, int *second);

void mwPlyFxSetLumiPrm(MwsfdPly *ply, int a, int b, int mode);

void mwPlyFxGetLumiPrm(MwsfdPly *ply, int *first, int *second, MwsfdLumiKey *flag);

void mwPlyFxSetAlp3Prm(MwsfdPly *ply, unsigned char a, unsigned char b, unsigned char c);

void mwPlyFxGetAlp3Prm(MwsfdPly *ply, unsigned char *a, unsigned char *b, unsigned char *c);

void MWSFD_MakeTblZ16(MwsfdPly *ply, MwsfdFrm *frm);

void MWSFD_MakeTblZ32(MwsfdPly *ply, MwsfdFrm *frm);


// src: DW4 src/cri/mwsfsfx.c MWSFSFX_SetPicUsrDat
void MWSFSFX_SetPicUsrDat(MwsfdPly *ply, char *ud, int size) {
    SFX_SetPicUsrDat(ply->sfx, ud, size);
}


// src: DW4 src/cri/mwsfsfx.c MWSFSFX_IsFrmCcs
int MWSFSFX_IsFrmCcs(MwsfdPly *ply) {
    return SFX_GetTypeCcs(ply->sfx);
}

void MWSFSFX_GetSudVersion(MwsfdPly *ply);


// src: DW4 src/cri/mwsfsfx.c MWSFD_IsFrmDivField
int MWSFD_IsFrmDivField(MwsfdPly *ply) {
    return SFX_GetTypeDivField(ply->sfx);
}


// src: DW4 src/cri/mwsfsfx.c MWSFD_IsFrmCcs
void MWSFD_IsFrmCcs(MwsfdPly *ply) {
    MWSFSFX_IsFrmCcs(ply);
}

int MWSFD_IsFrmIntl(MwsfdPly *ply);

int MWSFD_GetFrmExtScan(MwsfdPly *ply);

int MWSFD_GetFrmExtFlag(MwsfdPly *ply);

int MWSFD_GetFrmExtVal0(MwsfdPly *ply);

int MWSFD_GetFrmExtVal1(MwsfdPly *ply);

int MWSFD_GetFrmExtVal2(MwsfdPly *ply);

int MWSFD_GetFrmExtVal3(MwsfdPly *ply);


// src: DW4 src/cri/mwsfsfx.c MWSFD_SetSplitField
void MWSFD_SetSplitField(MwsfdPly *ply, int value) {
    SFX_SetSplitField(ply->sfx, value);
}


// src: DW4 src/cri/mwsfsfx.c MWSFD_GetSplitField
int MWSFD_GetSplitField(MwsfdPly *ply) {
    return SFX_GetSplitField(ply->sfx);
}


// src: DW4 src/cri/mwsfsfx.c MWSFD_SetProgOut
void MWSFD_SetProgOut(MwsfdPly *ply, int value) {
    SFX_SetProgOut(ply->sfx, value);
}


// src: DW4 src/cri/mwsfsfx.c MWSFD_GetProgOut
int MWSFD_GetProgOut(MwsfdPly *ply) {
    return SFX_GetProgOut(ply->sfx);
}

void MWSFD_SetCcirFx(int value);

int MWSFD_GetCcirFx(void);

void MWSFD_SetMaxAlpha(MwsfdPly *ply, int value);

int MWSFD_GetMaxAlpha(MwsfdPly *ply);

void MWSFD_SetZTblCbFn(MwsfdPly *ply, SfxZCbFn fn);

void mwsfsfx_SetCompoMode(MwsfdPly *ply);

void mwPlySetCnvBottomUp(MwsfdPly *ply, int value);

int mwPlyGetCnvBottomUp(MwsfdPly *ply);

void MWSFD_SetOptimizeSpeed(int sw);
