// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > not identified > obj_00147270.gcc_1.c */
/* CRI colour conversion (CFT): CFT_Ycc420plnToY84C44, empty in this version of the library.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/adx/obj_00147270.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

/* Going by its name, in CRI's full colour-conversion library (CFT) CFT_Ycc420plnToY84C44 turns a movie picture stored
   as planes (Ycc420pln) into 8-bit brightness and 4-bit colour values (Y84C44). It is empty in this version of the
   library, so a call to it does nothing: sfxcnv_CnvOpeqYcc420plnToY84C44 calls it, and nothing changes. The name comes
   from Monster Hunter's symbol list (MH1), which has the same functions in the same order.
   Games: Both games.
   Versions: Japanese. */
// src: MH1-SYM 0x001BDC28 (DMC3 src/lib/cri/adx/obj_00147270.gcc.c has the same empty body under its own name)
void CFT_Ycc420plnToY84C44(void) {
}
