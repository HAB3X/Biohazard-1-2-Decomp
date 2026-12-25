// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libcdvd > sceCdStandby.c */
/* Sony's libcdvd: sceCdStandby. Written after sceCdSeek.c beside it (from Digimon World 4's decomp), which is the
   same command with a sector number to send; this one sends nothing.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "sdk/libkernl/eekernel.h"
#include "sdk/libcdvd.h"

/* Spins the disc up and holds the laser where it is, ready for a quick read. The online disc check (DNAS) calls it
   before it reads the disc. Out: 1 when the order was sent, 0 when the disc is not ready or the drive is busy.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
int sceCdStandby(void) {
    /* Step 1. Check that a disc is in and ready. */
    if (sceCdNcmdDiskReady() == 6) {
        return 0;
    }
    /* Step 2. Take the lock for reads and seeks and make sure the drive is free. */
    if (_sceCd_ncmd_prechk(CD_PRECHK_STANDBY) == 0) {
        return 0;
    }
    /* Step 3. Mark the drive busy and send the order without waiting. If sending fails, clear the marks and let go of
       the lock. */
    sceCdCbfunc_num = SCECdFuncStandby;
    _sceCd_c_cb_sem = 1;
    if (sceSifCallRpc(&_sceCd_cd_ncmd, CD_NCMD_STANDBY, SIF_RPCM_NOWAIT, 0, 0, 0, 0,
                      _sceCd_cd_callback, (void *)&sceCdCbfunc_num) < 0) {
        sceCdCbfunc_num = 0;
        _sceCd_c_cb_sem = 0;
        SignalSema(_sceCd_ncmd_semid);
        return 0;
    }
    return 1;
}
