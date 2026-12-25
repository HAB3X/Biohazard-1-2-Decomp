// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsfx.c */
/* CRI Sofdec effects: frame conversion records, output buffer, composition mode, Z values and luminance key.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsfx.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfx_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

extern char D_00221528[];
extern char D_002215A0[];
extern char D_002219A8[];
extern char D_002219E8[];
extern char D_00221A20[];
extern char D_00221A58[];
extern char D_00221A90[];
extern char D_00221AC8[];
extern char D_00221B88[];
extern char D_00221BB8[];
extern char D_00221970[];

int mwsfsfx_CnvFrmFmtTypeToSfx(unsigned int format);
void mwsfsfx_SetYcc420plnInfToSfx(MwsfdFrm *frm, SfxFrame *prm);
int mwsfsfx_SetNfrm(MwsfdFrm *frm, SfxFrame *prm);
void mwsfsfx_SetSfxBufInf(SfxPlane *plane, int addr, int pitch, int height);
void mwsfsfx_SetSfxInfTag(MwsfdPly *ply, MwsfdFrm *frm, SfxFrame *prm);
void mwsfsfx_SetFrmDetail(MwsfdPly *ply, SfxFrame *prm);
void MWSFSFX_SetOutBufSize(MwsfdPly *ply, int a, int b, int c);
void *MWSFSFX_GetSfxHn(MwsfdPly *ply);
void mwsfsfx_CnvFrmInfToSfx(MwsfdPly *ply, MwsfdFrm *frm, SfxFrame *prm);

/* Gives the work memory a picture converter needs: 6,175 bytes, whatever the picture size. mwPlyCalcWorkCompo and
   mwsfcre_MallocCompoWork ask it when the game makes a movie player.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c MWSFSFX_CalcHnWorkSiz
int MWSFSFX_CalcHnWorkSiz(int width, int height) {
    return 6175;
}

/* Makes a player's picture converter in the work memory given (`wksize` bytes at `work`). `a2` and `a3` are the
   largest picture's width and height in points, as mwPlyCreateSofdec passes them. mwPlyCreateSofdec calls it when the
   game makes a movie player.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c MWSFSFX_Create
SfxHn *MWSFSFX_Create(int work, int wksize, int a2, int a3) {
    return SFX_Create(work, wksize, a2, a3);
}

/* Frees a picture converter. mwSfdDestroy calls it when the game removes a movie player.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c MWSFSFX_Destroy
void MWSFSFX_Destroy(void *sfx) {
    SFX_Destroy(sfx);
}

/* Turns the player's picture record into the form the picture converter takes. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c MWSFD_CnvFrmInfToSfx
void MWSFD_CnvFrmInfToSfx(MwsfdPly *ply, MwsfdFrm *frm, SfxFrame *prm) {
    mwsfsfx_CnvFrmInfToSfx(ply, frm, prm);
}

/* Turns the player's picture record into the form the picture converter takes: memory layout, where the picture's parts
   lie, its number, its extra data and its layout details. Only the picture-conversion functions use it
   (mwPlyFxCnvFrm... and the depth-table ones), and no code in either game calls those: the game draws the decoded
   pictures itself.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c mwsfsfx_CnvFrmInfToSfx
void mwsfsfx_CnvFrmInfToSfx(MwsfdPly *ply, MwsfdFrm *frm, SfxFrame *prm) {
    prm->frmfmt = mwsfsfx_CnvFrmFmtTypeToSfx(frm->buffmt);
    mwsfsfx_SetYcc420plnInfToSfx(frm, prm);
    mwsfsfx_SetNfrm(frm, prm);
    mwsfsfx_SetSfxInfTag(ply, frm, prm);
    mwsfsfx_SetFrmDetail(ply, prm);
}

/* Turns the player's number for a picture memory layout into the converter's (1 blocks of brightness and colour, 2
   blocks of 4-byte colour, 3 layers). The numbers are the same; an unknown one is reported and becomes 3.
   mwsfsfx_CnvFrmInfToSfx calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c mwsfsfx_CnvFrmFmtTypeToSfx
int mwsfsfx_CnvFrmFmtTypeToSfx(unsigned int format) {
    int result;

    switch (format) {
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
        MWSFSVM_Error(D_00221528 /* "E201184 : MwsfdBufFmt value is invalid." */);
        result = 3;
        break;
    }
    return result;
}

