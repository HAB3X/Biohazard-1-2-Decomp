// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > not identified > obj_0014FAE0.gcc_o1_1_f1.c */
/* CRI ADX stream decoder: its block length.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_0014FAE0.gcc_o1.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */
#include "cri/adxsjd_ob.h" /* Outbreak's layout */

/* Gives the size in bytes of one block of the ADX sound a decoder is working on. ADX sound is stored as a row of small
   packed blocks of the same size; the decoder's unpacker (ADXB) knows that size from the sound's header. Nothing in the
   game calls it. In: `sjd`, the decoder. Out: the block's size in bytes.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 1 only.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_0014FAE0.gcc_o1.c func_0014FC30 (the same bytes as this function, under the donor's name)
int ADXSJD_GetBlkLen(AdxSjdObj *sjd) {
    return ADXB_GetBlkLen(sjd->adxb);
}
