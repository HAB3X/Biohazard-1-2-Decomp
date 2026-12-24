// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > sfdply_0_SFPLY_GetResetFlg.c */
/* CRI Sofdec handles: whether one is being reset.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfdply.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

extern int sfply_reset_flg;

/* Says whether a decoder is being rebuilt for its next movie right now.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/sfdply.c SFPLY_GetResetFlg
int SFPLY_GetResetFlg(void) {
    return sfply_reset_flg;
}
