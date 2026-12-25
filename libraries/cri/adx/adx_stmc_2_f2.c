// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > adx_stmc_2_f2.c */
/* CRI ADX file streams: an empty function between ADXSTM_Init and ADXSTM_Finish.
   From fzero-gx-decomp (CC0): src/dol/adx/adx_stmc.c.
   Words used here: ADX is CRI's way of packing sound to about a quarter of its size.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

/* Does nothing.
   likely: ADXSTM_Reset (medium: a fair guess, not proven; the function between ADXSTM_Init and
   ADXSTM_Finish in DW4's adxstm.h)
   No function in File 2 calls it by name, so the game never runs it.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/dol/adx/adx_stmc.c fn_8004B79C (the same bytes as this function, under the donor's name)
void func_0012FDB8(void) {
}
