// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwplyprm_scan.c */
/* CRI Sofdec player: the volume and two shortcuts of the decoder.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwplyprm.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

/* Sets the picture decoder's quicker, rougher way of doing half-point movement (picture-decoder setting 3).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c mwPlySetFastHalfpel
void mwPlySetFastHalfpel(MwsfdPly *ply, int value) {
    SFD_SetMpvCond(ply->sfd, 3, value);
}

extern char D_00221338[];

/* Sets the volume of a movie's sound. An invalid player is reported as an error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c mwSfdSetOutVol
void mwSfdSetOutVol(MwsfdPly *ply, int vol) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_00221338 /* "E1122605 mwSfdSetOutVol: handle is invalid." */);
        return;
    }
    MWSFRNA_SetOutVol(ply, vol);
}

/* With 1, only the stand-alone pictures of a movie are decoded; the in-between ones are skipped.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwplyprm.c mwPlySetIpicOnly
void mwPlySetIpicOnly(MwsfdPly *ply, int on) {
    void *sfd = ply->sfd;

    if (on == 1) {
        SFD_SetMpvCond(sfd, 4, 1);
        return;
    }
    SFD_SetMpvCond(sfd, 4, 0);
}
