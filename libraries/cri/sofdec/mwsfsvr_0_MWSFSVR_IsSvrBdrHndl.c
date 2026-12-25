// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_MWSFSVR_IsSvrBdrHndl.c */
/* CRI Sofdec server: whether it is out of a player.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

extern char D_002221F0[];

int MWSFSVR_GetHnMwplySvrFlg(MwsfdPly *ply);

/* Says whether the decoding job is outside a player right now. Out: 1 when it is outside, 0 when it is inside; 0, with
   an error report, when `ply` is not a working movie player. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c MWSFSVR_IsSvrBdrHndl
int MWSFSVR_IsSvrBdrHndl(MwsfdPly *ply) {
    if (MWSFD_IsEnableHndl(ply) == 0) {
        MWSFSVM_Error(D_002221F0 /* "E2011101: MWSFSVR_IsSvrBdrHndl: handle is invalid." */);
        return 0;
    }
    return MWSFSVR_GetHnMwplySvrFlg(ply) != 1;
}
