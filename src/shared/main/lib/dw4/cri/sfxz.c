// cc: ee-gcc2.96 -O2 -G0
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfxz.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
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
void sfxzmv_MakeOrgZ32Tbl(SfxZHn *zhn, int lo, int hi, unsigned int *tbl) __asm__("sfxzmv_MakeOrgZ32TblByDirect");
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


// src: DW4 src/cri/sfxz.c SFXZ_Create
SfxZHn *SFXZ_Create(void) {
    SfxZHn *zhn = sfxzmv_SearchFreeHn();
    if (zhn == 0) {
        return 0;
    }
    sfxzmv_InitHn(zhn);
    sfxz_work.nhn++;
    zhn->used = 1;
    return zhn;
}

SfxZHn *sfxzmv_SearchFreeHn(void);

void sfxzmv_InitHn(SfxZHn *zhn);


/* matching construct: manual — the in-use word is written through a volatile pointer; retail leaves the branch delay slot empty */
// src: DW4 src/cri/sfxz.c SFXZ_Destroy
void SFXZ_Destroy(volatile SfxZHn *zhn) {
    if (zhn != 0) {
        zhn->used = 0;
        sfxz_work.nhn--;
    }
}


// src: DW4 src/cri/sfxz.c SFXZ_SetTagInf
void SFXZ_SetTagInf(SfxZHn *zhn, char *data, int size) {
    SfxChunk *info = &zhn->info;
    info->valid = 1;
    info->data = data;
    info->size = size;
    sfxzmv_SetTagGrp(zhn);
}


extern char D_002230C8[];
extern char D_002230D0[];
extern char D_002230D8[];
// src: DW4 src/cri/sfxz.c sfxzmv_SetTagGrp
void sfxzmv_SetTagGrp(SfxZHn *zhn) {
    SfxChunk *hdr = &zhn->hdr;
    SfxChunk *vfrm = &zhn->vfrm;
    SfxChunk *info = &zhn->info;
    SfdSjChunk in;
    SfdSjChunk out;
    if (info->data == 0) {
        hdr->size = 0;
        hdr->valid = 1;
        hdr->data = 0;
        vfrm->valid = 1;
        vfrm->data = 0;
        vfrm->size = 0;
        return;
    }
    in.data = info->data;
    in.len = info->size;
    SJ_SearchTag(&in, D_002230C8 /* "ZMHDR" */, D_002230D0 /* "SFXINFE" */, &out);
    hdr->data = out.data;
    hdr->size = out.len;
    hdr->valid = 1;
    SJ_SearchTag(&in, D_002230D8 /* "ZMVFRM" */, D_002230D0 /* "SFXINFE" */, &out);
    vfrm->valid = 1;
    vfrm->data = out.data;
    vfrm->size = out.len;
}


// src: DW4 src/cri/sfxz.c SFXZ_GetTagInf
void SFXZ_GetTagInf(SfxZHn *zhn, char **data, int *size) {
    SfxChunk *info = &zhn->info;
    char *value4;
    int value8;
    if (info->valid != 1) {
        *data = 0;
        *size = 0;
        return;
    }
    value4 = info->data;
    value8 = info->size;
    *size = value8;
    *data = value4;
}


void SFXZ_GetZfrmRange(SfxZHn *zhn, int frame, int *first, int *second);


// src: DW4 src/cri/sfxz.c sfxzmv_MakeOrgZTbl
void sfxzmv_MakeOrgZTbl(SfxZHn *zhn, int lo, int hi, unsigned int *tbl) {
    sfxzmv_MakeOrgZ32Tbl(zhn, lo, hi, tbl);
}


// src: DW4 src/cri/sfxz.c sfxzmv_MakeOrgZ32Tbl
void sfxzmv_MakeOrgZ32Tbl(SfxZHn *zhn, int lo, int hi, unsigned int *tbl) {
    int i;
    if (hi == (int)0x80000000)
        hi = 0x7FFFFFFF;
    if (lo == (int)0x80000000)
        lo = 0x7FFFFFFF;
    for (i = 8; i >= 0; i--)
        tbl[i] = 0;
    for (i = 9; i < 17; i++)
        tbl[i] = lo;
    if (lo == hi) {
        for (i = 17; i < 224; i++)
            tbl[i] = lo;
    } else {
        for (i = 17; i < 224; i++)
            tbl[i] = (unsigned int)(hi - lo) / 207 * (i - 17) + lo;
    }
    for (i = 224; i < 240; i++)
        tbl[i] = hi;
    for (i = 240; i < 256; i++)
        tbl[i] = 0x7FFFFFFF;
}

