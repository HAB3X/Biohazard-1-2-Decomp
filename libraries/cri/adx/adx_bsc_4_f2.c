// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > adx_bsc_4_f2.c */
/* CRI ADX encoder: the encoding position.
   From fzero-gx-decomp (CC0): src/dol/adx/adx_bsc.c.
   Words used here: ADX is CRI's way of packing sound to about a quarter of its size.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

typedef struct AdxEnc {
    char pad0[0x30];
    int encpos;     /* 0x30 */
} AdxEnc;

/* Gives a sound packer's position, as set earlier. The same code as func_0012FA70.
   likely: ADXSJE_GetEncPos (medium: a fair guess, not proven; it stands right after ADXSJE_SetEncPos)
   No function in File 2 calls it by name, so the game never runs it.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/dol/adx/adx_bsc.c fn_800454DC (the same bytes as this function, under the donor's name)
int func_0012FA80(AdxEnc *enc) {
    return enc->encpos;
}
