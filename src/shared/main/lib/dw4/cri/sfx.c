// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfx.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define SUD_AnalyExtFlag SUD_AnalyTypeDivField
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


// src: DW4 src/cri/sfx.c sfx_InitLibWork
void sfx_InitLibWork(void) {
    memset(&sfx_libwork, 0, sizeof(SfxLib));
    sfx_libwork.maxhn = 8;
    SFX_SetCcirFx(1);
    CFT_Init();
    CFT_Ycc420rgbToArgb8888();
}

void SFX_Finish(void);

void SFX_SetErrFn(SfxErrFn fn, void *obj);

SfxHn *SFX_Create(int work, int wksize, int a2, int a3);


/* matching construct: manual — the in-use word is read through a volatile pointer; retail leaves the loop branch's delay slot empty */
// src: DW4 src/cri/sfx.c sfx_SearchFreeHn
SfxHn *sfx_SearchFreeHn(void) {
    int maxhn = sfx_libwork.maxhn;
    SfxHn *tbl = sfx_libwork.hn;
    volatile SfxHn *hn;
    int i;

    for (i = 0; i < maxhn; i++) {
        hn = &tbl[i];
        if (hn->used == 0) {
            return (SfxHn *)hn;
        }
    }
    return 0;
}

void sfx_InitHn(SfxHn *hn, int work, int wksize);

int sfx_IsEnoughHnWorkSize(int wksize, int a, int b);

void SFX_Destroy(SfxHn *hn);

void SFXLIB_Error(void *obj, void *info, char *msg);

void SFX_SetCcirFx(int value);

int SFX_GetCcirFx(void);

void SFX_SetForceSplit(int value);

int SFX_GetForceSplit(void);

void SFX_SetZTblCbFn(SfxHn *hn, SfxZCbFn fn);

void SFX_SetZTblCbArg(SfxHn *hn, int arg);

void SFX_SetCompoMode(SfxHn *hn, int value);

int SFX_GetCompoMode(SfxHn *hn);

void SFX_SetFxType(SfxHn *hn, int value);

int SFX_GetFxType(SfxHn *hn);

void SFX_SetOutBufSize(SfxHn *hn, int width, int height);

int SFX_GetOutBufSize(SfxHn *hn, int *width, int *height);

void SFX_SetUnitWidth(SfxHn *hn, int value);


// src: DW4 src/cri/sfx.c SFX_SetCnvTable
void SFX_SetCnvTable(SfxHn *hn, int index, int value) {
    SFXSET_SetTblPtn(hn, 100);
    hn->tbl[index] = value;
}

int SFX_GetCnvTable(SfxHn *hn, int index);

void SFXSET_SetTblPtn(SfxHn *hn, int value);

int SFXSET_GetTblPtn(SfxHn *hn);


extern char D_002230B8[];
extern char D_002230C0[];
// src: DW4 src/cri/sfx.c SFX_SetTagInf
/* SFX_SetTagInf: built from another file */


// src: DW4 src/cri/sfx.c SFX_GetTagInf
void SFX_GetTagInf(SfxHn *hn, char **data, int *size) {
    SfxChunk *zinf = &hn->zinf;
    char *value4;
    int value8;
    if (zinf->valid != 1) {
        *data = 0;
        *size = 0;
        return;
    }
    /* Both reads precede the stores: the outputs could alias the record. */
    value4 = zinf->data;
    value8 = zinf->size;
    *size = value8;
    *data = value4;
}

void SFX_SetOutZscale(SfxHn *hn, int value);

int SFX_GetOutZscale(SfxHn *hn);

void SFX_SetOutZoffset(SfxHn *hn, int value);

int SFX_GetOutZoffset(SfxHn *hn);

void SFX_SetZclip(SfxHn *hn, float zmin, float zmax);

void SFX_GetZclip(SfxHn *hn, float *zmin, float *zmax);

void SFX_GetZfrmRange(SfxHn *hn, SfxFrame *frm, int *first, int *second);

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

void SFX_SetPicUsrDat(SfxHn *hn, char *ud, int size);

int SFX_IsEnablePicUsr(SfxHn *hn);

int SFX_GetSudVersion(SfxHn *hn);

int SFX_GetTypeDivField(SfxHn *hn);

int SFX_GetTypeCcs(SfxHn *hn);

int SFX_GetTypeIntl(SfxHn *hn);

int SFX_GetExtScan(SfxHn *hn);


// src: DW4 src/cri/sfx.c SFX_GetExtFlag
int SFX_GetTypeDivField(SfxHn *hn) {
    /* matching construct: manual — the pair pointer is kept, so retail addresses both words from obj+96 */
    int *sud = hn->sud;
    return SUD_AnalyExtFlag((char *)sud[0], sud[1]);
}

int SFX_GetExtVal0(SfxHn *hn);

int SFX_GetExtVal1(SfxHn *hn);

int SFX_GetExtVal2(SfxHn *hn);

int SFX_GetExtVal3(SfxHn *hn);
