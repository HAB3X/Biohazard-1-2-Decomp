// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_0014FAE0.gcc_o1.c */
/* CRI ADX stream decoder (ADXSJD): its samples per block.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_0014FAE0.gcc_o1.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adxsjd_ob.h" /* Outbreak's layout */

/* Gives how many sound values one block of the ADX sound holds (an ADX sound is packed in equal blocks), by asking the
   decoder's unpacker (ADXB_GetBlkSmpl). Runs as the ADX player starts a sound (adxt_stat_decinfo, adxt_stat_prep,
   adxsjd_decexec_start).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_0014FAE0.gcc_o1.c func_0014FC30 (the same bytes as this function, under the donor's name)
int ADXSJD_GetBlkSmpl(AdxSjdObj *sjd) {
    return ADXB_GetBlkSmpl(sjd->adxb);
}
