// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_001493A0.gcc.c */
/* CRI ADXRNA (the ADX renderer): the output balance and volume.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_001493A0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

void set_PS2RNA_volume_clamped(void *rna, int vol);

/* Does nothing: this version of the sound output has no left-right balance to set. The ADX player calls it when the
   game sets a sound's balance (ADXT_SetOutBalance).
   Name: from Digimon World 4's decomp (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_001493A0.gcc.c func_001493A0 (the same bytes as this function, under the donor's name)
void ADXRNA_SetOutBalance() {
}

/* Sets the sound output's volume, by passing straight on to set_PS2RNA_volume_clamped. Runs when the game sets the
   volume of its music and voices (ADXT_SetOutVol, from the options), and as a sound starts (adxt_stat_decinfo). In:
   `rna`, the output; `vol`, the volume: 0 is full volume, down to -999, the quietest (set_PS2RNA_volume_clamped keeps
   it in that range).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_001493A0.gcc.c func_001493A8 (the same bytes as this function, under the donor's name)
void ADXRNA_SetOutVol(void *rna, int vol) {
    set_PS2RNA_volume_clamped(rna, vol);
}