/* Gives the converter a picture's size and where its data lies: one area, or, for layout 3 (layers), separate areas
   for brightness and the two colour parts. mwsfsfx_CnvFrmInfToSfx calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c mwsfsfx_SetYcc420plnInfToSfx
void mwsfsfx_SetYcc420plnInfToSfx(MwsfdFrm *frm, SfxFrame *prm) {
    MwsfdPlanes out;
    int width = frm->width;
    int height = frm->height;
    int mode = frm->buffmt;

    prm->width = width;
    prm->height = height;
    if (mode != 3) {
        mwsfsfx_SetSfxBufInf(&prm->plane[0], (int)frm->bufadr, width, height);
        return;
    }
    mwPlyCalcYccPlane((int)frm->bufadr, width, height, &out);
    mwsfsfx_SetSfxBufInf(&prm->plane[0], (int)out.addr0, out.stride0, height);
    mwsfsfx_SetSfxBufInf(&prm->plane[1], (int)out.addr1, out.stride1, height);
    mwsfsfx_SetSfxBufInf(&prm->plane[2], (int)out.addr2, out.stride2, height);
}

/* Passes on a picture's number within its file. mwsfsfx_CnvFrmInfToSfx calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c mwsfsfx_SetNfrm
int mwsfsfx_SetNfrm(MwsfdFrm *frm, SfxFrame *prm) {
    return prm->fno = frm->fno_per_file;
}

/* Fills in one picture area's address, line length (in bytes) and height (in lines). mwsfsfx_SetYcc420plnInfToSfx
   calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c mwsfsfx_SetSfxBufInf
void mwsfsfx_SetSfxBufInf(SfxPlane *plane, int addr, int pitch, int height) {
    plane->addr = addr;
    plane->pitch = pitch;
    plane->height = height;
}

/* Turns the player's number for where colour points sit into the converter's: the numbers 0 and 1 are the same
   (the two placings CRI's header allows; the code does not show which is which). An unknown one is reported and
   becomes 1. mwsfsfx_SetFrmDetail and mwsfsfx_CnvSfxChromaFormat call it.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c mwsfsfx_CnvSfxChromaPos
int mwsfsfx_CnvSfxChromaPos(MwsfdChromaPos position) {
    int result = 1;

    switch (position) {
    case 0:
        result = 0;
        break;
    case 1:
        result = 1;
        break;
    default:
        MWSFSVM_Error(D_002215A0 /* "E301274 : chromapos is invalid." */);
        break;
    }
    return result;
}

/* Switches a movie's colour correction on (1) or off (0). mwsffrm_CheckColAdjByFrm calls it each time a picture with
   extra data is handed to the game.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c MWSFD_SetColAdj
void MWSFD_SetColAdj(MwsfdPly *ply, int value) {
    MWSFSFX_SetColAdj(ply, value);
}

/* Sets the size of the memory a movie's pictures are written to: `a`, the length of one line in bytes, and `b`, the
   number of lines. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   How the games differ: File 2 also has its own copy in func_00BF4F48_f2.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c mwPlyFxSetOutBufPitchHeight
void mwPlyFxSetOutBufPitchHeight(MwsfdPly *ply, int a, int b) {
    MWSFSFX_SetOutBufSize(ply, a, b, 0);
}

/* Gives the size last set for the memory a movie's pictures are written to: the length of one line (in bytes, as the
   setters pass it) and the number of lines. An invalid player is reported as an error. mwPlyFxGetOutBufSize calls it;
   no code in either game calls that.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c mwPlyFxGetOutBufPitchHeight
void mwPlyFxGetOutBufPitchHeight(MwsfdPly *ply, int *width, int *height) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_002219A8 /* "E307092: mwPlyFxGetOutBufPitchHeight: handle is invalid." */);
        return;
    }
    SFX_GetOutBufSize(MWSFSFX_GetSfxHn(ply), width, height);
}

