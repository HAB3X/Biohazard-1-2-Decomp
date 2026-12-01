// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfxz.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define SFX_MakeTable sfxcnv_MakeTable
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


// src: DW4 src/cri/sfxz.c sfxzmv_InitLibWork
void sfxzmv_InitLibWork(void) {
    memset(&sfxz_work, 0, sizeof(SfxZLib));
    sfxz_work.maxhn = 8;
    SFXZ_SetZbufType(0);
}

void SFXZ_Finish(void);

SfxZHn *SFXZ_Create(void);


/* matching construct: manual — the in-use word is read through a volatile pointer; retail leaves the loop branch's delay slot empty */
// src: DW4 src/cri/sfxz.c sfxzmv_SearchFreeHn
SfxZHn *sfxzmv_SearchFreeHn(void) {
    int maxhn = sfxz_work.maxhn;
    SfxZHn *tbl = sfxz_work.hn;
    volatile SfxZHn *zhn;
    int i;

    for (i = 0; i < maxhn; i++) {
        zhn = &tbl[i];
        if (zhn->used == 0) {
            return (SfxZHn *)zhn;
        }
    }
    return 0;
}

void sfxzmv_InitHn(SfxZHn *zhn);

void SFXZ_Destroy(volatile SfxZHn *zhn);

void SFXZ_SetTagInf(SfxZHn *zhn, char *data, int size);

void sfxzmv_SetTagGrp(SfxZHn *zhn);

void SFXZ_GetTagInf(SfxZHn *zhn, char **data, int *size);


void SFXZ_GetZfrmRange(SfxZHn *zhn, int frame, int *first, int *second);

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


extern char D_00222AB0[];
extern char D_00222CD8[];
extern char D_00222D08[];
// src: DW4 src/cri/sfxz.c sfxcnv_CnvFrmZcmn
void sfxcnv_CnvFrmZcmn(SfxHn *hn, SfxFrame *frm, int zbit, int arg) {
    if (hn->compo == 0) {
        hn->compo = SFXINF_GetStmInf(frm, D_00222AB0 /* "COMPO" */);
    }
    if (SFXZ_IsSetZclip(hn->zhn) != 1) {
        SFXLIB_Error(hn, frm, D_00222CD8 /* "E201315: sfxcnv_CnvFrmZcmn : zclip is not set." */);
        return;
    }
    switch (frm->frmfmt) {
    case 3:
        sfxcnv_CnvFrmYcc420plnToZ(hn, frm, zbit, arg);
        return;
    case 2:
        sfxcnv_CnvFrmArgb8888mbToZ(hn, frm, zbit, arg);
        return;
    case 1:
    default:
        SFXLIB_Error(hn, frm, D_00222D08 /* "E201191: SFX_CnvFrmZcmn : frmfmt is not support." */);
        return;
    }
}


// src: DW4 src/cri/sfxz.c sfxcnv_CnvFrmYcc420plnToZ
void sfxcnv_CnvFrmYcc420plnToZ(SfxHn *hn, SfxFrame *frm, int zbit, int arg) {
    SfxPlane *py = &frm->plane[0];
    SfxPlane *pu = &frm->plane[1];
    SfxPlane *pv = &frm->plane[2];
    CftYccPln src;
    CftImage dst;
    int pitch;
    int height;
    int ofs;

    src.rsv = 0;
    ofs = py->pitch * py->height / 2;
    src.y = (char *)py->addr + ofs;
    src.u = (char *)pu->addr + ofs / 2;
    src.v = (char *)pv->addr + ofs / 2;
    src.ypitch = py->pitch;
    src.upitch = pu->pitch;
    src.vpitch = pv->pitch;
    if (hn->width == 0)
        pitch = py->pitch;
    else
        pitch = hn->width;
    if (hn->height == 0)
        height = py->height / 2;
    else
        height = hn->height;
    dst.zfmt = sfxcnv_CnvZbitToCft(zbit);
    dst.base = (int *)arg;
    dst.stride = pitch;
    dst.lines = height;
    dst.height = py->pitch;
    dst.width = py->height / 2;
    switch (zbit) {
    case 16:
        SFX_MakeTable(hn, frm, 11);
        CFT_Ycc420plnToZ16(&src, &dst, (int *)hn->tbl[0]);
        break;
    case 32:
        SFX_MakeTable(hn, frm, 13);
        CFT_Ycc420plnToZ32(&src, &dst, (int *)hn->tbl[0]);
        break;
    }
}


// src: DW4 src/cri/sfxz.c sfxcnv_CnvFrmArgb8888mbToZ
void sfxcnv_CnvFrmArgb8888mbToZ(SfxHn *hn, SfxFrame *frm, int zbit, int arg) {
    SfxPlane *pln = &frm->plane[0];
    int width = hn->width;
    int height = hn->height;
    CftArgb8888mb src;
    CftImage dst;
    int pitch;
    int lines;

    src.addr = pln->addr;
    src.pitch = pln->pitch;
    src.height = pln->height;
    src.mbPitch = 64;
    if (width == 0)
        pitch = pln->pitch;
    else
        pitch = width;
    if (height == 0)
        lines = pln->height / 2;
    else
        lines = height;
    dst.zfmt = sfxcnv_CnvZbitToCft(zbit);
    dst.base = (int *)arg;
    dst.stride = pitch;
    dst.lines = lines;
    dst.height = pln->pitch;
    dst.width = pln->height / 2;
    switch (zbit) {
    case 16:
        break;
    case 32:
        SFX_MakeTable(hn, frm, 13);
        CFT_Argb8888mbToZ32((unsigned char **)&src, &dst, (int *)hn->tbl[0]);
        break;
    }
}

CftZFmt sfxcnv_CnvZbitToCft(int zbit);

void *SFX_SetZbit(void *sfx, int zbit);

int SFX_GetZbit(SfxHn *hn);
