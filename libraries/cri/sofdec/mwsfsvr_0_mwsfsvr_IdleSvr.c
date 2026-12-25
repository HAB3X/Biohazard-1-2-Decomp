// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_mwsfsvr_IdleSvr.c */
/* CRI Sofdec server: the idle function.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adx_ps2.h"

int MWSFSVR_GetDecSvrFromIprm(void);
int MWSFSVR_DecodeServer(void *obj);

/* The movie library's spare-time function (run by CRI's job runner on a low-priority thread whenever the game has
   nothing else to do). It does the decoding when the sound manager has its own threads set up and the game did not
   choose to decode on the main loop instead. Out: what the decoding round gives (1 when more is waiting), else 0.
   mwsflib_SetSvrFunc hands it to the job runner when the movie library starts.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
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
