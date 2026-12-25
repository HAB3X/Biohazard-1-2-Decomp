// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sfd_ply_3_f2.c */
/* CRI ADX on the PS2: running the main group.
   From fzero-gx-decomp (CC0): src/rel/movie_module/sfd_ply.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

void SVM_ExecSvrMain(void);

/* Runs once the functions handed to CRI's job runner (SVM) for the main loop's turn. It is File 2's copy of
   ADXM_ExecSvrMain (File 1's has the same code at the matching place). No code in File 2 names it.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/sfd_ply.c fn_12_2CD6C (the same bytes as this function, under the donor's name)
void func_0012B248(void) {
    SVM_ExecSvrMain();
}
