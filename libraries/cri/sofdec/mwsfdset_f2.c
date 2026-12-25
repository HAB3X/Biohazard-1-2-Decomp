// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > mwsfdset_f2.c */
/* CRI Sofdec player: reading a condition.
   From fzero-gx-decomp (CC0): src/rel/movie_module/mwsfdset.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#include "cri/cri_mwsfd_ob.h" /* Outbreak's layout */
#include "cri/sfd_ob.h" /* Outbreak's layout */

/* Reads one numbered setting of a movie player's decoder into `out`; with no player (0), the library-wide default.
   No code in File 2 calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/mwsfdset.c fn_12_3A3CC (the same bytes as this function, under the donor's name)
void MWSFD_GetCond(MwsfdPly *ply, int param, int *out) {
    SFD_GetCond(ply != 0 ? ply->sfd : 0, param, out);
}
