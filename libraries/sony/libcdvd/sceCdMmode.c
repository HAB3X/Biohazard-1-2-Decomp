// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libcdvd > sceCdMmode.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libcdvd/sceCdMmode.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "sdk/libkernl/eekernel.h"
#include "sdk/libcdvd.h"

extern int rpc_mmode;
extern int outcnt_mmode;
extern int incnt_mmode;


/* Tells the drive which kind of disc to expect. The game calls it once at start-up. In: `media`, 1 for a CD, 2 for a
   DVD. Out: 1 when the drive took it, 0 when not.
   Name: Sony's, from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libcdvd/sceCdMmode.c sceCdMmode
int sceCdMmode(int media) {
    int *send = _sceCd_scmdsdata;
    int result;

    /* Step 1. Take the lock for short commands and make sure the drive is free. */
    if (_sceCd_scmd_prechk(CD_PRECHK_MMODE) == 0) {
        return 0;
    }
    /* Step 2. Put the kind in the request, send it and wait. On failure let go of the lock. */
    send[0] = media;
    sceSifWriteBackDCache(send, 4);
    if (sceSifCallRpc(&_sceCd_cd_scmd, rpc_mmode, 0, send, outcnt_mmode, _sceCd_scmdrdata, incnt_mmode, 0, 0) < 0) {
        SignalSema(_sceCd_scmd_semid);
        return 0;
    }
    /* Step 3. Read the answer and let go of the lock. */
    result = UNCACHED_WORD(_sceCd_scmdrdata);
    SignalSema(_sceCd_scmd_semid);
    return result;
}
