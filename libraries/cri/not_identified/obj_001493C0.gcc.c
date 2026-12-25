// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_001493C0.gcc.c */
/* CRI ADXRNA (the ADX renderer): the transfer switch.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_001493C0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

void PS2RNA_SetTransSw(void *rna, int sw);

/* Switches the sending of sound values to the second processor on or off, by passing straight on to PS2RNA_SetTransSw.
   (The PlayStation 2's second processor, the IOP, runs the sound chip; the sound output sends it the unpacked sound.)
   Runs as the ADX player starts, ends or stops a sound (adxt_stat_decinfo, adxt_stat_decend, ADXT_StopWithoutLsc), so
   music and voices start and stop sounding.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_001493C0.gcc.c func_001493F8 (the same bytes as this function, under the donor's name)
void ADXRNA_SetTransSw(void *rna, int sw) {
    PS2RNA_SetTransSw(rna, sw);
}
