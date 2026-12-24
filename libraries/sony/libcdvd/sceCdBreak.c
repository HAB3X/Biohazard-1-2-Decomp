// cc: ee-gcc2.9-991111 -O2 -G0
/* BOTH GAMES | libraries > sony > libcdvd > sceCdBreak.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libcdvd/sceCdBreak.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "sdk/libkernl/eekernel.h"
#include "sdk/libcdvd.h"


/* Stops the disc command that is running, such as a long read the game no longer needs. Out: 1 when the drive took the
   order, 0 when it could not be sent.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libcdvd/sceCdBreak.c sceCdBreak
int sceCdBreak(void) {
    int result;

    /* Step 1. Take the lock for short commands and make sure the drive is free. */
    if (_sceCd_scmd_prechk(CD_PRECHK_BREAK) == 0) {
        return 0;
    }
    /* Step 2. Note that a "stop" is under way, send it and wait. On failure let go of the lock. */
    sceCdCbfunc_num = SCECdFuncBreak;
    if (sceSifCallRpc(&_sceCd_cd_scmd, CD_SCMD_BREAK, 0, 0, 0, _sceCd_scmdrdata, 4, 0, 0) < 0) {
        SignalSema(_sceCd_scmd_semid);
        sceCdCbfunc_num = 0;
        return 0;
    }
    /* Step 3. Read the answer and let go of the lock. */
    sceCdCbfunc_num = 0;
    result = UNCACHED_WORD(_sceCd_scmdrdata);
    SignalSema(_sceCd_scmd_semid);
    return result;
}
