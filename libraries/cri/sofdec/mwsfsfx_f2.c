// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > mwsfsfx_f2.c */
/* CRI Sofdec effects: composition mode, output Z values, Z tables and largest alpha value.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsfx.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define SFX_GetCompoMode func_0017CF10 /* the shared sfxa_1.c uses this name; the link finds its address here */
#include "cri/sfx_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

extern char D_00228570[];
extern char D_00228620[];
extern char D_00228658[];
extern char D_00228690[];
extern char D_002286C8[];
extern char D_00228788[];
extern char D_002287B8[];
extern char D_002287E8[];
extern char D_00228818[];
extern char D_00228958[];

void *MWSFSFX_GetSfxHn(MwsfdPly *ply);
void mwsfsfx_CnvFrmInfToSfx(MwsfdPly *ply, MwsfdFrm *frm, SfxFrame *prm);

/* Gives how a movie's pictures are combined with what is behind them (the modes are listed at mwsfsfx.c's
   mwPlyFxGetCompoMode). 0 with an error report for an invalid player. No code in File 2 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c mwPlyFxGetCompoMode
int mwPlyFxGetCompoMode(MwsfdPly *ply) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00228570 /* "E2011915: mwPlyFxGetCompoMode: handle is invalid." */);
        return 0;
    }
    return SFX_GetCompoMode(MWSFSFX_GetSfxHn(ply));
}

/* Sets the scale applied to a depth movie's depth values. (A depth movie stores how far away each point is, so drawn
   objects can pass in front of it or behind it.) An invalid player is reported as an error. No code in File 2 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c mwPlyFxSetOutZscale
void mwPlyFxSetOutZscale(MwsfdPly *ply, int value) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00228620 /* "E2011918: mwPlyFxSetOutZscale: handle is invalid." */);
        return;
    }
    SFX_SetOutZscale(MWSFSFX_GetSfxHn(ply), value);
}

/* Gives the scale applied to a depth movie's depth values. 0 with an error report for an invalid player. No code in
   File 2 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c mwPlyFxGetOutZscale
int mwPlyFxGetOutZscale(MwsfdPly *ply) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00228658 /* "E2011919: mwPlyFxGetOutZscale: handle is invalid." */);
        return 0;
    }
    return SFX_GetOutZscale(MWSFSFX_GetSfxHn(ply));
}

/* Sets the amount added to a depth movie's depth values. An invalid player is reported as an error. No code in File 2
   calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c mwPlyFxSetOutZoffset
void mwPlyFxSetOutZoffset(MwsfdPly *ply, int value) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00228690 /* "E2011920: mwPlyFxSetOutZoffset: handle is invalid." */);
        return;
    }
    SFX_SetOutZoffset(MWSFSFX_GetSfxHn(ply), value);
}

/* Gives the amount added to a depth movie's depth values. 0 with an error report for an invalid player. No code in File
   2 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c mwPlyFxGetOutZoffset
int mwPlyFxGetOutZoffset(MwsfdPly *ply) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_002286C8 /* "E2011921: mwPlyFxGetOutZoffset: handle is invalid." */);
        return 0;
    }
    return SFX_GetOutZoffset(MWSFSFX_GetSfxHn(ply));
}

/* Builds the table that turns a depth movie's values into 2-byte depth values for the screen's depth memory (where
   the graphics chip keeps how far away each drawn point is), from one decoded picture. An invalid player, or a picture
   record with no picture in it, is reported as an error. No code in File 2 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c MWSFD_MakeTblZ16
void MWSFD_MakeTblZ16(MwsfdPly *ply, MwsfdFrm *frm) {
    SfxFrame prm;
    void *sfx;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00228788 /* "E202283: MWSFD_MakeTblZ16: handle is invalid." */);
        return;
    }
    if (frm->bufadr == 0) {
        MWSFSVM_Error(D_002287B8 /* "E202284: MWSFD_MakeTblZ16: getfrm is failed." */);
        return;
    }
    sfx = MWSFSFX_GetSfxHn(ply);
    mwsfsfx_CnvFrmInfToSfx(ply, frm, &prm);
    SFX_MakeTblZ16(sfx, &prm);
}

/* Builds the table that turns a depth movie's values into 4-byte depth values for the screen's depth memory, from one
   decoded picture. An invalid player, or a picture record with no picture in it, is reported as an error. No code in
   File 2 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c MWSFD_MakeTblZ32
void MWSFD_MakeTblZ32(MwsfdPly *ply, MwsfdFrm *frm) {
    SfxFrame prm;
    void *sfx;

    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_002287E8 /* "E202285: MWSFD_MakeTblZ32: handle is invalid." */);
        return;
    }
    if (frm->bufadr == 0) {
        MWSFSVM_Error(D_00228818 /* "E202286: MWSFD_MakeTblZ32: getfrm is failed." */);
        return;
    }
    sfx = MWSFSFX_GetSfxHn(ply);
    mwsfsfx_CnvFrmInfToSfx(ply, frm, &prm);
    SFX_MakeTblZ32(sfx, &prm);
}

/* Gives the largest see-through value a movie's pictures are given (0 is clear, 128 fully solid). 0 with an error
   report for an invalid player. No code in File 2 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsfx.c MWSFD_GetMaxAlpha
int MWSFD_GetMaxAlpha(MwsfdPly *ply) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00228958 /* "E304161: MWSFD_GetMaxAlpha: handle is invalid." */);
        return 0;
    }
    return SFX_GetMaxAlpha(MWSFSFX_GetSfxHn(ply));
}