/* Sets the size of the memory a movie's pictures are written to: `a`, the length of one line in bytes, and `b`, the
   number of lines. It passes 0 as the last value, which tells the converter the width is in bytes, not points
   (sfx_ob.h's unitWidth). It does the same as mwPlyFxSetOutBufPitchHeight. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   How the games differ: File 2 also has its own copy in func_00BF4F48_1_f2.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c mwPlyFxSetOutBufSize
void mwPlyFxSetOutBufSize(MwsfdPly *ply, int a, int b) {
    MWSFSFX_SetOutBufSize(ply, a, b, 0);
}

/* Gives the size last set for the memory a movie's pictures are written to. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c mwPlyFxGetOutBufSize
void mwPlyFxGetOutBufSize(MwsfdPly *ply, int *width, int *height) {
    mwPlyFxGetOutBufPitchHeight(ply, width, height);
}

/* Sets the size of the memory a movie's pictures are written to: `a`, the width; `b`, the number of lines; `c`,
   whether the width is counted in points (1) or bytes (0). Both callers pass 0, so the width is a length in bytes.
   An invalid player is reported as an error. mwPlyFxSetOutBufSize and mwPlyFxSetOutBufPitchHeight call it; no code in
   either game calls those.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c MWSFSFX_SetOutBufSize
void MWSFSFX_SetOutBufSize(MwsfdPly *ply, int a, int b, int c) {
    void *sfx;

    if (!MWSFD_IsEnableHndl(ply)) {
        MWSFSVM_Error(D_002219E8 /* "E306091: MWSFSFX_SetOutBufSize: handle is invalid." */);
        return;
    }
    sfx = MWSFSFX_GetSfxHn(ply);
    SFX_SetOutBufSize(sfx, a, b);
    SFX_SetUnitWidth(sfx, c);
}

/* Sets the scale applied to a depth movie's depth values. (A depth movie stores how far away each point is, so drawn
   objects can pass in front of it or behind it.) An invalid player is reported as an error. No code in either game
   calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   How the games differ: File 2 also has its own copy in func_001613E0_f2.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c mwPlyFxSetOutZscale
void mwPlyFxSetOutZscale(MwsfdPly *ply, int value) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221A20 /* "E2011918: mwPlyFxSetOutZscale: handle is invalid." */);
        return;
    }
    SFX_SetOutZscale(MWSFSFX_GetSfxHn(ply), value);
}

/* Gives the scale applied to a depth movie's depth values. 0 with an error report for an invalid player. No code in
   either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   How the games differ: File 2 also has its own copy in mwsfsfx_f2.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c mwPlyFxGetOutZscale
int mwPlyFxGetOutZscale(MwsfdPly *ply) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221A58 /* "E2011919: mwPlyFxGetOutZscale: handle is invalid." */);
        return 0;
    }
    return SFX_GetOutZscale(MWSFSFX_GetSfxHn(ply));
}

/* Sets the amount added to a depth movie's depth values. An invalid player is reported as an error. No code in either
   game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   How the games differ: File 2 also has its own copy in func_001614A8_f2.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c mwPlyFxSetOutZoffset
void mwPlyFxSetOutZoffset(MwsfdPly *ply, int value) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221A90 /* "E2011920: mwPlyFxSetOutZoffset: handle is invalid." */);
        return;
    }
    SFX_SetOutZoffset(MWSFSFX_GetSfxHn(ply), value);
}

/* Gives the amount added to a depth movie's depth values. 0 with an error report for an invalid player. No code in
   either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   How the games differ: File 2 also has its own copy in func_00161510_f2.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c mwPlyFxGetOutZoffset
int mwPlyFxGetOutZoffset(MwsfdPly *ply) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221AC8 /* "E2011921: mwPlyFxGetOutZoffset: handle is invalid." */);
        return 0;
    }
    return SFX_GetOutZoffset(MWSFSFX_GetSfxHn(ply));
}

