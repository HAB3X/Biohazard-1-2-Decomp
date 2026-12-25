// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > adx_bsc_3_f2.c */
/* CRI PS2RNA sound output: the volume.
   From fzero-gx-decomp (CC0): src/dol/adx/adx_bsc.c.
   Words used here: ADX is CRI's way of packing sound to about a quarter of its size.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

typedef struct Ps2Rna {
    char pad0[0x30];
    int outvol;     /* 0x30 */
} Ps2Rna;

/* Gives a sound output's volume.
   No function in File 2 calls it by name, so the game never runs it.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/dol/adx/adx_bsc.c fn_800454DC (the same bytes as this function, under the donor's name)
int func_0013EDA8(Ps2Rna *rna) {
    return rna->outvol;
}
