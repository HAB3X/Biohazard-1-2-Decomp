// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > mpeg video > mpv_m2v_f2.c */
/* CRI ADX sound output: a call with nothing behind it on the PS2. The same empty function (the same bytes) also
   stands at three other places in File 2 (mpv_m2v_1_f2.c, mpv_m2v_2_f2.c, mpv_m2v_3_f2.c); each file is named for
   the library part around it in the program.
   From fzero-gx-decomp (CC0): src/rel/movie_module/mpv_m2v.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

/* Does nothing and answers 0. The ADX sound output calls it (func_00132C88 in adx_rnaa_7_f2.c), as a step that has
   nothing to do on the PS2.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/mpv_m2v.c fn_12_2017C (the same bytes as this function, under the donor's name)
int func_0012C5B0(void) {
    return 0;
}
