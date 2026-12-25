// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsflsc_scan.c */
/* CRI Sofdec player: the switch for linked streams.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsflsc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

extern char D_00222038[];
extern char D_00222068[];

/* Switches end-to-end joining on or off: with it on, the decoder treats the next file's data as carrying straight on
   from the present one. Switching off after it was on is noted, so the player knows the present file is the last. An
   invalid player is reported as an error. mwPlyStartSeamless switches it on when a movie starts; mwPlyReleaseSeamless
   and mwSfdStop switch it off.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsflsc.c mwPlyLinkStm
void mwPlyLinkStm(void *hn, int sw) {
    /* match: the player is given its type only after the check; only so do the bytes match. */
    MwsfdPly *ply;
    void *sfd;

    if (MWSFD_IsEnableHndl(hn) == 0) {
        MWSFSVM_Error(D_00222038 /* "E1122642: mwPlyLinkStm: handle is invalid." */);
        return;
    }
    ply = hn;
    sfd = ply->sfd;
    if (ply->linkReq == 1 && sw == 0) {
        ply->linkPrev = 1;
    }
    if (ply->linkReq == 0 && sw == 1 && SFD_SetConcatPlay(sfd) != 0) {
        MWSFSVM_Error(D_00222068 /* "E99072101 mwPlyLinkStm: can't link stream" */);
    }
    ply->linkReq = sw;
}
