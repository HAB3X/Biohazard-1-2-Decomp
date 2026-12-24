// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_0017A5E0.gcc.c */
/* CRI Sofdec player (MWSFD): stopping the decode server at a safe point; MWSTM: start-up.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_0017A5E0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define SFX_CnvFrmARGB8888 MWSFD_SetReqSvrBdrHn
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

int MWSFSVR_CheckForceSvrBdr(MwsfdPly *ply);
void SFX_CnvFrmARGB8888(MwsfdPly *ply, int sw);

/* Waits until the library's background round is not working on a movie player, so that the caller can safely change
   it. In: `ply`, the player.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_0017A5E0.gcc.c func_0017A5E0 (the same bytes as this function, under the donor's name)
void mwlSfdSleepDecSvr(MwsfdPly *ply) {
    mwPlySaveRsc();
    SFX_CnvFrmARGB8888(ply, 1);
    MWSFSVM_GotoIdleBorder();
    SFX_CnvFrmARGB8888(ply, 0);
    mwPlyRestoreRsc();
    MWSFSVR_CheckForceSvrBdr(ply);
}

/* Does nothing. Out: 0.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_0017A5E0.gcc.c func_0017A630 (the same bytes as this function, under the donor's name)
int MWSTM_Init(void) {
    return 0;
}

/* Does nothing. Out: 0.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_0017A5E0.gcc.c func_0017A638 (the same bytes as this function, under the donor's name)
int MWSTM_InitStatic(void) {
    return 0;
}
