// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sfd_mps_2_f2.c */
/* CRI Sofdec video part: ending it.
   From fzero-gx-decomp (CC0): src/rel/movie_module/sfd_mps.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

void MPV_Finish(void);

/* The picture-decoding stage's "Finish" step: shuts CRI's MPEG picture decoder (MPV) down. Out: always 0. SFTRN_Finish
   calls step 1 of every stage once, when the movie library shuts down.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/sfd_mps.c fn_12_26684 (the same bytes as this function, under the donor's name)
int SFMPV_Finish(void) {
    MPV_Finish();
    return 0;
}
