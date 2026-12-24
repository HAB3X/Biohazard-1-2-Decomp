// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_MWSFSVR_GetHnMwplySvrFlg.c */
/* CRI Sofdec server: the word that shows it in a player's Sofdec step.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/mwply_ob.h" /* Outbreak's layout */

/* Says whether the decoding job is inside the decoder's part of a player's round right now.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c MWSFSVR_GetHnMwplySvrFlg (the same bytes as this function, under the donor's name)
int MWSFSVR_GetHnSfdSvrFlg(MwsfdPly *ply) {
    return ply->inSfdExec;
}
