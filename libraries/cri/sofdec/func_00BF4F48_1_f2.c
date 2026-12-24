// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > func_00BF4F48_1_f2.c */
/* CRI Sofdec effects: the size of the output buffer, by width and height.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define mwPlyFxSetOutBufSize func_00161318
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

void MWSFSFX_SetOutBufSize(MwsfdPly *ply, int width, int height, int unit_width);

/* Sets the size of the memory a movie's pictures are written to, by width and height in points.
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00BF4F48.c func_00BF4F48 (the same bytes as this function, under the donor's name)
void mwPlyFxSetOutBufSize(MwsfdPly *ply, int width, int height) {
    MWSFSFX_SetOutBufSize(ply, width, height, 0);
}
