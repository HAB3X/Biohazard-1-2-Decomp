// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_1_scan.c */
/* CRI Sofdec handles: checking the creation parameters.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Checks the settings for a new decoder: there must be memory for the data areas, and enough working memory for the
   decoder record. Out: 0 when fine, -1 when not.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c sfply_ChkCrePara
int sfply_ChkCrePara(SfdCrePrm *prm) {
    if (prm->bufWork == 0) {
        return -1;
    }
    if (prm->workSize < sizeof(SfdPly) + 32) {      /* 32 for the alignment */
        return -1;
    }
    return 0;
}
