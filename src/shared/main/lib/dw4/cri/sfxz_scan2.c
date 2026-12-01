// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfxz.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#include "dw4/cri/sfx_ob.h" /* Outbreak's layout */
#include "dw4/cri/sfx.h"
#include "dw4/stdio.h"
#include "dw4/string.h"
#include "dw4/cri/sj.h"
#include "dw4/support/softfloat.h"

typedef struct SfxZLib {
    int nhn;
    int zbufType;   /* SFXZ_SetZbufType: 1 builds the tables straight from the 32-bit Z */
    int maxhn;
    SfxZHn hn[8];
} SfxZLib;

extern SfxZLib sfxz_work;

void sfxzmv_InitLibWork(void);
SfxZHn *sfxzmv_SearchFreeHn(void);
void sfxzmv_InitHn(SfxZHn *zhn);
void sfxzmv_SetTagGrp(SfxZHn *zhn);
void sfxzmv_GetZfrmInf(SfxZHn *zhn, char *tag, char *endtag, char **data, int *size);
void sfxzmv_MakeOrgZ32Tbl(SfxZHn *zhn, int lo, int hi, unsigned int *tbl);
void sfxzmv_MakeCnvZTbl(SfxZHn *zhn, int lo, int hi, unsigned int *buf);
void sfxzmv_MakeZ16TblFromOrgZ32(SfxZHn *zhn, unsigned int *src, short *dst);
void sfxzmv_MakeZ32TblFromOrgZ32(SfxZHn *zhn, unsigned int *src, unsigned int *dst);
int sfxzmv_IsOkZclip(float zmin, float zmax);
void SFXZ_SetZbufType(int value);
int SFXZ_GetZbufType(void);
void sfxcnv_CnvFrmZcmn(SfxHn *hn, SfxFrame *frm, int zbit, int arg);
void sfxcnv_CnvFrmYcc420plnToZ(SfxHn *hn, SfxFrame *frm, int zbit, int arg);
void sfxcnv_CnvFrmArgb8888mbToZ(SfxHn *hn, SfxFrame *frm, int zbit, int arg);
CftZFmt sfxcnv_CnvZbitToCft(int zbit);

void SFXZ_Init(void);

void sfxzmv_InitLibWork(void);

void SFXZ_Finish(void);

SfxZHn *SFXZ_Create(void);

SfxZHn *sfxzmv_SearchFreeHn(void);

void sfxzmv_InitHn(SfxZHn *zhn);

void SFXZ_Destroy(volatile SfxZHn *zhn);

void SFXZ_SetTagInf(SfxZHn *zhn, char *data, int size);

void sfxzmv_SetTagGrp(SfxZHn *zhn);

void SFXZ_GetTagInf(SfxZHn *zhn, char **data, int *size);



extern char D_002230D0[];
extern char D_002230E0[];
extern char D_002230E8[];
extern char D_002230F0[];
extern char D_002230F8[];
// src: DW4 src/cri/sfxz.c SFXZ_GetZfrmRange
void SFXZ_GetZfrmRange(SfxZHn *zhn, int frame, int *first, int *second) {
    char *p;
    int len;
    int n; /* 32-bit in Outbreak's */
    int x, y, z;
    char *str;
    sfxzmv_GetZfrmInf(zhn, D_002230E0 /* "ZMFSIZE" */, D_002230D0 /* "SFXINFE" */, &p, &len);
    if (p == 0) {
        *first = 0;
        *second = 0x7FFFFFFF;
        return;
    }
    sscanf(p, D_002230E8 /* "%lx" */, &n);
    sfxzmv_GetZfrmInf(zhn, D_002230F0 /* "ZMFDATA" */, D_002230D0 /* "SFXINFE" */, &p, &len);
    str = p;
    if (str == 0) {
        *first = 0x7FFFFFFF;
        return;
    }
    sscanf(str + n * frame, D_002230F8 /* "%lx %lx %lx" */, &x, &y, &z);
    *first = y;
    *second = z;
}

void sfxzmv_MakeOrgZTbl(SfxZHn *zhn, int lo, int hi, unsigned int *tbl);

void sfxzmv_MakeOrgZ32Tbl(SfxZHn *zhn, int lo, int hi, unsigned int *tbl);

void SFXZ_MakeCnvZTbl(SfxZHn *zhn, int frame, unsigned int *buf);

void sfxzmv_MakeCnvZTbl(SfxZHn *zhn, int lo, int hi, unsigned int *buf);

void sfxzmv_MakeZ16TblFromOrgZ32(SfxZHn *zhn, unsigned int *src, short *dst);

void sfxzmv_MakeZ32TblFromOrgZ32(SfxZHn *zhn, unsigned int *src, unsigned int *dst);

void SFXZ_SetZclip(SfxZHn *zhn, float zmin, float zmax);

int sfxzmv_IsOkZclip(float zmin, float zmax);

void SFXZ_GetZclip(SfxZHn *zhn, float *zmin, float *zmax);

int SFXZ_IsSetZclip(SfxZHn *zhn);

void SFXZ_SetZbufType(int value);

int SFXZ_GetZbufType(void);

void SFX_CnvFrmZ16(SfxHn *hn, SfxFrame *frm, int arg);

void SFX_CnvFrmZ24(SfxHn *hn, SfxFrame *frm, int arg);

void SFX_CnvFrmZ32(SfxHn *hn, SfxFrame *frm, int arg);

void sfxcnv_CnvFrmZcmn(SfxHn *hn, SfxFrame *frm, int zbit, int arg);

void sfxcnv_CnvFrmYcc420plnToZ(SfxHn *hn, SfxFrame *frm, int zbit, int arg);

void sfxcnv_CnvFrmArgb8888mbToZ(SfxHn *hn, SfxFrame *frm, int zbit, int arg);

CftZFmt sfxcnv_CnvZbitToCft(int zbit);

void *SFX_SetZbit(void *sfx, int zbit);

int SFX_GetZbit(SfxHn *hn);