void SFXZ_MakeCnvZTbl(SfxZHn *zhn, int frame, unsigned int *buf);

void sfxzmv_MakeCnvZTbl(SfxZHn *zhn, int lo, int hi, unsigned int *buf);

void sfxzmv_MakeZ16TblFromOrgZ32(SfxZHn *zhn, unsigned int *src, short *dst);


// src: DW4 src/cri/sfxz.c sfxzmv_MakeZ32TblFromOrgZ32
void sfxzmv_MakeZ32TblFromOrgZ32(SfxZHn *zhn, unsigned int *src, unsigned int *dst) {
    float scale = zhn->zmax;
    int i;
    unsigned int v;
    if (SFXZ_GetZbufType() == 1) {
        for (i = 0; i < 256; i++)
            dst[i] = (src[i] & 0x7FFFFF80) * 2;
        return;
    }
    for (i = 0; i < 256; i++) {
        if (src[i] == 0)
            src[i] = 1;
        v = src[i];
        dst[i] = 16777215.0f / (scale * v / 2147483520.0f);
    }
}


extern char D_00223118[];
// src: DW4 src/cri/sfxz.c SFXZ_SetZclip
void SFXZ_SetZclip(SfxZHn *zhn, float zmin, float zmax) {
    if (sfxzmv_IsOkZclip(zmin, zmax) != 1) {
        SFXLIB_Error(0, 0, D_00223118 /* "E201314: SFXZ_SetZclip : zclip is invalid." */);
    }
    zhn->zmin = zmin;
    zhn->zmax = zmax;
}


// src: DW4 src/cri/sfxz.c sfxzmv_IsOkZclip
int sfxzmv_IsOkZclip(float zmin, float zmax) {
    int ok;
    ok = 1;
    if (zmax <= zmin) {
        ok = 0;
    }
    if ((zmax - zmin) < -14.0f) {
        ok = 0;
    }
    return ok;
}


// src: DW4 src/cri/sfxz.c SFXZ_GetZclip
void SFXZ_GetZclip(SfxZHn *zhn, float *zmin, float *zmax) {
    *zmin = zhn->zmin;
    *zmax = zhn->zmax;
}


// src: DW4 src/cri/sfxz.c SFXZ_IsSetZclip
int SFXZ_IsSetZclip(SfxZHn *zhn) {
    float a = zhn->zmin;
    float b = zhn->zmax;
    int nonzero = 1;
    if (a == 0.0f && b == 0.0f) {
        nonzero = 0;
    }
    return nonzero;
}


// src: DW4 src/cri/sfxz.c SFXZ_SetZbufType
void SFXZ_SetZbufType(int value) {
    sfxz_work.zbufType = value;
}


// src: DW4 src/cri/sfxz.c SFXZ_GetZbufType
int SFXZ_GetZbufType(void) {
    return sfxz_work.zbufType;
}

void SFX_CnvFrmZ16(SfxHn *hn, SfxFrame *frm, int arg);

void SFX_CnvFrmZ24(SfxHn *hn, SfxFrame *frm, int arg);

void SFX_CnvFrmZ32(SfxHn *hn, SfxFrame *frm, int arg);

void sfxcnv_CnvFrmZcmn(SfxHn *hn, SfxFrame *frm, int zbit, int arg);

void sfxcnv_CnvFrmYcc420plnToZ(SfxHn *hn, SfxFrame *frm, int zbit, int arg);

void sfxcnv_CnvFrmArgb8888mbToZ(SfxHn *hn, SfxFrame *frm, int zbit, int arg);


extern char D_00222D40[];
// src: DW4 src/cri/sfxz.c sfxcnv_CnvZbitToCft
CftZFmt sfxcnv_CnvZbitToCft(int zbit) {
    CftZFmt r;
    switch ((unsigned int)zbit) {
    case 16: r = CFT_ZFMT_Z16; break;
    case 24: r = CFT_ZFMT_Z24; break;
    case 32: r = CFT_ZFMT_Z32; break;
    case 8:
    default:
        SFXLIB_Error(0, 0, D_00222D40 /* "E201313: sfxcnv_CnvZbitToCft : zbit is invalid." */);
        r = CFT_ZFMT_NONE;
        break;
    }
    return r;
}

void *SFX_SetZbit(void *sfx, int zbit);

int SFX_GetZbit(SfxHn *hn);
