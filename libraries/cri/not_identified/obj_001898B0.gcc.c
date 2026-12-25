// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_001898B0.gcc.c */
/* CRI Sofdec on the PS2 (SFMPVP): the size of Sony's MPEG handle.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_001898B0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

/* Gives the size of Sony's movie-decoder record (sceMpeg, the console's own picture-decoding library): 72 bytes.
   Nothing in the game calls it.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DMC3 src/lib/cri/misc/obj_001898B0.gcc.c func_001898B0 (the same bytes as this function, under the donor's name)
int SFMPVP_GetSizeSceMpegHn() {
    return 72;
}
