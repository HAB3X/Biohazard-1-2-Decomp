// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_0014CE50.gcc.c */
/* CRI ADX encoder (ADXSJE): the start of the loop.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_0014CE50.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define func_0014CE70 ADXSJE_SetLpStartOfst

/* Stores where a sound's loop starts, in bytes, at byte 116 of a record.
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_0014CE50.gcc.c func_0014CE70
void func_0014CE70(char *enc, int ofst) {
    *(int *)(enc + 116) = ofst;
}
