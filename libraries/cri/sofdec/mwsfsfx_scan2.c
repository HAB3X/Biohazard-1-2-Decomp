// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsfx_scan2.c */
/* CRI Sofdec effects: converting decoded frames to the output formats, and the effects handle's settings.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsfx.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#ifdef VERSION_F2   /* File 2's names for these */
#define D_002215C0 f2_D_002281C0
#define D_002215F8 D_002281F8
#define D_00221630 D_00228230
#define D_00221668 D_00228268
#define D_00221708 D_00228308
#define D_00221740 f2_D_00228340
#define D_00221778 D_00228378
#define D_002217B0 D_002283B0
#define D_00221C48 D_00228848
#define D_00221C80 f2_D_00228880
#define D_00221CB8 D_002288B8
#define D_00221CF0 D_002288F0
#endif
#include "cri/sfx_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

extern char E2011911_mwPlyFxCnvFrmZ16_inv_hn[];
extern char E2011912_mwPlyFxCnvFrmZ16_no_frm[];
extern char E2011913_mwPlyFxCnvFrmZ32_inv_hn[];
extern char E2011914_mwPlyFxCnvFrmZ32_no_frm[];
extern char D_002215C0[], D_002215F8[];
extern char D_00221630[], D_00221668[];
extern char D_00221698[], D_002216D0[];
extern char D_00221708[], D_00221740[];
extern char D_00221778[], D_002217B0[];
extern char D_00221C48[], D_00221C80[], D_00221CB8[], D_00221CF0[];

void mwsfsfx_CnvFrmInfToSfx(MwsfdPly *ply, MwsfdFrm *frm, SfxFrame *prm);
void SFX_CnvFrmARGB8888(SfxHn *hn, SfxFrame *frm, void *buf);
void SFX_CnvFrmYUV422(SfxHn *hn, SfxFrame *frm, void *buf);
void SFX_CnvFrmY84C44(SfxHn *hn, SfxFrame *frm, void *ybuf, void *cbuf);
void SFX_CnvFrmARGB8888Mb(SfxHn *hn, SfxFrame *frm, void *buf);
void SFX_CnvFrmRGB888(SfxHn *hn, SfxFrame *frm, void *buf);
int SFX_GetTypeInterlace(SfxHn *hn);
void SFX_CnvFrmClipARGB8888(SfxHn *sfx, SfxFrame *prm, void *out, int x, int y, int w, int h);
void SFX_CnvFrmClipYUV422(SfxHn *sfx, SfxFrame *prm, void *out, int x, int y, int w, int h);

