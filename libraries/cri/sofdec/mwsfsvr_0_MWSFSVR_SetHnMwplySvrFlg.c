// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_MWSFSVR_SetHnMwplySvrFlg.c */
/* CRI Sofdec server: setting the word that shows it in a player's Sofdec step.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/mwply_ob.h" /* Outbreak's layout */

/* Marks whether the decoding job is inside the decoder's part of a player's round: 1 on the way in, 0 on the way out.
   mwsfd_ExecSvrHndl sets it around the decoder's part; mwPlyCreateSofdec clears it for a new player. Digimon World 4's
   decomp has the same bytes under the name MWSFSVR_SetHnMwplySvrFlg (its player record keeps a different value at this
   place).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c MWSFSVR_SetHnMwplySvrFlg (the same bytes as this function, under the donor's name)
void MWSFSVR_SetHnSfdSvrFlg(MwsfdPly *ply, int sw) {
    ply->inSfdExec = sw;
}
