// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_00179DA0.gcc.c */
/* CRI SFX: the field split switch.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_00179DA0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

/* Stores a switch at byte 100 of a picture-conversion worker's record: whether interlaced half-pictures are handled
   separately.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_00179DA0.gcc.c func_0017A4E8 (the same bytes as this function, under the donor's name)
void SFX_SetSplitField(char *sfx, int sw) {
    *(int *)(sfx + 100) = sw;
}

/* Gives the switch at byte 100 of a picture-conversion worker's record.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_00179DA0.gcc.c func_0017A4F0 (the same bytes as this function, under the donor's name)
int SFX_GetSplitField(char *sfx) {
    return *(int *)(sfx + 100);
}
