// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > func_00BF4F48_f2.c */
/* CRI Sofdec effects: the size of the output buffer, by pitch and height.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define mwPlyFxSetOutBufPitchHeight func_00161280
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

void MWSFSFX_SetOutBufSize(MwsfdPly *ply, int width, int height, int unit_width);

/* Sets the size of the memory a movie's pictures are written to, by the length of one line in memory and the height.
   Games: File 2 only.
   Versions: Japanese. */
// src: PES6 src/overlays/https/func_00BF4F48.c func_00BF4F48 (the same bytes as this function, under the donor's name)
void mwPlyFxSetOutBufPitchHeight(MwsfdPly *ply, int pitch, int height) {
    MWSFSFX_SetOutBufSize(ply, pitch, height, 0);
}
