// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sceInsockSetErrnoMode_f2.c */
/* CRI SFX, a movie's picture converter: the "always split" switch.
   The words these comments use are explained in libraries/README.md. */

extern int sfxcnv_forcesplit;

/* Sets the picture converter's "always split" switch: with it at 1, the converter always handles a movie picture's two
   fields apart (a TV draws each picture as two half-pictures, the odd lines and then the even lines). No code in File 2
   calls it.
   Name: CRI's, from File 1's copy of the same code; Syphon Filter's decomp has the same bytes under the name of one of
   Sony's network functions, sceInsockSetErrnoMode. */
// src: SYPHON src/lib/libinsck/libinsck_2.c sceInsockSetErrnoMode
void SFX_SetForceSplit(int sw) {
    sfxcnv_forcesplit = sw;
}
