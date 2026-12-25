// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_SFD_ExecServer.c */
/* CRI Sofdec handles: the server step of all.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

extern SfdPly *sfply_handles[8];

void sfply_ExecOne(SfdPly *h);

/* Does one round of work for every decoder in use (all 8 places), then works out the library's overall state
   (SFPLY_DecideSvrStat). No code in either game calls it: the movie player runs each decoder's round itself
   (mwsfd_ExecSvrHndl).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c SFD_ExecServer
void SFD_ExecServer(void) {
    SfdPly **slot = sfply_handles;
    int i;
    for (i = 0; i < 8; i++) {
        SfdPly *h = *slot++;
        if (h != 0) {
            sfply_ExecOne(h);
        }
    }
    SFPLY_DecideSvrStat();
}
