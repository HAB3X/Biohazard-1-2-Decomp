// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsffrm.c */
/* CRI Sofdec player: frame information between the Sofdec library's form and the player's, and whether a frame is
   ready.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsffrm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/mwply.h"
#include "cri/sfh.h"
#include "cri/sfmpv.h"
#include "cri/cri_mwsfd.h"

extern char mwl_convPtypeFromSFD_Invalid_Ptype[];
extern char mwl_convPtypeToSFD_Invalid_Ptype[];
extern char E1122618_mwPlyIsNextFrmReady_inv_hn[];
void mwl_convYccPlaneFromSFD(SfdPlanes *src, MwsfdPlanes *dst);
int mwl_convBufFmtToSFD(unsigned int ptype);
int mwl_convPtypeToSFD(unsigned int ptype);

/* Turns the decoder's number for a picture memory layout into the player's: 1, blocks of brightness and colour; 2,
   blocks of 4-byte colour points; 3, layers (all the brightness, then the colour parts). The numbers are the same;
   an unknown one becomes 3. mwl_convFrmInfFromSFD uses it each time mwPlyGetCurFrm hands a picture to the game.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsffrm.c mwl_convBufFmtFromSFD
int mwl_convBufFmtFromSFD(unsigned int ptype) {
    int result;

    switch (ptype) {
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
        result = 3;
        break;
    }
    return result;
}

/* Turns the decoder's number for a picture's type (1 stand-alone, 2 forward-guessed, 3 in-between, 4 another kind)
   into the player's. The numbers are the same; an unknown one is reported and becomes 1. mwl_convFrmInfFromSFD uses
   it each time mwPlyGetCurFrm hands a picture to the game.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsffrm.c mwl_convPtypeFromSFD
int mwl_convPtypeFromSFD(unsigned int ptype) {
    int result;

    switch (ptype) {
    case 1:
        result = 1;
        break;
    case 2:
        result = 2;
        break;
    case 3:
        result = 3;
        break;
    case 4:
        result = 4;
        break;
    default:
        MWSFSVM_Error(mwl_convPtypeFromSFD_Invalid_Ptype);
        result = 1;
        break;
    }
    return result;
}

/* Works out where the brightness part and the two colour parts of a decoded picture lie in memory, in the form the
   player hands to the game. In: `a`, where the picture starts in memory; `b`, `c`, its width and height in points.
   mwsfsfx_SetYcc420plnInfToSfx calls it before it converts a picture stored as layers.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsffrm.c mwPlyCalcYccPlane
void mwPlyCalcYccPlane(int a, int b, int c, MwsfdPlanes *out) {
    SfdPlanes planes;

    SFD_CalcYccPlane(a, b, c, &planes);
    mwl_convYccPlaneFromSFD(&planes, out);
}

/* match: SfdFrameInfo's first twelve members as pointers; as int members the loads and stores are in another order. */
typedef struct SfdFrmInfWords {
    void *width, *height, *x_mb, *y_mb, *picType, *time, *unit, *bufFmt, *buf, *errcnt, *rcvcnt, *concat_cnt;
} SfdFrmInfWords;

/* Turns the player's record of a picture back into the decoder's form: memory, layout, size, position in blocks,
   type, time and counts. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   How the games differ: File 2 also has its own copy in mwsffrm_2_f2.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsffrm.c mwl_convFrmInfToSFD
void mwl_convFrmInfToSFD(MwsfdFrm *src, SfdFrmInfWords *dst) {
    int bufadr, buffmt, width, height, x_mb, y_mb, ptype;

    bufadr = (int)src->bufadr;
    buffmt = mwl_convBufFmtToSFD(src->buffmt);
    width = src->width;
    height = src->height;
    x_mb = src->x_mb;
    y_mb = src->y_mb;
    ptype = mwl_convPtypeToSFD(src->ptype);
    dst->buf = (void *)bufadr;
    dst->bufFmt = (void *)buffmt;
    dst->width = (void *)width;
    dst->height = (void *)height;
    dst->x_mb = (void *)x_mb;
    dst->y_mb = (void *)y_mb;
    dst->picType = (void *)ptype;
    dst->time = (void *)src->time;
    dst->unit = (void *)src->tunit;
    dst->errcnt = (void *)src->errcnt;
    dst->rcvcnt = (void *)src->rcvcnt;
    dst->concat_cnt = (void *)src->concat_cnt;
}

/* Turns the player's number for a picture memory layout into the decoder's (1 blocks of brightness and colour, 2
   blocks of 4-byte colour, 3 layers). The numbers are the same; an unknown one becomes 3. mwl_convFrmInfToSFD calls
   it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsffrm.c mwl_convBufFmtToSFD
int mwl_convBufFmtToSFD(unsigned int ptype) {
    int result;

    switch (ptype) {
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
        result = 3;
        break;
    }
    return result;
}

/* Turns the player's number for a picture's type into the decoder's (1 stand-alone, 2 forward-guessed, 3 in-between,
   4 another kind). The numbers are the same; an unknown one is reported and becomes 1. mwl_convFrmInfToSFD calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsffrm.c mwl_convPtypeToSFD
int mwl_convPtypeToSFD(unsigned int ptype) {
    int result;

    switch (ptype) {
    case 1:
        result = 1;
        break;
    case 2:
        result = 2;
        break;
    case 3:
        result = 3;
        break;
    case 4:
        result = 4;
        break;
    default:
        MWSFSVM_Error(mwl_convPtypeToSFD_Invalid_Ptype);
        result = 1;
        break;
    }
    return result;
}

/* Puts the decoder's description of a picture's parts into the player's form: three addresses and three line
   lengths (in bytes). The decoder's names are off by one: its `base` is where the brightness starts, its `luma` where
   the first colour part starts, and its `chroma` the second (SFD_CalcYccPlane lays them out so). So the first colour
   part takes the colour line length, as the second does. mwPlyCalcYccPlane calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsffrm.c mwl_convYccPlaneFromSFD
void mwl_convYccPlaneFromSFD(SfdPlanes *src, MwsfdPlanes *dst) {
    dst->addr0 = src->base;
    dst->addr1 = src->luma;
    dst->stride1 = src->chromaStride;
    dst->stride0 = src->lumaStride;
    dst->addr2 = src->chroma;
    dst->stride2 = src->chromaStride;
}

/* Says whether the picture after the present one is already decoded (1 yes, 0 no). 0 with an error report for an
   invalid player. mwPlyGetCurFrm asks it each time the game asks for a picture, every frame while a movie plays.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsffrm.c mwPlyIsNextFrmReady
int mwPlyIsNextFrmReady(MwsfdPly *ply) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(E1122618_mwPlyIsNextFrmReady_inv_hn);
        return 0;
    }
    return SFD_IsNextFrmReady(mwPlyGetSfdHn(ply));
}

/* Reads the number of pictures from a movie's header; -1 when it is not there. MWSFFRM_AnalyTotalFrmNum and
   mwPlyGetTotalFrmNum call it.
   Name: from Monster Hunter's symbol table (CRI's own name); Digimon World 4's decomp has the same bytes under
   another name.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsffrm.c mwply_GetMuxKind1 (the same bytes as this function, under the donor's name)
int mwsffrm_AnalyTotalFrm(SfhHn *hdr) {
    int value;

    if (SFH_AnlyMaxFrmNum(hdr, &value) != 0) {
        return value;
    }
    return -1;
}
