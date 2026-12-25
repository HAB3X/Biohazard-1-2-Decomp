// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > func_00BF4F48_f2.c */
/* CRI Sofdec effects: the size of the output buffer, by pitch and height.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

void MWSFSFX_SetOutBufSize(MwsfdPly *ply, int width, int height, int unit_width);

/* Sets the size of the memory a movie's pictures are written to: `pitch`, the length of one line in bytes, and
   `height`, the number of lines. The 0 it passes on tells the converter the width is in bytes. No code in File 2
   calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00BF4F48.c func_00BF4F48 (the same bytes as this function, under the donor's name)
void mwPlyFxSetOutBufPitchHeight(MwsfdPly *ply, int pitch, int height) {
    MWSFSFX_SetOutBufSize(ply, pitch, height, 0);
}
