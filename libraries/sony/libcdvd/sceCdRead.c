// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libcdvd > sceCdRead.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libcdvd/sceCdRead.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "sdk/libkernl/eekernel.h"
#include "sdk/libcdvd.h"

typedef struct {
    unsigned int lbn;
    unsigned int sectors;
    void *buffer;
    sceCdRMode mode;
    CdReadIntrData *intrData;
    int *curPos;
} CdReadCommand;


extern char D_002192D0[];
extern char D_002192E8[];

/* Starts reading blocks from the disc into memory. Everything the game loads from the disc comes through here: rooms,
   models, sounds, movies (CRI's file reader, srd.c, calls it). It does not wait; sceCdSync or the "disc finished"
   function says when the data has arrived.
   In: `lbn`, the number of the first block; `sectors`, how many blocks; `buf`, where to put the data; `mode`, how many
   retries, the spin speed and the block size.
   Out: 1 when the read was started, 0 when the disc is not ready or the drive is busy.
   Name: Sony's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libcdvd/sceCdRead.c sceCdRead
int sceCdRead(unsigned int lbn, unsigned int sectors, void *buf, sceCdRMode *mode) {
    CdReadCommand *cmd = (CdReadCommand *)_sceCd_ncmdsdata;
    int size;

    /* Step 1. Unless switched off, check that a disc is in and ready. */
    if (!(_sceCd_ee_read_mode & 1)) {
        if (sceCdNcmdDiskReady() == 6) {
            return 0;
        }
    }
    /* Step 2. Take the lock for reads and seeks and make sure the drive is free. */
    if (_sceCd_ncmd_prechk(CD_PRECHK_READ) == 0) {
        return 0;
    }
    /* Step 3. Fill in the request: where on the disc, how much, where to put it, and the read settings. */
    cmd->lbn = lbn;
    cmd->sectors = sectors;
    cmd->buffer = buf;
    cmd->mode.trycount = mode->trycount;
    cmd->mode.spindlctrl = mode->spindlctrl;
    cmd->mode.datapattern = mode->datapattern;
    cmd->intrData = &_sceCd_rd_intr_data;
    cmd->curPos = _sceCd_Read_cur_pos;
    /* Step 4. Work out the size in bytes. A block is 2,048 bytes in the usual format; two raw formats use 2,328 and
       2,340. */
    switch (mode->datapattern) {
    case SCECdSecS2048:
        size = sectors << 11;
        break;
    case SCECdSecS2328:
        size = sectors * 2328;
        break;
    case SCECdSecS2340:
        size = sectors * 2340;
        break;
    default:
        size = sectors << 11;
        break;
    }
    /* Step 5. The processor keeps a private fast copy of recent memory (its cache). Write the destination and the
       request out of it into real memory, so the drive's program sees the latest values. */
    _sceCd_Read_cur_pos[0] = 0;
    if (!(_sceCd_ee_read_mode & 2)) {
        sceSifWriteBackDCache(buf, size);
    }
    sceSifWriteBackDCache(&_sceCd_rd_intr_data, sizeof(CdReadIntrData));
    sceSifWriteBackDCache(cmd, sizeof(CdReadCommand));
    sceSifWriteBackDCache(_sceCd_Read_cur_pos, 4);
    if (SCE_CD_debug > 0) {
        scePrintf(D_002192D0 /* "call cdread cmd\n" */);
    }
    /* Step 6. Mark the drive busy with a read, and send the request without waiting. The library's "read finished"
       function runs when the read ends. If sending fails, clear the marks and let go of the lock. */
    sceCdCbfunc_num = SCECdFuncRead;
    _sceCd_c_cb_sem = 1;
    if (sceSifCallRpc(&_sceCd_cd_ncmd, CD_NCMD_READ, SIF_RPCM_NOWAIT, cmd, sizeof(CdReadCommand), 0, 0,
                      _sceCd_cd_read_intr, &_sceCd_rd_intr_data) < 0) {
        sceCdCbfunc_num = 0;
        _sceCd_c_cb_sem = 0;
        SignalSema(_sceCd_ncmd_semid);
        return 0;
    }
    if (SCE_CD_debug > 0) {
        scePrintf(D_002192E8 /* "cdread end\n" */);
    }
    return 1;
}
