// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsfx.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define MWSFD_GetMaxAlpha func_00162170
#define MWSFD_MakeTblZ16 func_00161C10
#define MWSFD_MakeTblZ32 func_00161CB0
#define SFX_GetCompoMode func_0017CF10
#define SFX_GetMaxAlpha func_0017D2E0
#define SFX_GetOutZoffset func_0017D098
#define SFX_GetOutZscale func_0017D088
#define SFX_MakeTblZ16 func_0017C600
#define SFX_MakeTblZ32 func_0017C668
#define SFX_SetOutZoffset func_0017D090
#define SFX_SetOutZscale func_0017D080
#define mwPlyFxGetCompoMode func_001611D8
#define mwPlyFxGetOutZoffset func_00161510
#define mwPlyFxGetOutZscale func_00161448
#define mwPlyFxSetOutZoffset func_001614A8
#define mwPlyFxSetOutZscale func_001613E0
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

void mwsfsfx_SetPicFmtToSfx(MwsfdPly *ply, SfxFrame *prm);

int mwsfsfx_CnvPicStructToSfx(MwsfdPly *ply);

SfxChromaFmt mwsfsfx_CnvChromaFmtToSfx(MwsfdPly *ply);

int mwsfsfx_CnvChromaPosToSfx(MwsfdChromaPos position);

void MWSFD_SetSfxCnvTbl(MwsfdPly *ply, int index, int value);

int MWSFD_GetSfxCnvTbl(MwsfdPly *ply, int index);

void mwPlyFxCnvFrmZ16(MwsfdPly *ply, MwsfdFrm *frm, int arg);

void mwPlyFxCnvFrmZ32(MwsfdPly *ply, MwsfdFrm *frm, int arg);

void mwPlyFxSetCompoMode(MwsfdPly *ply, int mode);

void MWSFSFX_SetCompoMode(MwsfdPly *ply, int mode);


extern char D_00228570[];
// src: DW4 src/cri/mwsfsfx.c mwPlyFxGetCompoMode
int mwPlyFxGetCompoMode(MwsfdPly *ply) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00228570 /* "E2011915: mwPlyFxGetCompoMode: handle is invalid." */);
        return 0;
    }
    return SFX_GetCompoMode(MWSFSFX_GetSfxHn(ply));
}

void MWSFSFX_SetFxType(MwsfdPly *ply, int value);

void MWSFSFX_SetColAdj(MwsfdPly *ply, int value);

void MWSFD_SetColAdj(MwsfdPly *ply, int value);

void MWSFD_GetColAdj(MwsfdPly *ply);

void mwPlyFxSetOutBufPitchHeight(MwsfdPly *ply, int a, int b);

void mwPlyFxGetOutBufPitchHeight(MwsfdPly *ply, int *width, int *height);

void mwPlyFxSetOutBufSize(MwsfdPly *ply, int a, int b);

void mwPlyFxGetOutBufSize(MwsfdPly *ply, int *width, int *height);

void MWSFSFX_SetOutBufSize(MwsfdPly *ply, int a, int b, int c);


extern char D_00228620[];
// src: DW4 src/cri/mwsfsfx.c mwPlyFxSetOutZscale
void mwPlyFxSetOutZscale(MwsfdPly *ply, int value) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00228620 /* "E2011918: mwPlyFxSetOutZscale: handle is invalid." */);
        return;
    }
    SFX_SetOutZscale(MWSFSFX_GetSfxHn(ply), value);
}


extern char D_00228658[];
// src: DW4 src/cri/mwsfsfx.c mwPlyFxGetOutZscale
int mwPlyFxGetOutZscale(MwsfdPly *ply) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00228658 /* "E2011919: mwPlyFxGetOutZscale: handle is invalid." */);
        return 0;
    }
    return SFX_GetOutZscale(MWSFSFX_GetSfxHn(ply));
}


