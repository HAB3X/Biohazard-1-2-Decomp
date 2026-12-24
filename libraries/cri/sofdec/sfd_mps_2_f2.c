// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sfd_mps_2_f2.c */
/* CRI Sofdec video part: ending it.
   From fzero-gx-decomp (CC0): src/rel/movie_module/sfd_mps.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define SFMPV_Finish func_0016BFD0

void MPV_Finish(void);

/* Shuts the picture decoder library down. Out: 0.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/sfd_mps.c fn_12_26684 (the same bytes as this function, under the donor's name)
int SFMPV_Finish(void) {
    MPV_Finish();
    return 0;
}
