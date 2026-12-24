// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_0014FAE0.gcc_o1_2.c */
/* CRI ADX stream decoder (ADXSJD): its total number of samples.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_0014FAE0.gcc_o1.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adxsjd_ob.h" /* Outbreak's layout */

/* Gives a detail of the sound an ADX decoder is working on, by asking its unpacker through ADXB_GetTotalNumSmpl: in this
   copy, the sound values in one block.
   Games: Both games; File 1 also has its own copy in obj_0014FAE0.gcc_o1_1_f1.c.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_0014FAE0.gcc_o1.c func_0014FC30 (the same bytes as this function, under the donor's name)
int ADXSJD_GetTotalNumSmpl(AdxSjdObj *sjd) {
    return ADXB_GetTotalNumSmpl(sjd->adxb);
}
