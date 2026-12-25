// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_0014CE50.gcc.c */
/* CRI ADX encoder (ADXSJE): the start of the loop.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/sdk/obj_0014CE50.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

/* Stores where a sound's loop starts, in bytes, 116 bytes into a record of ADXSJE, the ADX encoder (the part that packs
   sound into ADX). The game only plays sound and never packs any, so nothing in the game calls it.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/sdk/obj_0014CE50.gcc.c func_0014CE70 (the same bytes as this function, under the donor's name)
void ADXSJE_SetLpStartOfst(char *enc, int ofst) {
    *(int *)(enc + 116) = ofst;
}
