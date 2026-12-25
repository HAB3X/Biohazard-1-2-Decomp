// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_1_scan.c */
/* CRI Sofdec handles: checking the creation parameters.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Checks the settings for a new movie decoder: there must be memory for its data areas (the blocks that hold the movie
   on its way through), and the working memory must hold the decoder's record plus 32 bytes. The record must start on a
   32-byte boundary (an address that divides by 32), and the 32 spare bytes leave room to move it there. Out: 0 when
   fine, -1 when not.
   Runs when the game sets up a movie player, before a movie starts (from SFD_Create).
   Name: CRI's, from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c sfply_ChkCrePara
int sfply_ChkCrePara(SfdCrePrm *prm) {
    if (prm->bufWork == 0) {
        return -1;
    }
    if (prm->workSize < sizeof(SfdPly) + 32) {      /* 32 bytes spare, to move the record to a 32-byte boundary */
        return -1;
    }
    return 0;
}
