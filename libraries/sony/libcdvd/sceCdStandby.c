// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libcdvd > sceCdStandby.c */
/* Sony's libcdvd: sceCdStandby. Written after sceCdSeek.c beside it (from Digimon World 4's decomp), which is the
   same command with a sector number to send; this one sends nothing.
   Games: Both games. Versions: Japanese. */
#include "sdk/libkernl/eekernel.h"
#include "sdk/libcdvd.h"

/* sceCdStandby: spins the disc up and holds the head where it is (N-command 6). Gives 1 when the command was
   sent, 0 when the drive was not ready, busy or the call failed.
   Both games.
   Games: Both games.
   Versions: Japanese. */
int sceCdStandby(void) {
    if (sceCdNcmdDiskReady() == 6) {
        return 0;
    }
    if (_sceCd_ncmd_prechk(CD_PRECHK_STANDBY) == 0) {
        return 0;
    }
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
