// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sfx_2_f2.c */
/* CRI Sofdec effects: the interlaced mark of a frame.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/sfx.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#include "cri/sfx_ob.h" /* Outbreak's layout */

int SUD_AnalyTypeInterlace(char *data, int size);

/* Says whether the present picture's extra data marks it as two woven half-images (odd and even lines taken a moment
   apart, as a TV shows them).
   Name: CRI's, from Monster Hunter's symbol list, which names File 1's copy. The movie player asks it for each picture
   while a movie plays (MWSFD_IsFrmInterlace).
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/cri/sfx.c SFX_GetExtFlag (the same bytes as this function, under the donor's name)
int SFX_GetTypeInterlace(SfxHn *hn) {
    /* Code note: both words are read from one place, as the original program does. */
    int *sud = hn->sud;
    return SUD_AnalyTypeInterlace((char *)sud[0], sud[1]);
}
