// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_0013F7B0.gcc.c */
/* CRI ADXAMP (the peak level of decoded sound): the length and the period of a measured frame.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_0013F7B0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

/* Gives the decimal number at byte 36 of a record: likely: the length of a measured frame in seconds.
   Name: from a Capcom game's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_0013F7B0.gcc.c func_0013F858 (the same bytes as this function, under the donor's name)
float ADXAMP_GetFrmLen(char *amp) {
    return *(float *)(amp + 36);
}

/* Stores the time between frames in a record.
   Name: from a Capcom game's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_0013F7B0.gcc.c func_0013F860 (the same bytes as this function, under the donor's name)
void ADXAMP_SetFrmPrd(char *amp, float frmprd) {
    *(float *)(amp + 40) = frmprd;
}

/* Gives the time between frames held in a record.
   Name: from a Capcom game's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_0013F7B0.gcc.c func_0013F868 (the same bytes as this function, under the donor's name)
float ADXAMP_GetFrmPrd(char *amp) {
    return *(float *)(amp + 40);
}
