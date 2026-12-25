// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_0014E1D0.gcc.c */
/* CRI ADX file stream (ADXSTM): the read flag.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_0014E1D0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adxstm_ob.h" /* Outbreak's layout */

/* Says whether a read of a sound or movie file from the disc is under way. Runs while the game plays music, voices or a
   movie, when the player checks on its reading (ADXT_GetStatRead, ADXF_GetStatRead, MWSTM_GetStatRead). Out: 1 while it
   is.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_0014E1D0.gcc.c func_0014E318 (the same bytes as this function, under the donor's name)
int ADXSTM_GetReadFlg(AdxStmObj *stm) {
    return stm->rdflg;
}
