// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sfd_ply_f2.c */
/* CRI ADX on the PS2: running the user's vertical sync group, and the lock level.
   From fzero-gx-decomp (CC0): src/rel/movie_module/sfd_ply.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

extern int adxm_lock_level;

void SVM_ExecSvrUsrVsync(void);

/* Runs the game's screen-refresh round once.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/sfd_ply.c fn_12_2CD6C (the same bytes as this function, under the donor's name)
void func_0012B200(void) {
    SVM_ExecSvrUsrVsync();
}

/* Gives how many times over the sound library's lock is held now.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/sfd_ply.c fn_12_2B348 (the same bytes as this function, under the donor's name)
int func_0012BA68(void) {
    return adxm_lock_level;
}
