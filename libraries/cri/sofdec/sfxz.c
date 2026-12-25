// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfxz.c */
/* CRI SFX, depth part (SFXZ): its handles, the depth range and the tables from brightness to depth.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfxz.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfx_ob.h" /* Outbreak's layout */
#include "cri/sj.h"

typedef struct SfxZLib {
    int nhn;
    int zbufType;   /* SFXZ_SetZbufType: 1 builds the tables straight from the 32-bit Z */
    int maxhn;
    SfxZHn hn[8];
} SfxZLib;

extern SfxZLib sfxz_work;
void sfxzmv_MakeZ16TblFromOrgZ32(SfxZHn *zhn, unsigned int *src, unsigned short *dst);
SfxZHn *sfxzmv_SearchFreeHn(void);
void sfxzmv_InitHn(SfxZHn *zhn);
void sfxzmv_SetTagGrp(SfxZHn *zhn);
void sfxzmv_MakeOrgZ32TblByDirect(SfxZHn *zhn, int lo, int hi, unsigned int *tbl);
int sfxzmv_IsOkZclip(float zmin, float zmax);
int SFXZ_GetZbufType(void);

extern char D_002230C8[];
extern char D_002230D0[];
extern char D_002230D8[];
extern char D_00223118[];
extern char D_00222D40[];

/* Takes a free depth record with its starting settings. Out: the record, or 0 when none is free.
   Name: CRI's, from Monster Hunter's symbol list. Runs when a movie opens and the movie player makes its picture
   converter (SFX_Create).
   Games: Both games.
   Versions: Japanese. */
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

/* Frees a depth record.
   Code note: the record's in-use word is `volatile` (written to memory every time), which leaves the same order of
   machine steps after the test as the original program (see sfx.c, sfx_SearchFreeHn).
   Name: CRI's, from Monster Hunter's symbol list. Runs when a movie closes; only machine code not yet turned into C
   calls it.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfxz.c SFXZ_Destroy
void SFXZ_Destroy(SfxZHn *zhn) {
    if (zhn != 0) {
        zhn->used = 0;
        sfxz_work.nhn--;
    }
}

/* Gives a depth record the movie's tagged information, which holds the depth ranges, and finds the two groups in it.
   Name: CRI's, from Monster Hunter's symbol list. Runs when the movie's tagged information is set (SFX_SetTagInf), as a
   depth movie opens.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfxz.c SFXZ_SetTagInf
void SFXZ_SetTagInf(SfxZHn *zhn, char *data, int size) {
    SfxChunk *info = &zhn->info;
    info->valid = 1;
    info->data = data;
    info->size = size;
    sfxzmv_SetTagGrp(zhn);
}

/* Finds the two groups of depth information in a movie's tagged information: the header group ("ZMHDR") and the
   group with each picture's range ("ZMVFRM"). With no information, both are noted as empty.
   Name: CRI's, from Monster Hunter's symbol list. SFXZ_SetTagInf calls it as a depth movie opens.
   Games: Both games.
   Versions: Japanese. */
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

/* Gives where a depth movie's tag information is and how long; nothing and 0 unless it has been set.
   Name: CRI's, from Capcom Fighting Evolution's symbol list. Nothing in the game calls it.
   Games: Both games; File 2 also has a second copy of it at another place in its program.
   Versions: Japanese. */
// src: DW4 src/cri/sfxz.c SFXZ_GetTagInf
void SFXZ_GetTagInf(SfxZHn *zhn, char **data, int *size) {
    SfxChunk *info = &zhn->info;

    if (info->valid != 1) {
        *data = 0;
        *size = 0;
        return;
    }
    *data = info->data;
    *size = info->size;
}

