// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sceInsockSetErrnoMode_f2.c */
/* main: Sony and C runtime library code (libinsck).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define D_00492CE0 sfxcnv_forcesplit
#define sceInsockSetErrnoMode func_0017CEE8

extern int D_00492CE0;

/* Sets the picture converter's "always handle the two half-images apart" switch. The name here is a guess from
   another library and does not fit; by its place in the program this is the movie library's SFX_SetForceSplit.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/libinsck/libinsck_2.c sceInsockSetErrnoMode
void sceInsockSetErrnoMode(int arg0) {
    D_00492CE0 = arg0;
}
