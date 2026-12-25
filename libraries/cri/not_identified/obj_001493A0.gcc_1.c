// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_001493A0.gcc_1.c */
/* CRI MPS (an empty start-up) and ADXRNA (the ADX renderer): the pan of a channel.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_001493A0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

void set_PS2RNA_channel_pan_clamped_minus_fifteen_to_fifteen_candidate(void *rna, int ch, int pan);

/* Does nothing: the start-up of MPSGET, the part of CRI's stream splitter that reads values out of the movie data; it
   has nothing to set up in this version. Runs once at start-up, from MPS_Init.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_001493A0.gcc.c func_001493A0 (the same bytes as this function, under the donor's name)
void MPSGET_Init() {
}

/* Sets how far left or right one channel of the sound output plays (its pan), by passing straight on to
   set_PS2RNA_channel_pan_clamped_minus_fifteen_to_fifteen_candidate. That long name is our worked-out guess (not proven
   yet) for the sound output's pan setter, which keeps the pan between -15 and 15. Runs when the game or the ADX player
   sets a sound's pan (ADXT_SetOutPan, adxt_set_outpan). In: `rna`, the output; `ch`, the channel; `pan`, -15 (left) to
   15 (right).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_001493A0.gcc.c func_001493A8 (the same bytes as this function, under the donor's name)
void ADXRNA_SetOutPan(void *rna, int ch, int pan) {
    set_PS2RNA_channel_pan_clamped_minus_fifteen_to_fifteen_candidate(rna, ch, pan);
}
