// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfply_scan3.c */
/* CRI Sofdec player: the part of starting that all sources share.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfply.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define MWSST_Restart MWSST_Reset
#define mwsfsfx_ResetAddInf MWSFTAG_InitTagInf
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

void mwsfd_InitForStart(MwsfdPly *ply);
int mwPlySfdStandby(MwsfdPly *ply);
void MWSFFRM_ClearColAdj(MwsfdPly *ply);
extern char D_00220CE0[];
extern char D_00220D10[];

/* Makes a player ready for a new movie: puts the decoder, the sound feed, the colour correction and the extra data
   back to their starting state, clears the counts, puts the decoder on standby, applies the player's pause setting,
   starts the sound feed paused (the library's regular job lets it go once the movie begins), and marks the player
   as "getting ready". The start functions (mwSfdStartSj, mwSfdStartMem, mwSfdStartFnameSub) call it each time a movie
   starts.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfply.c mw_sfd_start_ex
void mw_sfd_start_ex(MwsfdPly *ply) {
    void *input;

    MWSFLIB_GetLibWorkPtr();
    if (ply->sfd != 0) {
        if (MWSFCRE_ResetSfdHn(ply) != 0) {
            MWSFSVM_Error(D_00220CE0 /* "E0203263: mw_sfd_start_ex: RESET failed." */);
            return;
        }
        MWSST_Restart(ply);
        MWSFFRM_ClearColAdj(ply);
        MWSFTAG_ResetAinfSj(ply);
        if (MWSFTAG_SetAinfSj(ply) != 0) {
            MWSFSVM_Error(D_00220D10 /* "E201213 mw_sfd_start_ex: can't set AddInfSJ" */);
            return;
        }
        mwsfsfx_ResetAddInf(ply);
    }
    mwsfd_InitForStart(ply);
    mwPlySfdStandby(ply);
    mwSfdPause(ply, ply->pause);
    /* Start the sound feed paused. */
    input = &ply->sst;
    mwsst_Pause(input, 1);
    mwsst_Start(input);
    ply->numSkipDisp = 0;
    ply->linkPrev = 0;
    ply->stat = MWSFD_STAT_PREP;
}

