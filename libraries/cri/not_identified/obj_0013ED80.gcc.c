// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_0013ED80.gcc.c */
/* CRI PS2RNA and SFX: reading back a rate, an offset and a volume.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_0013ED80.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

/* Gives the sampling rate (sound values a second, for example 44,100) set on a sound-output record (PS2RNA, the part of
   CRI's sound library that sends sound to the console's sound chip). Nothing in the game calls it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_0013ED80.gcc.c get_PS2RNA_sampling_frequency
int get_PS2RNA_sampling_frequency(char *rna) {
    return *(int *)(rna + 40);
}

/* Gives the Z offset set on a movie picture converter (SFX): the amount added to every depth (Z) value when the
   converter turns a movie picture into depth values for the graphics chip. It starts at 0 (sfx_InitHn); its unit is the
   graphics chip's depth value. Runs when the game's movie player asks for it (mwPlyFxGetOutZoffset).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_0013ED80.gcc.c func_0013ED88 (the same bytes as this function, under the donor's name)
int SFX_GetOutZoffset(char *sfx) {
    return *(int *)(sfx + 44);
}

/* Gives the volume set on a sound-output record (PS2RNA, the part of CRI's sound library that sends sound to the
   console's sound chip), from 0 (full volume) down to -999 (the quietest), the range ADXRNA_SetOutVol keeps it in.
   Nothing in the game calls it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/adx/obj_0013ED80.gcc.c get_PS2RNA_volume
int get_PS2RNA_volume(char *rna) {
    return *(int *)(rna + 48);
}
