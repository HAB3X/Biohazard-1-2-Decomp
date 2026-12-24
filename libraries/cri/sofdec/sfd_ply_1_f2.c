// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sfd_ply_1_f2.c */
/* CRI ADX on the PS2: running the vertical sync group.
   From fzero-gx-decomp (CC0): src/rel/movie_module/sfd_ply.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

void SVM_ExecSvrVsync(void);

/* Runs the library's screen-refresh round once.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/sfd_ply.c fn_12_2CD6C (the same bytes as this function, under the donor's name)
void func_0012B218(void) {
    SVM_ExecSvrVsync();
}