extern char D_00228690[];
// src: DW4 src/cri/mwsfsfx.c mwPlyFxSetOutZoffset
void mwPlyFxSetOutZoffset(MwsfdPly *ply, int value) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00228690 /* "E2011920: mwPlyFxSetOutZoffset: handle is invalid." */);
        return;
    }
    SFX_SetOutZoffset(MWSFSFX_GetSfxHn(ply), value);
}


extern char D_002286C8[];
// src: DW4 src/cri/mwsfsfx.c mwPlyFxGetOutZoffset
int mwPlyFxGetOutZoffset(MwsfdPly *ply) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_002286C8 /* "E2011921: mwPlyFxGetOutZoffset: handle is invalid." */);
        return 0;
    }
    return SFX_GetOutZoffset(MWSFSFX_GetSfxHn(ply));
}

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

void mwPlyFxSetZclip(MwsfdPly *ply, float zmin, float zmax);

void mwPlyFxGetZclip(MwsfdPly *ply, float *zmin, float *zmax);

void MWSFD_GetAinfAll(MwsfdPly *ply, char **addr, int *size);

void MWSFD_GetAinfFx(MwsfdPly *ply, char **data, int *size);

void MWSFD_GetZfrmRange(MwsfdPly *ply, MwsfdFrm *frm, int *first, int *second);

void mwPlyFxSetLumiPrm(MwsfdPly *ply, int a, int b, int mode);

void mwPlyFxGetLumiPrm(MwsfdPly *ply, int *first, int *second, MwsfdLumiKey *flag);

void mwPlyFxSetAlp3Prm(MwsfdPly *ply, unsigned char a, unsigned char b, unsigned char c);

void mwPlyFxGetAlp3Prm(MwsfdPly *ply, unsigned char *a, unsigned char *b, unsigned char *c);


extern char D_00228788[];
extern char D_002287B8[];
// src: DW4 src/cri/mwsfsfx.c MWSFD_MakeTblZ16
void MWSFD_MakeTblZ16(MwsfdPly *ply, MwsfdFrm *frm) {
    SfxFrame prm;
    void *sfx;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00228788 /* "E202283: MWSFD_MakeTblZ16: handle is invalid." */);
        return;
    }
    if (frm->bufadr == 0) {
        MWSFSVM_Error(D_002287B8 /* "E202284: MWSFD_MakeTblZ16: getfrm is failed." */);
        return;
    }
    sfx = MWSFSFX_GetSfxHn(ply);
    mwsfsfx_CnvFrmInfToSfx(ply, frm, &prm);
    SFX_MakeTblZ16(sfx, &prm);
}


extern char D_002287E8[];
extern char D_00228818[];
// src: DW4 src/cri/mwsfsfx.c MWSFD_MakeTblZ32
void MWSFD_MakeTblZ32(MwsfdPly *ply, MwsfdFrm *frm) {
    SfxFrame prm;
    void *sfx;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_002287E8 /* "E202285: MWSFD_MakeTblZ32: handle is invalid." */);
        return;
    }
    if (frm->bufadr == 0) {
        MWSFSVM_Error(D_00228818 /* "E202286: MWSFD_MakeTblZ32: getfrm is failed." */);
        return;
    }
    sfx = MWSFSFX_GetSfxHn(ply);
    mwsfsfx_CnvFrmInfToSfx(ply, frm, &prm);
    SFX_MakeTblZ32(sfx, &prm);
}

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


extern char D_00228958[];
// src: DW4 src/cri/mwsfsfx.c MWSFD_GetMaxAlpha
int MWSFD_GetMaxAlpha(MwsfdPly *ply) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00228958 /* "E304161: MWSFD_GetMaxAlpha: handle is invalid." */);
        return 0;
    }
    return SFX_GetMaxAlpha(MWSFSFX_GetSfxHn(ply));
}

void MWSFD_SetZTblCbFn(MwsfdPly *ply, SfxZCbFn fn);

void mwsfsfx_SetCompoMode(MwsfdPly *ply);

void mwPlySetCnvBottomUp(MwsfdPly *ply, int value);

int mwPlyGetCnvBottomUp(MwsfdPly *ply);

void MWSFD_SetOptimizeSpeed(int sw);
