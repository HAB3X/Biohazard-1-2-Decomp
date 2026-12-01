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

extern int sfx_init_cnt;
extern int sfxcnv_forcesplit;
extern SfxLib sfx_libwork;
extern char *volatile sfx_version_ptr;

int SFXA_Destroy();
void SFXZ_Destroy();

char *sfx_GetVersionStr(void);
void sfx_InitLibWork(void);
SfxHn *sfx_SearchFreeHn(void);
void sfx_InitHn(SfxHn *hn, int work, int wksize);
int sfx_IsEnoughHnWorkSize(int wksize, int a, int b);
void SFXSET_SetTblPtn(SfxHn *hn, int value);
void sfxset_ShiftBufInfByLine(SfxPlane *plane, int lines);
void sfx_ClipBufInf(SfxPlane *plane, int first, int second);
void SFXSUD_Init(void);
void SFXSUD_Finish(void);

void SFX_Init(void);

char *sfx_GetVersionStr(void);

void sfx_InitLibWork(void);

void SFX_Finish(void);

void SFX_SetErrFn(SfxErrFn fn, void *obj);

SfxHn *SFX_Create(int work, int wksize, int a2, int a3);

SfxHn *sfx_SearchFreeHn(void);

void sfx_InitHn(SfxHn *hn, int work, int wksize);

int sfx_IsEnoughHnWorkSize(int wksize, int a, int b);

void SFX_Destroy(SfxHn *hn);

void SFXLIB_Error(void *obj, void *info, char *msg);


// src: DW4 src/cri/sfx.c SFX_SetCcirFx
void SFX_SetCcirFx(int value) {
    sfx_libwork.ccirFx = value;
}


// src: DW4 src/cri/sfx.c SFX_GetCcirFx
int SFX_GetCcirFx(void) {
    return sfx_libwork.ccirFx;
}

void SFX_SetForceSplit(int value);

int SFX_GetForceSplit(void);

void SFX_SetZTblCbFn(SfxHn *hn, SfxZCbFn fn);

void SFX_SetZTblCbArg(SfxHn *hn, int arg);

void SFX_SetCompoMode(SfxHn *hn, int value);

int SFX_GetCompoMode(SfxHn *hn);

void SFX_SetFxType(SfxHn *hn, int value);

int SFX_GetFxType(SfxHn *hn);


// src: DW4 src/cri/sfx.c SFX_SetOutBufSize
void SFX_SetOutBufSize(SfxHn *hn, int width, int height) {
    /* matching construct: variant search — stmt order [1, 0]; the unit compiler (Sony EE GCC 2.96 -O2 -G0) keeps independent stores in source order, so the statements follow the retail store order */
    hn->width = width;
    hn->height = height;
}


// src: DW4 src/cri/sfx.c SFX_GetOutBufSize
int SFX_GetOutBufSize(SfxHn *hn, int *width, int *height) {
    int t = hn->width;
    *width = t;
    *height = hn->height;
    return t;
}

void SFX_SetUnitWidth(SfxHn *hn, int value);

void SFX_SetCnvTable(SfxHn *hn, int index, int value);


// src: DW4 src/cri/sfx.c SFX_GetCnvTable
int SFX_GetCnvTable(SfxHn *hn, int index) {
    return hn->tbl[index];
}

void SFXSET_SetTblPtn(SfxHn *hn, int value);

int SFXSET_GetTblPtn(SfxHn *hn);

void SFX_SetTagInf(SfxHn *hn, char *data, int size);

void SFX_GetTagInf(SfxHn *hn, char **data, int *size);


// src: DW4 src/cri/sfx.c SFX_SetOutZscale
void SFX_SetOutZscale(SfxHn *hn, int value) {
    hn->zscale = value;
}

int SFX_GetOutZscale(SfxHn *hn);

void SFX_SetOutZoffset(SfxHn *hn, int value);

int SFX_GetOutZoffset(SfxHn *hn);


// src: DW4 src/cri/sfx.c SFX_SetZclip
void SFX_SetZclip(SfxHn *hn, float zmin, float zmax) {
    SFXZ_SetZclip(hn->zhn, zmin, zmax);
}


// src: DW4 src/cri/sfx.c SFX_GetZclip
void SFX_GetZclip(SfxHn *hn, float *zmin, float *zmax) {
    SFXZ_GetZclip(hn->zhn, zmin, zmax);
}


// src: DW4 src/cri/sfx.c SFX_GetZfrmRange
void SFX_GetZfrmRange(SfxHn *hn, SfxFrame *frm, int *first, int *second) {
    SFXZ_GetZfrmRange(hn->zhn, frm->fno, first, second);
}

void SFX_SetALumiPrm(SfxHn *hn, int lo, int hi, int mode);

void SFX_GetALumiPrm(SfxHn *hn, int *lo, int *hi, int *mode);

void SFX_SetAlp3Prm(SfxHn *hn, int a, int b, int c);

void SFX_GetAlp3Prm(SfxHn *hn, unsigned char *alpha0, unsigned char *alpha1, unsigned char *alpha2);

void SFX_SetColAdj(SfxHn *hn, int value);

int SFX_GetColAdj(SfxHn *hn);

void SFX_SetSplitField(SfxHn *hn, int value);

int SFX_GetSplitField(SfxHn *hn);

void SFX_SetProgOut(SfxHn *hn, int value);

int SFX_GetProgOut(SfxHn *hn);

void SFX_SetCnvBottomUp(SfxHn *hn, int value);

int SFX_GetCnvBottomUp(SfxHn *hn);

void SFX_ShiftYccPtrByLine(SfxFrame *frm, int lines);

void sfxset_ShiftBufInfByLine(SfxPlane *plane, int lines);

void SFX_SetMaxRowToYccPln(SfxFrame *frm, int height);

void sfx_ClipFrame(SfxFrame *frm, int second, int first);

void sfx_ClipBufInf(SfxPlane *plane, int first, int second);

void SFX_SetMaxAlpha(SfxHn *hn, int value);

int SFX_GetMaxAlpha(SfxHn *hn);

void SFX_SetOptimizeSpeed(int sw);

void SFXSUD_Init(void);

void SFXSUD_Finish(void);


// src: DW4 src/cri/sfx.c SFX_SetPicUsrDat
void SFX_SetPicUsrDat(SfxHn *hn, char *ud, int size) {
    int *sud = hn->sud;
    sud[0] = (int)ud;
    sud[1] = size;
}


// src: DW4 src/cri/sfx.c SFX_IsEnablePicUsr
int SFX_IsEnablePicUsr(SfxHn *hn) {
    return hn->sud[0] != 0;
}

int SFX_GetSudVersion(SfxHn *hn);

int SFX_GetTypeDivField(SfxHn *hn);

int SFX_GetTypeCcs(SfxHn *hn);

int SFX_GetTypeIntl(SfxHn *hn);

int SFX_GetExtScan(SfxHn *hn);

int SFX_GetExtFlag(SfxHn *hn);

int SFX_GetExtVal0(SfxHn *hn);

int SFX_GetExtVal1(SfxHn *hn);

int SFX_GetExtVal2(SfxHn *hn);

int SFX_GetExtVal3(SfxHn *hn);
