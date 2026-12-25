// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sfd_ply_2_f2.c */
/* CRI ADX on the PS2: running the file system group.
   From fzero-gx-decomp (CC0): src/rel/movie_module/sfd_ply.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

void SVM_ExecSvrFs(void);

/* Runs once the functions handed to CRI's job runner (SVM) for the file readers' work (the disc reads that feed sounds
   and movies). It is File 2's copy of ADXM_ExecSvrFs (File 1's has the same code at the matching place). No code in
   File 2 names it.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/sfd_ply.c fn_12_2CD6C (the same bytes as this function, under the donor's name)
void func_0012B230(void) {
    SVM_ExecSvrFs();
}
