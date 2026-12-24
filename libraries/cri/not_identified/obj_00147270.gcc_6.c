// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_00147270.gcc_6.c */
/* CRI colour conversion (CFT): CFT_Ycc420plnToA256V, empty in this version of the library.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_00147270.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

/* Going by its name, in CRI's full colour-conversion library (CFT) CFT_Ycc420plnToA256V makes a see-through (alpha)
   picture, in 256 levels, from a movie picture stored as planes. It is empty in this version of the library, so a call
   to it does nothing: sfxcnv_CnvAlphFulYcc420plnToArgb8888 calls it when no colour table is given, and nothing changes.
   The name comes from Monster Hunter's symbol list (MH1), which has the same functions in the same order.
   Games: Both games.
   Versions: Japanese. */
// src: MH1-SYM 0x001BDC50 (DMC3 src/lib/cri/adx/obj_00147270.gcc.c has the same empty body under its own name)
void CFT_Ycc420plnToA256V(void) {
}