/* Builds the table from a depth movie's brightness values to the movie's own 32-bit depth, for one picture's range.
   Name: from Digimon World 4's decomp. The depth table builders call it for each picture of a depth movie.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfxz.c sfxzmv_MakeOrgZTbl
void sfxzmv_MakeOrgZTbl(SfxZHn *zhn, int lo, int hi, unsigned int *tbl) {
    sfxzmv_MakeOrgZ32TblByDirect(zhn, lo, hi, tbl);
}

/* Builds the table from brightness to the movie's own 32-bit depth, for one picture's nearest (`lo`) and farthest
   (`hi`) depth: brightness up to 8 is 0, up to 16 is the nearest, 17 to 223 runs evenly from nearest to farthest,
   224 to 239 is the farthest, and above that is "infinitely far".
   Name: CRI's, from Monster Hunter's symbol list. sfxzmv_MakeOrgZTbl calls it for each picture of a depth movie.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfxz.c sfxzmv_MakeOrgZ32Tbl (the same bytes as this function, under the donor's name)
void sfxzmv_MakeOrgZ32TblByDirect(SfxZHn *zhn, int lo, int hi, unsigned int *tbl) {
    int i;
    if (hi == (int)0x80000000) {
        hi = 0x7FFFFFFF;
    }
    if (lo == (int)0x80000000) {
        lo = 0x7FFFFFFF;
    }
    for (i = 8; i >= 0; i--) {
        tbl[i] = 0;
    }
    for (i = 9; i < 17; i++) {
        tbl[i] = lo;
    }
    if (lo == hi) {
        for (i = 17; i < 224; i++) {
            tbl[i] = lo;
        }
    } else {
        for (i = 17; i < 224; i++) {
            tbl[i] = (unsigned int)(hi - lo) / 207 * (i - 17) + lo;
        }
    }
    for (i = 224; i < 240; i++) {
        tbl[i] = hi;
    }
    for (i = 240; i < 256; i++) {
        tbl[i] = 0x7FFFFFFF;
    }
}
/* Builds the table from brightness to the movie's own 32-bit depth for movies in the television brightness range:
   brightness 16 to 235 is first stretched to 0 to 255, then looked up as in the direct table.
   Name: worked out from what it does: it is the television-range twin of sfxzmv_MakeOrgZ32TblByDirect (CRI's name, from
   Monster Hunter's symbol list). Nothing in the game calls it.
   Games: Both games.
   Versions: Japanese. */
void sfxzmv_MakeOrgZ32TblByCcir(SfxZHn *zhn, int lo, int hi, unsigned int *buf) {
    unsigned char *lvl;
    unsigned int *tbl;
    int i;
    unsigned char *p;

    tbl = buf + 0x100;
    lvl = (unsigned char *)(buf + 0x200);

    for (i = 15, p = lvl + 15; i >= 0; i--) {
        *p-- = 0;
    }
    for (i = 16; i < 236; i++) {
        lvl[i] = (unsigned int)((i - 16) * 1.164f);
    }
    for (i = 236; i < 256; i++) {
        lvl[i] = 0xFF;
    }
    if (hi == (int)0x80000000) {
        hi = 0x7FFFFFFF;
    }
    if (lo == (int)0x80000000) {
        lo = 0x7FFFFFFF;
    }
    for (i = 8; i >= 0; i--) {
        tbl[i] = 0;
    }
    for (i = 9; i < 17; i++) {
        tbl[i] = lo;
    }
    if (lo == hi) {
        for (i = 17; i < 224; i++) {
            tbl[i] = lo;
        }
    } else {
        for (i = 17; i < 224; i++) {
            tbl[i] = (unsigned int)(hi - lo) / 207 * (i - 17) + lo;
        }
    }
    for (i = 224; i < 240; i++) {
        tbl[i] = hi;
    }
    for (i = 240; i < 256; i++) {
        tbl[i] = 0x7FFFFFFF;
    }
    for (i = 0; i < 256; i++) {
        buf[i] = tbl[lvl[i]];
    }
}


