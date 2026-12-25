// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > adx_sjd_f2.c */
/* CRI ADX stream decoder: the bits per sample of the data.
   From fzero-gx-decomp (CC0): src/dol/adx/adx_sjd.c.
   Words used here: ADX is CRI's way of packing sound to about a quarter of its size; a sound value (a sample) is one
   measurement of the sound wave (tens of thousands make a second); the decoder (unpacker) turns packed sound data back
   into sound values.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#include "cri/adxsjd_ob.h" /* Outbreak's layout */

int ADXB_GetFmtBps(AdxbObj *adxb);

/* Gives how many bits (on-off values) each sound value takes in the packed data a decoder reads. ADXT_GetFmtBps asks
   it.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/dol/adx/adx_sjd.c fn_80041434 (the same bytes as this function, under the donor's name)
int ADXSJD_GetFmtBps(AdxSjdObj *sjd) {
    return ADXB_GetFmtBps(sjd->adxb);
}

/* Does nothing.
   No function in File 2 calls it by name, so the game never runs it.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/dol/adx/adx_sjd.c fn_8004216C (the same bytes as this function, under the donor's name)
void func_00132CD0(void) {
}
