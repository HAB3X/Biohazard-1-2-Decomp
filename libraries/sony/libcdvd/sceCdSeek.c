// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libcdvd > sceCdSeek.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libcdvd/sceCdSeek.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "sdk/libkernl/eekernel.h"
#include "sdk/libcdvd.h"


/* Moves the drive's laser to a block of the disc without reading, so a later read there starts sooner. CRI's file
   reader (SRD_SetDvdSeekPos) calls it before a read. In: `lbn`, the block's number. Out: 1 when the move was started,
   0 when the disc is not ready or the drive is busy.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libcdvd/sceCdSeek.c sceCdSeek
int sceCdSeek(unsigned int lbn) {
    int *send = _sceCd_ncmdsdata;

    /* Step 1. Check that a disc is in and ready. */
    if (sceCdNcmdDiskReady() == 6) {
        return 0;
    }
    /* Step 2. Take the lock for reads and seeks and make sure the drive is free. */
    if (_sceCd_ncmd_prechk(CD_PRECHK_SEEK) == 0) {
        return 0;
    }
    /* Step 3. Mark the drive busy with a seek and send the request without waiting. If sending fails, clear the marks
       and let go of the lock. */
    send[0] = lbn;
    sceSifWriteBackDCache(send, 4);
    sceCdCbfunc_num = SCECdFuncSeek;
    _sceCd_c_cb_sem = 1;
    if (sceSifCallRpc(&_sceCd_cd_ncmd, CD_NCMD_SEEK, SIF_RPCM_NOWAIT, send, 4, 0, 0,
                      _sceCd_cd_callback, (void *)&sceCdCbfunc_num) < 0) {
        sceCdCbfunc_num = 0;
        _sceCd_c_cb_sem = 0;
        SignalSema(_sceCd_ncmd_semid);
        return 0;
    }
    return 1;
}
