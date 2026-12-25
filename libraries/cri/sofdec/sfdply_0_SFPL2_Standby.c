// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_SFPL2_Standby.c */
/* CRI Sofdec handles: asking for the prepared state.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Notes that the standby state (decoder state 3: ready, waiting to start) is wanted; the decoder's rounds move the
   movie there. Out: always 0. SFD_Standby, SFD_Start and SFD_StartHeadAnaly call it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c SFPL2_Standby
int SFPL2_Standby(void *sfd) {
    SfdPly *h = sfd;
    h->reqStat = 3;
    return 0;
}
