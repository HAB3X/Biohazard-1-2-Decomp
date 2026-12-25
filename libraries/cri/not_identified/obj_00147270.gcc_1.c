// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_00147270.gcc_1.c */
/* CRI colour conversion (CFT): CFT_Ycc420plnToY84C44, empty in this version of the library.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_00147270.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

/* Would turn a movie picture stored as "planes" (Ycc420pln: all the brightness values together, then the colour values)
   into the Y84C44 layout, going by its name in CRI's full colour-conversion library (CFT): brightness kept as a whole
   byte (8 binary digits) and colour as half a byte (4 digits). It is empty in this version of the library, so a call to
   it does nothing: the movie's picture converter calls it (sfxcnv_CnvOpeqYcc420plnToY84C44), and nothing changes.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: MH1-SYM 0x001BDC28 (DMC3 src/lib/cri/adx/obj_00147270.gcc.c has the same empty body under its own name)
void CFT_Ycc420plnToY84C44(void) {
}
