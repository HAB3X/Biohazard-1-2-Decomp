// cc: ee-gcc2.96 -O2 -G0
/* CRI ADX and Sofdec, from fzero-gx-decomp (CC0): src/rel/movie_module/sfd_ply.c. */
#define fn_12_2B348 func_0012BA68
#define fn_12_2CD6C func_0012B200
#define fn_12_2EBAC SVM_ExecSvrUsrVsync
#define lbl_12_bss_7C64 D_001F6884
#include "fzero/sofdec/sfd_handle.h"

extern void fn_12_2EBAC(void);

/* SFD_VbIn */
// src: FZERO src/rel/movie_module/sfd_ply.c fn_12_2CD6C
void fn_12_2CD6C(void) {
    fn_12_2EBAC();
}

/* SFPLY_GetResetFlg */
// src: FZERO src/rel/movie_module/sfd_ply.c fn_12_2B348
int fn_12_2B348(void) {
    return lbl_12_bss_7C64.reset_in_progress;
}
