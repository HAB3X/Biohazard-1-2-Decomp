// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_0013F7B0.gcc.c */
/* CRI ADXAMP (the peak level of decoded sound): the length and the period of a measured frame.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_0013F7B0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define func_0013F858 ADXAMP_GetFrmLen
#define func_0013F860 ADXAMP_SetFrmPrd
#define func_0013F868 ADXAMP_GetFrmPrd

/* Gives the decimal number at byte 36 of a record: likely: the length of a measured frame in seconds.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_0013F7B0.gcc.c func_0013F858
float func_0013F858(char *amp) {
    return *(float *)(amp + 36);
}

/* Stores the time between frames in a record.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_0013F7B0.gcc.c func_0013F860
void func_0013F860(char *amp, float frmprd) {
    *(float *)(amp + 40) = frmprd;
}

/* Gives the time between frames held in a record.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_0013F7B0.gcc.c func_0013F868
float func_0013F868(char *amp) {
    return *(float *)(amp + 40);
}
