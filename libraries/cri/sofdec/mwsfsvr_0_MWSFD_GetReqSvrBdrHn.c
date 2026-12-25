// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_MWSFD_GetReqSvrBdrHn.c */
/* CRI Sofdec server: the words of a player that keep the server out of it and show it inside.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/mwply_ob.h" /* Outbreak's layout */

/* Says whether the decoding job is inside a player's round right now: 1 when it is. MWSFSVR_IsSvrBdrHndl and
   mwPlyExecSvrHndl call it. Digimon World 4's decomp has the same bytes under the name MWSFD_GetReqSvrBdrHn, because
   its player record keeps a different value at this place; here the value is the one MWSFSVR_SetHnMwplySvrFlg sets, so
   the name pairs with that.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c MWSFD_GetReqSvrBdrHn (the same bytes as this function, under the donor's name)
int MWSFSVR_GetHnMwplySvrFlg(MwsfdPly *ply) {
    return ply->svrBusy;
}

/* Marks whether the decoding job is inside a player's round: 1 on the way in, 0 on the way out. mwsfd_ExecSvrHndl sets
   it around each round; mwPlyCreateSofdec clears it for a new player.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c MWSFSVR_SetHnMwplySvrFlg
void MWSFSVR_SetHnMwplySvrFlg(MwsfdPly *ply, int sw) {
    ply->svrBusy = sw;
}

/* Says whether the decoding job has been asked to stay out of a player (the value MWSFD_SetReqSvrBdrHn sets): 1 when it
   has. No code in either game calls it.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
int MWSFD_GetReqSvrBdrHn(MwsfdPly *ply) {
    return ply->waitingSvr;
}
