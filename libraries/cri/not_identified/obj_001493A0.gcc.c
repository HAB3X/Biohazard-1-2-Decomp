// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_001493A0.gcc.c */
/* CRI ADXRNA (the ADX renderer): the output balance and volume.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_001493A0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define func_001493A0 ADXRNA_SetOutBalance
#define func_001493A8 ADXRNA_SetOutVol
#define func_0015D820 set_PS2RNA_volume_clamped

void func_0015D820(void *rna, int vol);

/* Does nothing: this version of the sound output has no left-right balance to set.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_001493A0.gcc.c func_001493A0
void func_001493A0() {
}

/* Sets the sound output's volume, by passing straight on to func_0015D820. In: `rna`, the output; `vol`.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_001493A0.gcc.c func_001493A8
void func_001493A8(void *rna, int vol) {
    func_0015D820(rna, vol);
}
