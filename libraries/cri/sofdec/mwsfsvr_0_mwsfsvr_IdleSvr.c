// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_mwsfsvr_IdleSvr.c */
/* CRI Sofdec server: the idle function.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adx_ps2.h"

int MWSFSVR_GetDecSvrFromIprm(void);
int MWSFSVR_DecodeServer(void *obj);

/* The movie library's idle-time round: runs the decoding there, when the library has its own background jobs and the
   game did not choose to decode on the main round.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c MWSFSVR_IdleThrdProc
int MWSFSVR_IdleThrdProc(void *obj) {
    int result = 0;
    int thrd = ADXM_IsSetupThrd();

    if (thrd == 1 && MWSFSVR_GetDecSvrFromIprm() != thrd) {
        result = MWSFSVR_DecodeServer(obj);
    }
    return result;
}
