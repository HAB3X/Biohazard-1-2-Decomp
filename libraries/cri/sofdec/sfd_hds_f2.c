// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sfd_hds_f2.c */
/* CRI Sofdec headers: ending the part.
   From fzero-gx-decomp (CC0): src/rel/movie_module/sfd_hds.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define SFHDS_Finish func_00168C08

void SFH_Finish(void);

/* Shuts the movie-header reader down.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/sfd_hds.c fn_12_24904 (the same bytes as this function, under the donor's name)
void SFHDS_Finish(void) {
    SFH_Finish();
}
