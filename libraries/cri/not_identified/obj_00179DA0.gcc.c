// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_00179DA0.gcc.c */
/* CRI SFX: the field split switch.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_00179DA0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define func_0017A4E8 SFX_SetSplitField
#define func_0017A4F0 SFX_GetSplitField

/* Stores a switch at byte 100 of a picture-conversion worker's record: whether interlaced half-pictures are handled
   separately.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_00179DA0.gcc.c func_0017A4E8
void func_0017A4E8(char *sfx, int sw) {
    *(int *)(sfx + 100) = sw;
}

/* Gives the switch at byte 100 of a picture-conversion worker's record.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_00179DA0.gcc.c func_0017A4F0
int func_0017A4F0(char *sfx) {
    return *(int *)(sfx + 100);
}
