// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsflsc_0_mwPlyReleaseSeamless.c */
/* CRI Sofdec player: ending seamless playing.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsflsc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_mwsfd.h"

extern char D_00221F10[];

/* Ends end-to-end play: the movie stops when the present file is done. An invalid player is reported as an error.
   The game's movie code calls it straight after each mwPlyStartSeamless, so a queued movie plays its files once and
   then ends (the opening, ending, game-over, continue and message movies).
   Name: CRI's, from Capcom Fighting Evolution's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsflsc.c mwPlyReleaseSeamless
void mwPlyReleaseSeamless(MwsfdPly *ply) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221F10 /* "E1122635: mwPlyReleaseSeamless: handle is invalid." */);
        return;
    }
    mwPlyLinkStm(ply, 0);
}

