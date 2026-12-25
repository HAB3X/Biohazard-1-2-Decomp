// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > cri > sofdec > sfd_ply_f2.c */
/* CRI ADX on the PS2: running the user's vertical sync group, and the lock level.
   From fzero-gx-decomp (CC0): src/rel/movie_module/sfd_ply.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

extern int adxm_lock_level;

void SVM_ExecSvrUsrVsync(void);

/* Runs once the functions the game itself (not CRI's libraries) handed CRI's job runner (SVM) for after each screen
   refresh; the library's own screen-refresh list is run apart, by func_0012B218. It is File 2's copy of
   ADXM_ExecSvrUsrVsync (File 1's has the same code at the matching place). No code in File 2 names it.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/sfd_ply.c fn_12_2CD6C (the same bytes as this function, under the donor's name)
void func_0012B200(void) {
    SVM_ExecSvrUsrVsync();
}

/* Gives how many times over the ADX sound manager's lock is held right now (a lock is a marker only one job can hold at
   a time; the same job can take it again inside itself, and each take adds one). 0 when it is free. It is File 2's copy
   of ADXM_GetLockLevel (File 1's has the same code at the matching place). No code in File 2 names it.
   Games: File 2 only.
   Versions: Japanese. */
// src: FZERO src/rel/movie_module/sfd_ply.c fn_12_2B348 (the same bytes as this function, under the donor's name)
int func_0012BA68(void) {
    return adxm_lock_level;
}
