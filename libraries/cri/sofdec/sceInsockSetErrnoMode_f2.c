// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sceInsockSetErrnoMode_f2.c */
/* main: Sony and C runtime library code (libinsck).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define sceInsockSetErrnoMode func_0017CEE8

extern int sfxcnv_forcesplit;

/* Sets the picture converter's "always split" switch to `arg0`: with it at 1, the converter always handles a movie
   picture's two fields apart (a TV draws each picture as two half-pictures, the odd lines and then the even lines).
   File 1's copy of this job is SFX_SetForceSplit; the name here is a label copied from Sony's network library, whose
   function has the same bytes, and does not fit. No code in File 2 calls it.
   Name: from Syphon Filter's decomp, a label for an unrelated function with the same bytes (CRI's name for this job is
   SFX_SetForceSplit).
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/libinsck/libinsck_2.c sceInsockSetErrnoMode
void sceInsockSetErrnoMode(int arg0) {
    sfxcnv_forcesplit = arg0;
}