/* Gives a player's picture converter. Many movie functions use it, such as the depth and see-through settings and
   the picture conversions.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c MWSFSFX_GetSfxHn
void *MWSFSFX_GetSfxHn(MwsfdPly *ply) {
    return ply->sfx;
}

/* Sets a player's picture converter. No code in either game calls it.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c MWSFSFX_SetSfxHn
void MWSFSFX_SetSfxHn(MwsfdPly *ply, void *sfx) {
    ply->sfx = sfx;
}

/* Sets one of the picture converter's numbered conversion tables. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c MWSFD_SetSfxCnvTbl
void MWSFD_SetSfxCnvTbl(MwsfdPly *ply, int index, int value) {
    SFX_SetCnvTable(ply->sfx, index, value);
}

/* Gives one of the picture converter's numbered conversion tables. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c MWSFD_GetSfxCnvTbl
int MWSFD_GetSfxCnvTbl(MwsfdPly *ply, int index) {
    return SFX_GetCnvTable(ply->sfx, index);
}

/* Converts a depth-movie picture from mwPlyGetCurFrm into 2-byte depth values (a depth movie stores how far away each
   point is), written where `arg` says. An invalid player, or a picture record with no picture in it, is reported as
   an error. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c mwPlyFxCnvFrmZ16
void mwPlyFxCnvFrmZ16(MwsfdPly *ply, MwsfdFrm *frm, int arg) {
    SfxFrame prm;
    void *sfx;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(E2011911_mwPlyFxCnvFrmZ16_inv_hn);
    } else if (frm->bufadr == 0) {
        MWSFSVM_Error(E2011912_mwPlyFxCnvFrmZ16_no_frm);
    } else {
        sfx = MWSFSFX_GetSfxHn(ply);
        mwsfsfx_CnvFrmInfToSfx(ply, frm, &prm);
        SFX_CnvFrmZ16(sfx, &prm, arg);
    }
}

/* Converts a depth-movie picture into 4-byte depth values, written where `arg` says. An invalid player, or a picture
   record with no picture in it, is reported as an error. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c mwPlyFxCnvFrmZ32
void mwPlyFxCnvFrmZ32(MwsfdPly *ply, MwsfdFrm *frm, int arg) {
    SfxFrame prm;
    void *sfx;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(E2011913_mwPlyFxCnvFrmZ32_inv_hn);
    } else if (frm->bufadr == 0) {
        MWSFSVM_Error(E2011914_mwPlyFxCnvFrmZ32_no_frm);
    } else {
        sfx = MWSFSFX_GetSfxHn(ply);
        mwsfsfx_CnvFrmInfToSfx(ply, frm, &prm);
        SFX_CnvFrmZ32(sfx, &prm, arg);
    }
}

/* Converts a decoded picture into 4-byte colour points (see-through, red, green and blue, one byte each), ready to draw
   as a texture (a picture the graphics chip lays onto the screen). An invalid player, or a picture record with no
   picture in it, is reported as an error. No code in either game calls it: the game draws the decoded pictures itself
   (update_movie).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: RE4 CubeEvil4 src/lib/mwsfx_ARGB8888PLN.c mwPlyFxCnvFrmARGB8888
void mwPlyFxCnvFrmARGB8888(MwsfdPly *ply, MwsfdFrm *frm, void *buf) {
    SfxFrame prm;
    void *sfx;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_002215C0 /* "E201195: mwPlyFxCnvFrmARGB8888: handle is invalid." */);
    } else if (frm->bufadr == 0) {
        MWSFSVM_Error(D_002215F8 /* "E201196: mwPlyFxCnvFrmARGB8888: getfrm is failed." */);
    } else {
        sfx = MWSFSFX_GetSfxHn(ply);
        mwsfsfx_CnvFrmInfToSfx(ply, frm, &prm);
        SFX_CnvFrmARGB8888(sfx, &prm, buf);
    }
}

/* Converts a decoded picture into the brightness-and-colour layout with colour at half width (each two points share
   one pair of colour parts). An invalid player, or a picture record with no picture in it, is reported as an error.
   No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
void mwPlyFxCnvFrmYUV422(MwsfdPly *ply, MwsfdFrm *frm, void *buf) {
    SfxFrame prm;
    void *sfx;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221630 /* "E201197: mwPlyFxCnvFrmYUV422: handle is invalid." */);
    } else if (frm->bufadr == 0) {
        MWSFSVM_Error(D_00221668 /* "E201198: mwPlyFxCnvFrmYUV422: getfrm is failed." */);
    } else {
        sfx = MWSFSFX_GetSfxHn(ply);
        mwsfsfx_CnvFrmInfToSfx(ply, frm, &prm);
        SFX_CnvFrmYUV422(sfx, &prm, buf);
    }
}

/* Converts a decoded picture into two areas: brightness at one byte a point, and colour at half a byte for each of its
   two parts. An invalid player, or a picture record with no picture in it, is reported as an error. No code in either
   game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: RE4 CubeEvil4 src/lib/mwsfx_Y84C44.c mwPlyFxCnvFrmY84C44
void mwPlyFxCnvFrmY84C44(MwsfdPly *ply, MwsfdFrm *frm, void *ybuf, void *cbuf) {
    SfxFrame prm;
    void *sfx;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        /* @bug: both reports name mwPlyFxCnvFrmYUV422, not this function. */
        MWSFSVM_Error(D_00221698 /* "E201199: mwPlyFxCnvFrmYUV422: handle is invalid." */);
        return;
    }
    if (frm->bufadr == 0) {
        MWSFSVM_Error(D_002216D0 /* "E2011910: mwPlyFxCnvFrmYUV422: getfrm is failed." */);
        return;
    }
    sfx = MWSFSFX_GetSfxHn(ply);
    mwsfsfx_CnvFrmInfToSfx(ply, frm, &prm);
    SFX_CnvFrmY84C44(sfx, &prm, ybuf, cbuf);
}