/* Turns the movie's own depth values into the 32-bit values the screen's depth memory uses. One kind of depth memory
   takes them scaled directly; the other takes the reciprocal, scaled by the farthest depth (a depth of 0 is treated
   as 1 to avoid dividing by zero).
   Name: CRI's, from Monster Hunter's symbol list. sfxzmv_MakeCnvZ32Tbl calls it for each picture of a depth movie.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfxz.c sfxzmv_MakeZ32TblFromOrgZ32
void sfxzmv_MakeZ32TblFromOrgZ32(SfxZHn *zhn, unsigned int *src, unsigned int *dst) {
    float scale = zhn->zmax;
    int i;
    unsigned int v;
    if (SFXZ_GetZbufType() == 1) {
        for (i = 0; i < 256; i++) {
            dst[i] = (src[i] & 0x7FFFFF80) * 2;
        }
        return;
    }
    for (i = 0; i < 256; i++) {
        if (src[i] == 0) {
            src[i] = 1;
        }
        v = src[i];
        dst[i] = 16777215.0f / (scale * v / 2147483520.0f);
    }
}

/* Sets the nearest and farthest depth for a depth record.
   Name: CRI's, from Monster Hunter's symbol list. The movie player sets it through SFX_SetZclip.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfxz.c SFXZ_SetZclip
void SFXZ_SetZclip(SfxZHn *zhn, float zmin, float zmax) {
    /* @bug: an invalid range is reported and then set all the same. */
    if (sfxzmv_IsOkZclip(zmin, zmax) != 1) {
        SFXLIB_Error(0, 0, D_00223118 /* "E201314: SFXZ_SetZclip : zclip is invalid." */);
    }
    zhn->zmin = zmin;
    zhn->zmax = zmax;
}

/* Checks a depth range: the farthest must lie beyond the nearest. Out: 1 when fine.
   Name: CRI's, from Monster Hunter's symbol list. SFXZ_SetZclip checks each range with it.
   Games: Both games.
   Versions: Japanese. */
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

/* Gives a depth record's nearest and farthest depth.
   Name: CRI's, from Monster Hunter's symbol list. The movie player asks it through SFX_GetZclip.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfxz.c SFXZ_GetZclip
void SFXZ_GetZclip(SfxZHn *zhn, float *zmin, float *zmax) {
    *zmin = zhn->zmin;
    *zmax = zhn->zmax;
}

/* Says whether a depth record's range has been set (not both values 0).
   Name: CRI's, from Monster Hunter's symbol list. The depth copy steps ask it for each picture of a depth movie.
   Games: Both games.
   Versions: Japanese. */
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

/* Sets, for all depth records, which kind of depth memory the screen uses.
   Name: CRI's, from Monster Hunter's symbol list. Runs once, when the depth part starts (sfxzmv_InitLibWork).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfxz.c SFXZ_SetZbufType
void SFXZ_SetZbufType(int value) {
    sfxz_work.zbufType = value;
}

/* Gives which kind of depth memory the screen uses.
   Name: CRI's, from Monster Hunter's symbol list. The depth table builders ask it for each picture of a depth movie.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfxz.c SFXZ_GetZbufType
int SFXZ_GetZbufType(void) {
    return sfxz_work.zbufType;
}

/* Turns a depth size in bits (16, 24 or 32) into the colour converter's code for it. Another size is reported as an
   error.
   Name: CRI's, from Monster Hunter's symbol list. The depth copy steps call it for each picture of a depth movie.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfxz.c sfxcnv_CnvZbitToCft
CftZFmt sfxcnv_CnvZbitToCft(int zbit) {
    CftZFmt r;
    switch ((unsigned int)zbit) {
    case 16:
        r = CFT_ZFMT_Z16;
        break;
    case 24:
        r = CFT_ZFMT_Z24;
        break;
    case 32:
        r = CFT_ZFMT_Z32;
        break;
    case 8:
    default:
        SFXLIB_Error(0, 0, D_00222D40 /* "E201313: sfxcnv_CnvZbitToCft : zbit is invalid." */);
        r = CFT_ZFMT_NONE;
        break;
    }
    return r;
}

