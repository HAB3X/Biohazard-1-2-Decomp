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


extern char D_002218A0[];
extern char D_002218D8[];
extern char D_00221920[];
// src: DW4 src/cri/mwsfsfx.c mwPlyFxSetCompoMode
void mwPlyFxSetCompoMode(MwsfdPly *ply, int mode) {
    int compo = mode;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_002218A0 /* "E201214: mwPlyFxSetCompoMode: handle is invalid." */);
        return;
    }
    if (ply->addInfSj == 0) {
        if (mode == 0x101) {
            MWSFSVM_Error(D_002218D8 /* "E204011: mwPlyFxSetCompoMode: COMPO_Z needs setting in MWPLY Creation." */);
            return;
        }
        if (mode == 0) {
            MWSFSVM_Error(D_00221920 /* "E204012: mwPlyFxSetCompoMode: COMPO_AUTO needs setting in MWPLY Creation." */);
            return;
        }
    }
    MWSFSFX_SetCompoMode(ply, compo); /* Outbreak's takes the mode as it is */
}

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