/* Converts a decoded picture into 4-byte colour points kept in block order (16-by-16 blocks, 1,024 bytes each). An
   invalid player, or a picture record with no picture in it, is reported as an error. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
void mwPlyFxCnvFrmMbARGB8888(MwsfdPly *ply, MwsfdFrm *frm, void *buf) {
    SfxFrame prm;
    void *sfx;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221708 /* "E212176: mwPlyFxCnvFrmMbARGB8888: handle is invalid." */);
    } else if (frm->bufadr == 0) {
        MWSFSVM_Error(D_00221740 /* "E212177: mwPlyFxCnvFrmMbARGB8888: getfrm is failed." */);
    } else {
        sfx = MWSFSFX_GetSfxHn(ply);
        mwsfsfx_CnvFrmInfToSfx(ply, frm, &prm);
        SFX_CnvFrmARGB8888Mb(sfx, &prm, buf);
    }
}

/* Converts a decoded picture into 3-byte colour points (red, green and blue, one byte each, no see-through). An
   invalid player, or a picture record with no picture in it, is reported as an error. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
void mwPlyFxCnvFrmRGB888(MwsfdPly *ply, MwsfdFrm *frm, void *buf) {
    SfxFrame prm;
    void *sfx;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221778 /* "E301284: mwPlyFxCnvFrmRGB888: handle is invalid." */);
    } else if (frm->bufadr == 0) {
        MWSFSVM_Error(D_002217B0 /* "E301285: mwPlyFxCnvFrmRGB888: getfrm is failed." */);
    } else {
        sfx = MWSFSFX_GetSfxHn(ply);
        mwsfsfx_CnvFrmInfToSfx(ply, frm, &prm);
        SFX_CnvFrmRGB888(sfx, &prm, buf);
    }
}

