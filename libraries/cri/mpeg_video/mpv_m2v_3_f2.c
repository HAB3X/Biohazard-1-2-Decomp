// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > mpeg video > mpv_m2v_3_f2.c */
/* CRI Sofdec audio output (SFAOAP, the part of the movie player that sends a movie's sound out): a call with nothing
   to do. The same empty function (the same bytes) also stands at three other places in File 2 (mpv_m2v_f2.c,
   mpv_m2v_1_f2.c, mpv_m2v_2_f2.c); each file is named for the library part around it in the program.
   From fzero-gx-decomp (CC0): src/rel/movie_module/mpv_m2v.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

/* Does nothing and answers 0. It is the "destroy" entry of the movie sound output's (SFAOAP's) table of jobs
   (D_00228E80 in cri_sdk_tables_f2.c), where File 1's table has SFAOAP_Destroy: the movie decoder runs it through
   that table when the game removes its movie player after a movie.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/mpv_m2v.c fn_12_2017C (the same bytes as this function, under the donor's name)
int func_00166210(void) {
    return 0;
}
