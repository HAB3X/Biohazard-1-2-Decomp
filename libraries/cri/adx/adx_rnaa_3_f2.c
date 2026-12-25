// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > adx > adx_rnaa_3_f2.c */
/* CRI ADX sound output: the bits per sample, and a call with nothing behind it on the PS2.
   From fzero-gx-decomp (CC0): src/dol/adx/adx_rnaa.c.
   Words used here: ADX is CRI's way of packing sound to about a quarter of its size; a sound value (a sample) is one
   measurement of the sound wave (tens of thousands make a second).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

typedef struct Ps2Rna Ps2Rna;

void func_0012C5A8(void);
void PS2RNA_SetBitPerSmpl(Ps2Rna *rna, int bps);

/* Calls func_0012C5A8 (a function with no name yet), which does nothing.
   No function in File 2 calls it by name, so the game never runs it.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/dol/adx/adx_rnaa.c fn_8004ED3C (the same bytes as this function, under the donor's name)
void func_00132C70(void) {
    func_0012C5A8();
}

/* Passes on to this console's sound output how many bits (on-off values) make each sound value. A sound player
   runs it when a sound starts (adxt_stat_decinfo).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/dol/adx/adx_rnaa.c fn_8004ED84 (the same bytes as this function, under the donor's name)
void ADXRNA_SetBitPerSmpl(Ps2Rna *rna, int bps) {
    PS2RNA_SetBitPerSmpl(rna, bps);
}