/* Switches a movie's colour correction on (1) or off (0), in its picture converter. It runs once per movie when the
   movie's header is checked (mwsffrm_SfhColAdj), each time a movie starts (MWSFFRM_ClearColAdj), and through
   MWSFD_SetColAdj.
   Name: from Monster Hunter's symbol table (CRI's own name).
   How the games differ: File 2 also has its own copy in mwsfsfx_2_f2.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c MWSFSFX_SetColAdj
void MWSFSFX_SetColAdj(MwsfdPly *ply, int value) {
    SFX_SetColAdj(ply->sfx, value);
}

/* Says whether a movie's colour correction is on (1) or off (0). No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c MWSFD_GetColAdj
int MWSFD_GetColAdj(MwsfdPly *ply) {
    return SFX_GetColAdj(ply->sfx);
}

/* Sets the nearest and farthest depth a depth movie's values are kept within (in the depth movie's own units). No code
   in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   How the games differ: File 2 also has its own copy in mwsfdsfx_f2.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c mwPlyFxSetZclip
void mwPlyFxSetZclip(MwsfdPly *ply, float zmin, float zmax) {
    SFX_SetZclip(ply->sfx, zmin, zmax);
}

/* Gives the nearest and farthest depth a depth movie's values are kept within (in the depth movie's own units). No code
   in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c mwPlyFxGetZclip
void mwPlyFxGetZclip(MwsfdPly *ply, float *zmin, float *zmax) {
    SFX_GetZclip(ply->sfx, zmin, zmax);
}

/* Gives a movie's whole extra-data block: where it is and its length in bytes. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c MWSFD_GetAinfAll
void MWSFD_GetAinfAll(MwsfdPly *ply, char **addr, int *size) {
    MwsfdAddInf *inf = &ply->addInf;

    *addr = inf->addr;
    *size = inf->size;
}

/* Hands the picture converter the present picture's extra data. mwsffrm_SavePicUsrDat calls it each time a picture
   is handed to the game.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c MWSFSFX_SetPicUsrDat
void MWSFSFX_SetPicUsrDat(MwsfdPly *ply, char *ud, int size) {
    SFX_SetPicUsrDat(ply->sfx, ud, size);
}

/* Says whether the present picture's extra data carries the "C" mark (which asks for colour correction).
   mwsffrm_CheckColAdjByFrm asks it each time a picture with extra data is handed to the game.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c MWSFSFX_IsFrmCcs
int MWSFSFX_IsFrmCcs(MwsfdPly *ply) {
    return SFX_GetTypeCcs(ply->sfx);
}

/* Says whether the present picture's extra data marks it as split into two half-images (each every other line of the
   picture). mwsffrm_DecideFrmType asks it each time a picture is handed to the game.
   Name: from Monster Hunter's symbol table (CRI's own name).
   How the games differ: File 2 also has its own copy in mwsfsfx_2_f2.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c MWSFD_IsFrmDivField
int MWSFD_IsFrmDivField(MwsfdPly *ply) {
    return SFX_GetTypeDivField(ply->sfx);
}

/* Says whether the present picture's extra data carries the "C" mark (which asks for colour correction). No code in
   either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c MWSFD_IsFrmCcs
int MWSFD_IsFrmCcs(MwsfdPly *ply) {
    return MWSFSFX_IsFrmCcs(ply);
}

/* Sets whether a picture's two half-images are handled apart (1) or together (0). No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c MWSFD_SetSplitField
void MWSFD_SetSplitField(MwsfdPly *ply, int value) {
    SFX_SetSplitField(ply->sfx, value);
}

/* Says whether a picture's two half-images are handled apart (1) or together (0). No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c MWSFD_GetSplitField
int MWSFD_GetSplitField(MwsfdPly *ply) {
    return SFX_GetSplitField(ply->sfx);
}

/* Sets whether a movie's pictures are written out as whole images (1), not as two woven halves. No code in either game
   calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c MWSFD_SetProgOut
void MWSFD_SetProgOut(MwsfdPly *ply, int value) {
    SFX_SetProgOut(ply->sfx, value);
}

/* Says whether a movie's pictures are written out as whole images (1) or as two woven halves (0). No code in either
   game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c MWSFD_GetProgOut
int MWSFD_GetProgOut(MwsfdPly *ply) {
    return SFX_GetProgOut(ply->sfx);
}

/* Says whether the present picture's extra data marks it as two woven half-images. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c MWSFD_IsFrmInterlace
int MWSFD_IsFrmInterlace(MwsfdPly *ply) {
    return SFX_GetTypeInterlace(ply->sfx);
}

/* Converts a rectangle cut out of a decoded picture into 4-byte colour points. In: the player; the picture; where to
   write; the rectangle's left, top, width and height, in points. An invalid player, or a picture record with no
   picture in it, is reported as an error. The upper-half and lower-half converters call it; no code in either game
   calls those.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
void MWSFD_CnvFrmClipARGB8888(MwsfdPly *ply, MwsfdFrm *frm, void *out, int x, int y, int w, int h) {
    SfxFrame prm;
    void *sfx;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221C48 /* "E306165: MWSFD_CnvFrmClipARGB8888: handle is invalid." */);
    } else if (frm->bufadr == 0) {
        MWSFSVM_Error(D_00221C80 /* "E306166: MWSFD_CnvFrmClipARGB8888: getfrm is failed." */);
    } else {
        sfx = MWSFSFX_GetSfxHn(ply);
        mwsfsfx_CnvFrmInfToSfx(ply, frm, &prm);
        SFX_CnvFrmClipARGB8888(sfx, &prm, out, x, y, w, h);
    }
}

/* Converts a rectangle cut out of a decoded picture into the brightness-and-colour layout with colour at half width.
   In: as the function above. An invalid player, or a picture record with no picture in it, is reported as an error.
   The upper-half and lower-half converters call it; no code in either game calls those.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
void MWSFD_CnvFrmClipYUV422(MwsfdPly *ply, MwsfdFrm *frm, void *out, int x, int y, int w, int h) {
    SfxFrame prm;
    void *sfx;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221CB8 /* "E306167: MWSFD_CnvFrmClipYUV422: handle is invalid." */);
    } else if (frm->bufadr == 0) {
        MWSFSVM_Error(D_00221CF0 /* "E306168: MWSFD_CnvFrmClipYUV422: getfrm is failed." */);
    } else {
        sfx = MWSFSFX_GetSfxHn(ply);
        mwsfsfx_CnvFrmInfToSfx(ply, frm, &prm);
        SFX_CnvFrmClipYUV422(sfx, &prm, out, x, y, w, h);
    }
}
