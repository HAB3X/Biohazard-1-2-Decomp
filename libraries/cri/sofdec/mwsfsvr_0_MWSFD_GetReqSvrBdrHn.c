// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_MWSFD_GetReqSvrBdrHn.c */
/* CRI Sofdec server: the words of a player that keep the server out of it and show it inside.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/mwply_ob.h" /* Outbreak's layout */

/* Says whether the decoding job is inside a player's round right now.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c MWSFD_GetReqSvrBdrHn (the same bytes as this function, under the donor's name)
int MWSFSVR_GetHnMwplySvrFlg(MwsfdPly *ply) {
    return ply->svrBusy;
}

/* Marks whether the decoding job is inside a player's round.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c MWSFSVR_SetHnMwplySvrFlg
void MWSFSVR_SetHnMwplySvrFlg(MwsfdPly *ply, int sw) {
    ply->svrBusy = sw;
}

/* Says whether the decoding job has been asked to stay out of a player.
   Games: Both games.
   Versions: Japanese. */
int MWSFD_GetReqSvrBdrHn(MwsfdPly *ply) {
    return ply->waitingSvr;
}