/* Builds the table from brightness to 16-bit screen depth. The movie's own depths are worked out first, in the
   memory just behind the table.
   Name: CRI's, from Monster Hunter's symbol list. SFXZ_MakeCnvZ16Tbl calls it for each picture of a depth movie.
   Games: Both games.
   Versions: Japanese. */
void sfxzmv_MakeCnvZ16Tbl(SfxZHn *zhn, int lo, int hi, unsigned int *tbl) {
    sfxzmv_MakeOrgZTbl(zhn, lo, hi, tbl + 0x80);
    sfxzmv_MakeZ16TblFromOrgZ32(zhn, tbl + 0x80, (void *)tbl);
}

/* Builds the table from brightness to 32-bit screen depth. The movie's own depths are worked out first, in the
   memory just behind the table.
   Name: CRI's, from Monster Hunter's symbol list. SFXZ_MakeCnvZ32Tbl calls it for each picture of a depth movie.
   Games: Both games.
   Versions: Japanese. */
void sfxzmv_MakeCnvZ32Tbl(SfxZHn *zhn, int lo, int hi, unsigned int *tbl) {
    sfxzmv_MakeOrgZTbl(zhn, lo, hi, tbl + 0x100);
    sfxzmv_MakeZ32TblFromOrgZ32(zhn, tbl + 0x100, tbl);
}

/* Builds the 16-bit depth table for one picture of a depth movie, from that picture's range in the tagged
   information.
   Name: CRI's, from Monster Hunter's symbol list. The converter's table step (sfxcnv_MakeZ16Tbl) calls it for each
   picture of a depth movie.
   Games: Both games.
   Versions: Japanese. */
void SFXZ_MakeCnvZ16Tbl(SfxZHn *zhn, int frame, short *out) {
    int lo;
    int hi;

    *out = 0;
    SFXZ_GetZfrmRange(zhn, frame, &lo, &hi);
    sfxzmv_MakeCnvZ16Tbl(zhn, lo, hi, (unsigned int *)out);
}

/* Builds the 32-bit depth table for one picture of a depth movie, from that picture's range in the tagged
   information.
   Name: CRI's, from Monster Hunter's symbol list. The converter's table step (sfxcnv_MakeZ32Tbl) calls it for each
   picture of a depth movie.
   Games: Both games.
   Versions: Japanese. */
void SFXZ_MakeCnvZ32Tbl(SfxZHn *zhn, int frame, int *out) {
    int lo;
    int hi;

    *out = 0;
    SFXZ_GetZfrmRange(zhn, frame, &lo, &hi);
    sfxzmv_MakeCnvZ32Tbl(zhn, lo, hi, (unsigned int *)out);
}

/* Turns the movie's own 32-bit depth values into the 16-bit values the screen's depth memory uses. One kind of depth
   memory takes the top bits directly; the other takes a value worked out from the reciprocal of the depth and the
   nearest and farthest depths set (a depth of 0 is treated as 1 to avoid dividing by zero).
   Name: CRI's, from Monster Hunter's symbol list. sfxzmv_MakeCnvZ16Tbl calls it for each picture of a depth movie.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfxz.c sfxzmv_MakeZ16TblFromOrgZ32
void sfxzmv_MakeZ16TblFromOrgZ32(SfxZHn *zhn, unsigned int *src, unsigned short *dst) {
    float zmin = zhn->zmin;
    float zmax = zhn->zmax;
    int i;
    double dmin;
    double dmax;
    double inv;
    double a;
    double b;
    unsigned short *p;

    if (SFXZ_GetZbufType() == 1) {
        for (i = 0; i < 256; i++) {
            dst[i] = src[i] >> 15;
        }
    } else {
        p = dst;
        dmin = zmin;
        dmax = zmax;
        inv = 1.0 / (dmax - dmin);
        a = dmax * 65535.0 * inv;
        b = inv * 65535.0 * dmin * dmax;
        for (i = 0; i < 256; i++, src++, p++) {
            if (*src == 0) {
                *src = 1;
            }
            *p = a - b / (dmax * *src / 2147483647.0);
        }
    }
}
