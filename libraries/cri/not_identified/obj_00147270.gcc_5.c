// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_00147270.gcc_5.c */
/* CRI colour conversion (CFT): CFT_Ycc420plnToA3V, empty in this version of the library.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_00147270.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

/* Would make a see-through (alpha) picture, with three levels of see-through, from a movie picture stored as "planes"
   (all the brightness values together, then the colour values), going by its name in CRI's full colour-conversion
   library (CFT). It is empty in this version of the library, so a call to it does nothing. Nothing in the game calls
   it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: MH1-SYM 0x001BDC48 (DMC3 src/lib/cri/adx/obj_00147270.gcc.c has the same empty body under its own name)
void CFT_Ycc420plnToA3V(void) {
}
