// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfmps_scan7.c */
/* CRI Sofdec stream splitter: switching off the audio or video a movie does not have.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfmps.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Switches off sound or pictures that none of the file's own headers announce, once the other of the two is ready:
   sound is switched off when stage 6, the picture output, is ready; pictures when stage 7, the sound output, is.
   Runs over and over while a movie gets ready (sfmps_ProcPrep).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfmps.c sfmps_AdjustAvPlay
void sfmps_AdjustAvPlay(SfdPly *hn) {
    SfdMpsPrm *prm = hn->trn[1].hn.mps;

    if (SFSET_GetCond(hn, SFD_COND_AUDIO) == 1 && prm->audioBound == 0 && SFTRN_GetPrepFlg(hn, 6) != 0) {
        SFSET_SetCond(hn, SFD_COND_AUDIO, 0);
    }
    if (SFSET_GetCond(hn, SFD_COND_VIDEO) == 1 && prm->videoBound == 0 && SFTRN_GetPrepFlg(hn, 7) != 0) {
        SFSET_SetCond(hn, SFD_COND_VIDEO, 0);
    }
}
