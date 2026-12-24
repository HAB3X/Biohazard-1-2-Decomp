// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libcdvd > sceCdGetError.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libcdvd/sceCdGetError.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "sdk/libkernl/eekernel.h"
#include "sdk/libcdvd.h"


/* Asks the drive what went wrong with the last disc command. The game calls it after a failed read to decide between
   trying again and showing the disc error screen. Out: the drive's error number (0 is no error), or -1 when the
   question could not be sent.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libcdvd/sceCdGetError.c sceCdGetError
int sceCdGetError(void) {
    int error;

    /* Step 1. Take the lock for short commands and make sure the drive is free. */
    if (_sceCd_scmd_prechk(CD_PRECHK_GET_ERROR) == 0) {
        return -1;
    }
    /* Step 2. Ask and wait. On failure let go of the lock. */
    if (sceSifCallRpc(&_sceCd_cd_scmd, CD_SCMD_GET_ERROR, 0, 0, 0, _sceCd_scmdrdata, 4, 0, 0) < 0) {
        SignalSema(_sceCd_scmd_semid);
        return -1;
    }
    /* Step 3. Read the answer and let go of the lock. */
    error = UNCACHED_WORD(_sceCd_scmdrdata);
    SignalSema(_sceCd_scmd_semid);
    return error;
}
