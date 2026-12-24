// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_001493A0.gcc_1.c */
/* CRI MPS (an empty start-up) and ADXRNA (the ADX renderer): the pan of a channel.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_001493A0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

void set_PS2RNA_channel_pan_clamped_minus_fifteen_to_fifteen_candidate(void *rna, int ch, int pan);

/* Does nothing: this version of the sound output has no left-right balance to set.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_001493A0.gcc.c func_001493A0 (the same bytes as this function, under the donor's name)
void MPSGET_Init() {
}

/* Sets the sound output's volume, by passing straight on to set_PS2RNA_channel_pan_clamped_minus_fifteen_to_fifteen_candidate. In: `rna`, the output; `vol`.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_001493A0.gcc.c func_001493A8 (the same bytes as this function, under the donor's name)
void ADXRNA_SetOutPan(void *rna, int ch, int pan) {
    set_PS2RNA_channel_pan_clamped_minus_fifteen_to_fifteen_candidate(rna, ch, pan);
}
