// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > func_00BF4F48_1_f2.c */
/* CRI Sofdec effects: the size of the output buffer, by width and height.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

void MWSFSFX_SetOutBufSize(MwsfdPly *ply, int width, int height, int unit_width);

/* Sets the size of the memory a movie's pictures are written to: `width`, the length of one line in bytes, and
   `height`, the number of lines. It passes 0 as the last value, which tells the converter the width is in bytes, not
   points (sfx_ob.h's unitWidth). It does the same as mwPlyFxSetOutBufPitchHeight. No code in File 2 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00BF4F48.c func_00BF4F48 (the same bytes as this function, under the donor's name)
void mwPlyFxSetOutBufSize(MwsfdPly *ply, int width, int height) {
    MWSFSFX_SetOutBufSize(ply, width, height, 0);
}
