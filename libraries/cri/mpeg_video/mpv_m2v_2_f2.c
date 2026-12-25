// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > mpeg video > mpv_m2v_2_f2.c */
/* CRI movie streams (MWSTM, the part of the movie player that reads a movie file in from the disc): a call with
   nothing behind it. The same empty function (the same bytes) also stands at three other places in File 2
   (mpv_m2v_f2.c, mpv_m2v_1_f2.c, mpv_m2v_3_f2.c); each file is named for the library part around it in the program.
   From fzero-gx-decomp (CC0): src/rel/movie_module/mpv_m2v.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

/* Does nothing and answers 0. It sits among the movie-stream (MWSTM) functions in File 2's program, so it is likely
   one of that part's empty stand-ins; nothing in the game calls it.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/mpv_m2v.c fn_12_2017C (the same bytes as this function, under the donor's name)
int func_00164108(void) {
    return 0;
}
