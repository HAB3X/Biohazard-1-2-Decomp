// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > sofdec > mwsfsvr_0_mwsfsvr_VsyncSvr.c */
/* CRI Sofdec server: the vertical sync function.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mwsfsvr.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adx_ps2.h"

int MWSFSVR_TimeServer(void *obj);

/* The movie library's screen-refresh function (run by CRI's job runner after each screen refresh, 60 times a second):
   runs the refresh tick (MWSFSVR_TimeServer) when the sound manager has its own threads set up; without them the
   main-loop function does it. Out: what the tick gives, else 0. mwsflib_SetSvrFunc hands it to the job runner when the
   movie library starts.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mwsfsvr.c MWSFSVR_VsyncThrdProc
int MWSFSVR_VsyncThrdProc(void *obj) {
    int result = 0;

    if (ADXM_IsSetupThrd() == 1) {
        result = MWSFSVR_TimeServer(obj);
    }
    return result;
}