/* Says whether a player was made for a bare picture stream (kind 2), which carries no extra data. MWSFTAG_SetAinfSj
   and MWSFTAG_ClearUsrSj ask it when a movie player is made and each time a movie starts.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c mwsftag_IsPlayM1V
int mwsftag_IsPlayM1V(MwsfdPly *ply) {
    return ply->cre.type == 2;
}

/* Says whether a player made with these settings reads a movie's extra data (CRI's "tag" information). Two of the
   combining modes do: 0 (automatic, MWSFD_COMPO_AUTO) and 0x101 (depth, MWSFD_COMPO_Z). It is asked when the game
   makes a movie player (mwPlyCalcWorkCompo, mwsfcre_MallocCompoWork, MWSFTAG_CreateAinfSj).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c MWSFTAG_IsUseAinfSj
int MWSFTAG_IsUseAinfSj(MwsfdCreInf *cre) {
    int result;

    switch (cre->addInfMode) {
    case 0:
    case 0x101:
        result = 1;
        break;
    default:
        result = 0;
        break;
    }
    return result;
}

/* Gives the range of depth values in one picture of a depth movie: `first` and `second`, the two ends of the range,
   as SFX_GetZfrmRange gives them. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c MWSFD_GetZfrmRange
void MWSFD_GetZfrmRange(MwsfdPly *ply, MwsfdFrm *frm, int *first, int *second) {
    SfxFrame prm;
    void *sfx = MWSFSFX_GetSfxHn(ply);

    mwsfsfx_CnvFrmInfToSfx(ply, frm, &prm);
    SFX_GetZfrmRange(sfx, &prm, first, second);
}

/* Sets how a movie is made see-through by brightness: `a` and `b`, the two brightness limits (0 to 255; below `a`
   fully clear, above `b` fully solid), and which way round (mode 1: dark is solid). No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c mwPlyFxSetLumiPrm
void mwPlyFxSetLumiPrm(MwsfdPly *ply, int a, int b, int mode) {
    SFX_SetALumiPrm(MWSFSFX_GetSfxHn(ply), a, b, mode == 1);
}

/* Builds the table that turns a depth movie's values into 2-byte depth values for the screen's depth memory (where
   the graphics chip keeps how far away each drawn point is), from one decoded picture. An invalid player, or a picture
   record with no picture in it, is reported as an error. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   How the games differ: File 1 also has its own copy in mwsfsfx_1_f1.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c MWSFD_MakeTblZ16
void MWSFD_MakeTblZ16(MwsfdPly *ply, MwsfdFrm *frm) {
    SfxFrame prm;
    void *sfx;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221B88 /* "E202283: MWSFD_MakeTblZ16: handle is invalid." */);
        return;
    }
    if (frm->bufadr == 0) {
        MWSFSVM_Error(D_00221BB8 /* "E202284: MWSFD_MakeTblZ16: getfrm is failed." */);
        return;
    }
    sfx = MWSFSFX_GetSfxHn(ply);
    mwsfsfx_CnvFrmInfToSfx(ply, frm, &prm);
    SFX_MakeTblZ16(sfx, &prm);
}

/* Gives how a movie's pictures are combined with what is behind them: 0 automatic, 0x11 solid, 0x21 see-through by
   a mask, 0x31 see-through by brightness, 0x41 three levels of see-through, 0x101 depth. 0 with an error report for
   an invalid player. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   How the games differ: File 2 also has its own copy in func_001611D8_f2.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c MWSFD_GetMaxAlpha (the same bytes as this function, under the donor's name)
int mwPlyFxGetCompoMode(MwsfdPly *ply) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221970 /* "E2011915: mwPlyFxGetCompoMode: handle is invalid." */);
        return 0;
    }
    return SFX_GetCompoMode(MWSFSFX_GetSfxHn(ply));
}

/* Sets how a movie's pictures are combined with what is behind them (the modes are listed at mwPlyFxGetCompoMode), in
   its picture converter. mwPlyCreateSofdec calls it when the game makes a movie player; mwPlyFxSetCompoMode passes a
   new mode on.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c MWSFD_SetZTblCbFn (the same bytes as this function, under the donor's name)
void MWSFSFX_SetCompoMode(MwsfdPly *ply, int mode) {
    SFX_SetCompoMode(MWSFSFX_GetSfxHn(ply), mode);
}
