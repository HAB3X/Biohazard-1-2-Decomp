// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_00147270.gcc.c */
/* CRI colour conversion (CFT): CFT_Ycc420plnToYcc422pix2, empty in this version of the library.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_00147270.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

/* Would turn a movie picture from one colour layout into another, going by its name in CRI's full colour-conversion
   library (CFT): from "planes" (Ycc420pln: all the brightness values stored together, then the colour values, one
   colour value for each square of four dots) into dots stored in pairs that share one colour value (Ycc422). It is
   empty in this version of the library, so a call to it does nothing: the movie's picture converter calls it
   (sfxcnv_CallYcc420plnToYuv422) when no colour table is given, and nothing changes.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: MH1-SYM 0x001BDC20 (DMC3 src/lib/cri/adx/obj_00147270.gcc.c has the same empty body under its own name)
void CFT_Ycc420plnToYcc422pix2(void) {
}
