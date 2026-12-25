// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > mwsfdsvm_f2.c */
/* CRI Sofdec server: taking the sync lock.
   From fzero-gx-decomp (CC0): src/rel/movie_module/mwsfdsvm.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

void SVM_LockSync(void);

/* Takes CRI's library lock of the "sync" kind (SVM_LockSync), so the movie's clock is not read while another job
   changes it. Out: 1. MWSFSVR_TimeServer calls it at each screen-refresh tick, before it moves the movie clock on.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/mwsfdsvm.c fn_12_34C84 (the same bytes as this function, under the donor's name)
int MWSFSVM_LockSync(void) {
    SVM_LockSync();
    return 1;
}
