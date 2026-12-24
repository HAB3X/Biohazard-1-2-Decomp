// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_0014AAA0.gcc_1.c */
/* CRI ADX stream decoder (ADXSJD): going back to a saved state.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_0014AAA0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adxsjd_ob.h" /* Outbreak's layout */

/* Saves the state of an ADX decoder's unpacker.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_0014AAA0.gcc.c func_0014AC28 (the same bytes as this function, under the donor's name)
void ADXSJD_RestoreSnapshot(AdxSjdObj *sjd) {
    ADXB_RestoreSnapshot(sjd->adxb);
}
