// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > mwsfdsfx_f2.c */
/* CRI Sofdec effects: the Z clipping range.
   From fzero-gx-decomp (CC0): src/rel/movie_module/mwsfdsfx.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */

void SFX_SetZclip(void *sfx, float z_near, float z_far);

/* Sets the nearest and farthest depth a depth movie's values are kept within (a depth movie stores how far away each
   point is; the two depths are in the depth movie's own units). No code in File 2 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/mwsfdsfx.c fn_12_35138 (the same bytes as this function, under the donor's name)
void mwPlyFxSetZclip(MwsfdPly *ply, float z_near, float z_far) {
    SFX_SetZclip(ply->sfx, z_near, z_far);
}
