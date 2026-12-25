// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_sfply_IsAnyoneTerm.c */
/* CRI Sofdec handles: whether a part has ended.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/sfdply_ob.h" /* Outbreak's layout */

/* Says whether any output that is being played (stage 6 pictures, stage 7 sound), or any of the 8 data areas, has
   reached its end. Out: 1 when one has, else 0. sfply_IsBpaOn and sfply_IsBpaOff ask it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c sfply_IsAnyoneTerm
int sfply_IsAnyoneTerm(SfdPly *h) {
    int result;
    unsigned int ch;
    if (SFSET_GetCond(h, SFD_COND_VIDEO) != 0 && SFTRN_GetTermFlg(h, 6) != 0) {
        return 1;
    }
    if (SFSET_GetCond(h, SFD_COND_AUDIO) != 0 && SFTRN_GetTermFlg(h, 7) != 0) {
        return 1;
    }
    for (ch = 0; ch < 8; ch++) {
        result = SFBUF_GetTermFlg(h, ch);
        if (result != 0) {
            return 1;
        }
    }
    return result;
}
