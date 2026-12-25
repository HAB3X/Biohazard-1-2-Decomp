// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_SFD_IsSvrDone.c */
/* CRI Sofdec handles: whether the server has nothing to do.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

extern SfdPly *sfply_handles[8];

/* Says whether there is nothing for the round to do for any of the 8 decoder places. Out: 1 when all are idle.
   MWSFSVR_DecodeServer asks it at the end of each round, to say whether more work is waiting.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c SFD_IsSvrWait
int SFD_IsSvrWait(void) {
    SfdPly **slot = sfply_handles;
    int i;
    for (i = 0; i < 8; i++) {
        SfdPly *h = *slot++;
        if (h != 0 && SFD_IsHnSvrWait(h) == 0) {
            return 0;
        }
    }
    return 1;
}
