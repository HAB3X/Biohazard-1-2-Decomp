// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_00147270.gcc_2.c */
/* CRI colour conversion (CFT): CFT_InitYcc420mbToArgb8888, empty in this version of the library.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_00147270.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

/* Going by its name, in CRI's full colour-conversion library (CFT) CFT_InitYcc420mbToArgb8888 gets ready to turn movie
   pictures stored as 16-by-16 squares (macroblocks, mb) into 32-bit colour dots (ARGB8888). It is empty in this version
   of the library, so a call to it does nothing. The name comes from Monster Hunter's symbol list (MH1), which has the
   same functions in the same order.
   Games: Both games.
   Versions: Japanese. */
// src: MH1-SYM 0x001BDC30 (DMC3 src/lib/cri/adx/obj_00147270.gcc.c has the same empty body under its own name)
void CFT_InitYcc420mbToArgb8888(void) {
}
