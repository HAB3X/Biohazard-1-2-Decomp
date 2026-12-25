// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_MWSFSVR_GetHnMwplySvrFlg.c */
/* CRI Sofdec server: the word that shows it in a player's Sofdec step.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/mwply_ob.h" /* Outbreak's layout */

/* Says whether the decoding job is inside the decoder's part of a player's round right now: 1 when it is. No code in
   either game calls it. Digimon World 4's decomp has the same bytes under the name MWSFSVR_GetHnMwplySvrFlg, because
   its player record keeps a different value at this place; here the value is the one set around the decoder's part
   (SFD_ExecOne), so the name says "Sfd".
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c MWSFSVR_GetHnMwplySvrFlg (the same bytes as this function, under the donor's name)
int MWSFSVR_GetHnSfdSvrFlg(MwsfdPly *ply) {
    return ply->inSfdExec;
}
