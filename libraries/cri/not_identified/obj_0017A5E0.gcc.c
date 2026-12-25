// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_0017A5E0.gcc.c */
/* CRI Sofdec player (MWSFD): stopping the decode server at a safe point; MWSTM: start-up.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_0017A5E0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

int MWSFSVR_CheckForceSvrBdr(MwsfdPly *ply);
void MWSFD_SetReqSvrBdrHn(MwsfdPly *ply, int sw);

/* Waits until the movie decoding job is between two pieces of work, so that the caller can safely stop or pause the
   movie. The decoding job is the movie library's idle-time work: it unpacks pictures whenever the game has time to
   spare. The game's movie player runs this when a movie is stopped (mwSfdStopDec) or paused (mwSfdPause).
   In: `ply`, the player.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_0017A5E0.gcc.c func_0017A5E0 (the same bytes as this function, under the donor's name)
void mwlSfdSleepDecSvr(MwsfdPly *ply) {
    mwPlySaveRsc();                  /* hand the scratchpad (fast on-chip memory) to the movie decoder */
    MWSFD_SetReqSvrBdrHn(ply, 1);    /* ask the decoding job to stay out of this player */
    MWSFSVM_GotoIdleBorder();        /* wait until the job is between two pieces of work */
    MWSFD_SetReqSvrBdrHn(ply, 0);    /* take the request back */
    mwPlyRestoreRsc();               /* give the scratchpad back to the game */
    MWSFSVR_CheckForceSvrBdr(ply);   /* if the player asked for it, run one decoding pass at once */
}

/* The start-up step of the movie file reader (MWSTM). It is empty: in this version of the library the reader needs
   no start-up work, but the library still calls its start-up steps by name. Out: 0 (done).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_0017A5E0.gcc.c func_0017A630 (the same bytes as this function, under the donor's name)
int MWSTM_Init(void) {
    return 0;
}

/* The one-time start-up of the movie file reader (MWSTM), called once when the movie library first starts up
   (mwsfd_scan3.c). It is empty: the reader needs no set-up here. Out: 0 (done); any other answer would make the movie
   library report error -101.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_0017A5E0.gcc.c func_0017A638 (the same bytes as this function, under the donor's name)
int MWSTM_InitStatic(void) {
    return 0;
}
