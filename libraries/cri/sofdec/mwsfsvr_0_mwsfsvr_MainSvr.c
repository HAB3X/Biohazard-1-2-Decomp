// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_mwsfsvr_MainSvr.c */
/* CRI Sofdec server: the main function.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adx_ps2.h"

int MWSFSVR_GetDecSvrFromIprm(void);
int MWSFSVR_TimeServer(void *obj);
int MWSFSVR_DecodeServer(void *obj);

/* The movie library's main-loop function (run by CRI's job runner each time the game's main loop hands over). When the
   sound manager has its own threads set up, it decodes here only if the game chose that (the other threads do the
   rest); without those threads it does everything here: the refresh tick and the decoding. Out: what the decoding round
   gives (1 when more is waiting), else 0. mwsflib_SetSvrFunc hands it to the job runner when the movie library starts.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c MWSFSVR_MainThrdProc
int MWSFSVR_MainThrdProc(void *obj) {
    int result = 0;
    int thrd = ADXM_IsSetupThrd();

    if (thrd == 1) {
        if (MWSFSVR_GetDecSvrFromIprm() == thrd) {
            result = MWSFSVR_DecodeServer(obj);
        }
    } else {
        MWSFSVR_TimeServer(obj);
        result = MWSFSVR_DecodeServer(obj);
    }
    return result;
}
