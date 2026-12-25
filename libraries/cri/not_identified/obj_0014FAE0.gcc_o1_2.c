// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_0014FAE0.gcc_o1_2.c */
/* CRI ADX stream decoder (ADXSJD): its total number of samples.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_0014FAE0.gcc_o1.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adxsjd_ob.h" /* Outbreak's layout */

/* Gives how many sound values the whole ADX sound has, by asking the decoder's unpacker (ADXB_GetTotalNumSmpl). The ADX
   player uses it to work out a sound's length and how far it has played (ADXT_GetNumSmpl, ADXT_GetTime), and as a sound
   starts (adxsjd_decexec_start).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_0014FAE0.gcc_o1.c func_0014FC30 (the same bytes as this function, under the donor's name)
int ADXSJD_GetTotalNumSmpl(AdxSjdObj *sjd) {
    return ADXB_GetTotalNumSmpl(sjd->adxb);
}
