// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* BOTH GAMES | libraries > sony > libcdvd > cdvd000_scan.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/sony/libcdvd/cdvd000.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define init_thid my_thid
#define init_thparam my_th_info
#include "sdk/libkernl/eekernel.h"
#include "sdk/libkernl.h"
#include "sdk/libcdvd.h"
#include "cri/string_2.h"

typedef struct _CdSearchBuffer {
    sceCdlFILE file;
    char name[256];
    struct _CdSearchBuffer *self;
    int layer;
} CdSearchBuffer;

extern int SCE_CD_debug;

extern int scmd_sema_keep_cmd;

extern int ncmd_sema_keep_cmd;

extern volatile int _sceCd_ncmd_semid;

extern volatile int _sceCd_scmd_semid;

extern volatile int _sceCd_rcmd_semid;

extern int _ncmd_bind;

extern int _sf_bind;

extern int _scmd_dr_bind;

extern int _scmd_bind;

extern int init_thid;

extern struct ThreadParam init_thparam;

extern CdSearchBuffer _sf_data;

extern int sfrdata[16];

extern sceSifClientData cdrdsf;

extern sceSifClientData cddr;

extern int _dr_mode;

void _sceCd_cd_callback(void *reason);

/* Runs when a disc read finishes. The drive's driver copies whole aligned blocks (blocks that start and end on the
   edges the processor's cache works in; see libraries/README.md) straight into the game's memory; the
   odd bytes at the front and the end of the read come back separately and are put in place here. Then the read is
   reported as finished.
   In: `param`, the record of those odd bytes.
   Name: Sony's library name, from Digimon World 4's decomp. Part of Sony's disc library; sceCdRead passes it on to
   be called.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libcdvd/cdvd000.c _sceCd_cd_read_intr
void _sceCd_cd_read_intr(void *param)  {
    CdReadIntrData *data = UNCACHED(param);
    unsigned char *cached;
    unsigned char *uncached;
    int i;

    /* Step 1. Copy the front bytes to their place, in both the processor's fast copy and real memory. */
    if (data->headSize > 0) {
        uncached = UNCACHED(data->headDest);
        cached = data->headDest;
        for (i = 0; i < data->headSize; i++) {
            cached[i] = uncached[i] = data->head[i];
        }
    }
    /* Step 2. The same for the end bytes. */
    if (data->tailSize > 0) {
        uncached = UNCACHED(data->tailDest);
        cached = data->tailDest;
        for (i = 0; i < data->tailSize; i++) {
            cached[i] = uncached[i] = data->tail[i];
        }
    }
    /* Step 3. Report the read as finished. */
    _sceCd_cd_callback((void *)&sceCdCbfunc_num);
}

void cmd_sem_init(void);

extern char D_00219128[];

extern char D_00219148[];

extern char D_00219160[];

extern char D_00219170[];

extern char D_00219180[];

/* Looks up a file on the disc by name, on a chosen layer of a two-layer DVD, and reports where it is and how big.
   In: `fp`, where to put the answer; `name`, the file's path; `layer`, 0 or 1. Out: 1 when found, 0 when not found or
   the drive was busy.
   Name: Sony's library name, from Digimon World 4's decomp. Part of Sony's disc library; called by dvCiCdSearchFile
   and sceCdSearchFile.
   Games: Both games; File 2 also has its own copy in cdvd000_f2.c.
   Versions: Japanese. */
// src: DW4 src/sony/libcdvd/cdvd000.c sceCdLayerSearchFile
int sceCdLayerSearchFile(sceCdlFILE *fp, const char *name, int layer)  {
    int i;
    int spin;
    int ret;

    /* Step 1. Take the lock for reads and seeks, without waiting; busy: give up. Then make sure the last command has
       finished. */
    cmd_sem_init();
    if (_sceCd_ncmd_semid != PollSema(_sceCd_ncmd_semid)) {
        return 0;
    }
    ncmd_sema_keep_cmd = 1;
    ReferThreadStatus(init_thid, &init_thparam);
    if (sceCdSync(1)) {
        SignalSema(_sceCd_ncmd_semid);
        return 0;
    }
    sceSifInitRpc(0);
    /* Step 2. First use: connect to the drive's file-search service, asking again after a short pause until it is up. */
    if (_sf_bind < 0) {
        while (1) {
            if (sceSifBindRpc(&cdrdsf, CD_SEARCH_SERVER, 0) < 0) {
                /* The connection failed: say so when debugging, pause, and try again. */
                if (SCE_CD_debug > 0) {
                    scePrintf(D_00219128 /* "Libcdvd bind err CdSearchFile\n" */);
                }
                spin = 0x100000;
                while (spin--);
                continue;
            }
            if (cdrdsf.serve != 0) {
                _sf_bind = 0;
                break;
            }
            spin = 0x100000;
            while (spin--);
        }
    }
    /* Step 3. Copy the name into the request, cut to 255 characters. */
    for (i = 0; i < 256 && (_sf_data.name[i] = name[i]) != 0; i++);
    if (i == 256) {
        _sf_data.name[255] = 0;
    }
    if (SCE_CD_debug > 0) {
        scePrintf(D_00219148 /* "ee call cmd search %s\n" */, _sf_data.name);
    }
    /* Step 4. Add the layer, send the request and wait. On failure let go of the lock. */
    _sf_data.layer = layer;
    _sf_data.self = &_sf_data;
    sceSifWriteBackDCache(&_sf_data, sizeof(CdSearchBuffer));
    if (sceSifCallRpc(&cdrdsf, CD_NCMD_SEARCH, 0, &_sf_data, sizeof(CdSearchBuffer), sfrdata, 4, 0, 0) < 0) {
        SignalSema(_sceCd_ncmd_semid);
        return 0;
    }
    /* Step 5. Copy the file's place and size out of the answer. */
    memcpy(fp, UNCACHED(&_sf_data), sizeof(sceCdlFILE));
    if (SCE_CD_debug > 0) {
        scePrintf(D_00219160 /* "search name %s\n" */, fp->name);
    }
    if (SCE_CD_debug > 0) {
        scePrintf(D_00219170 /* "search size %d\n" */, fp->size);
    }
    if (SCE_CD_debug > 0) {
        scePrintf(D_00219180 /* "search loc lbn %d\n" */, fp->lsn);
    }
    /* Step 6. Read the "found" mark, let go of the lock, and return the mark. */
    ret = UNCACHED_WORD(sfrdata);
    SignalSema(_sceCd_ncmd_semid);
    return ret;
}

extern char D_00219198[];

extern char D_002191C0[];

/* The check every read or seek makes before it is sent to the drive. In: `cmd`, the command's number (kept for debug
   messages). Out: 1 when the command may go ahead, holding the lock; 0 when the drive is busy.
   Name: Sony's library name, from Digimon World 4's decomp. Part of Sony's disc library; called by
   sceCdNcmdDiskReady, sceCdRead, sceCdSeek and sceCdStandby.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libcdvd/cdvd000.c _sceCd_ncmd_prechk
int _sceCd_ncmd_prechk(int cmd)  {
    int spin;

    /* Step 1. Take the lock for reads and seeks, without waiting. Someone else has it: the drive is busy. */
    cmd_sem_init();
    if (_sceCd_ncmd_semid != PollSema(_sceCd_ncmd_semid)) {
        if (SCE_CD_debug > 0) {
            scePrintf(D_00219198 /* "Ncmd fail sema cur_cmd:%d keep_cmd:%d\n" */, cmd, ncmd_sema_keep_cmd);
        }
        return 0;
    }
    /* Step 2. Note which command holds the lock, and make sure the last one has really finished. */
    ncmd_sema_keep_cmd = cmd;
    ReferThreadStatus(init_thid, &init_thparam);
    if (sceCdSync(1)) {
        SignalSema(_sceCd_ncmd_semid);
        return 0;
    }
    /* Step 3. First use: connect to the drive's service for reads and seeks, asking again after a short pause until it
       is up. */
    sceSifInitRpc(0);
    if (_ncmd_bind < 0) {
        while (1) {
            if (sceSifBindRpc(&_sceCd_cd_ncmd, CD_NCMD_SERVER, 0) < 0) {
                if (SCE_CD_debug > 0) {
                    scePrintf(D_002191C0 /* "Libcdvd bind err N CMD\n" */);
                }
                spin = 0x100000;
                while (spin--);
                continue;
            }
            if (_sceCd_cd_ncmd.serve != 0) {
                break;
            }
            spin = 0x100000;
            while (spin--);
        }
        _ncmd_bind = 0;
    }
    return 1;
}

int sceCdSync(int mode);

int sceCdSyncS(int mode);

extern char D_002191F8[];

extern char D_00219220[];

/* The check every short command (clock, tray, error number) makes before it is sent to the drive. In: `cmd`, the
   command's number (kept for debug messages). Out: 1 when the command may go ahead, holding the lock; 0 when the drive
   is busy.
   Name: Sony's library name, from Digimon World 4's decomp. Part of Sony's disc library; called by sceCdBreak,
   sceCdGetError, sceCdMmode and others.
   Games: Both games; File 2 also has its own copy in libcdvd_1_f2.c.
   Versions: Japanese. */
// src: DW4 src/sony/libcdvd/cdvd000.c _sceCd_scmd_prechk
int _sceCd_scmd_prechk(int cmd)  {
    int spin;

    /* Step 1. Take the lock for short commands, without waiting. Someone else has it: the drive is busy. */
    cmd_sem_init();
    if (_sceCd_scmd_semid != PollSema(_sceCd_scmd_semid)) {
        if (SCE_CD_debug > 0) {
            scePrintf(D_002191F8 /* "Scmd fail sema cur_cmd:%d keep_cmd:%d\n" */, cmd, scmd_sema_keep_cmd);
        }
        return 0;
    }
    scmd_sema_keep_cmd = cmd;
    /* Step 2. Make sure the last short command has really finished. */
    ReferThreadStatus(init_thid, &init_thparam);
    if (sceCdSyncS(1)) {
        SignalSema(_sceCd_scmd_semid);
        return 0;
    }
    /* Step 3. First use: connect to the drive's service for short commands, asking again after a short pause until it
       is up. */
    sceSifInitRpc(0);
    if (_scmd_bind < 0) {
        while (1) {
            if (sceSifBindRpc(&_sceCd_cd_scmd, CD_SCMD_SERVER, 0) < 0) {
                if (SCE_CD_debug > 0) {
                    scePrintf(D_00219220 /* "Libcdvd bind err S cmd\n" */);
                }
                spin = 0x100000;
                while (spin--);
                continue;
            }
            if (_sceCd_cd_scmd.serve != 0) {
                break;
            }
            spin = 0x100000;
            while (spin--);
        }
        _scmd_bind = 0;
    }
    return 1;
}

extern char D_00219268[];

extern char D_00219280[];

extern char D_002192A0[];

/* The older way of asking whether a disc is in and ready, for consoles whose drive software lacks the newer service
   (see sceCdDiskReady).
   In: `mode`, 0 to wait for the answer, 1 to return at once, 8 the library's own no-wait form. Out: 2 when the disc is
   ready, 6 when it is not; when the last short command has not finished, 6, or -1 in mode 8. When the lock is taken
   by another command it returns 6 in every mode.
   Name: Sony's library name for the older copy, from Digimon World 4's decomp. Part of Sony's disc library; called
   by sceCdDiskReady.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/sony/libcdvd/cdvd000.c sceCdDiskReady_old
int sceCdDiskReady_old(int mode)  {
    int spin;
    int ret;

    if (SCE_CD_debug > 0) {
        scePrintf(D_00219268 /* "OLD DiskReady Call\n" */);
    }
    /* Step 1. Take the lock for short commands, without waiting, and make sure the last one has finished. */
    cmd_sem_init();
    if (_sceCd_scmd_semid != PollSema(_sceCd_scmd_semid)) {
        return 6;
    }
    if (sceCdSyncS(1)) {
        SignalSema(_sceCd_scmd_semid);
        return mode != 8 ? 6 : -1;
    }
    sceSifInitRpc(0);
    /* Step 2. First use: connect to the older "disc ready" service, asking again after a short pause. */
    if (_scmd_dr_bind < 0) {
        while (1) {
            if (sceSifBindRpc(&cddr, CD_DISK_READY_OLD_SERVER, 0) < 0) {
                if (SCE_CD_debug > 0) {
                    scePrintf(D_00219280 /* "Libcdvd bind err CdDiskReady\n" */);
                }
                spin = 0x100000;
                while (spin--);
                continue;
            }
            if (cddr.serve != 0) {
                _scmd_dr_bind = 0;
                break;
            }
            spin = 0x100000;
            while (spin--);
        }
    }
    /* Step 3. Send the mode and wait. On failure let go of the lock and say "not ready". */
    _dr_mode = mode;
    sceSifWriteBackDCache(&_dr_mode, 4);
    if (sceSifCallRpc(&cddr, 0, 0, &_dr_mode, 4, _sceCd_scmdrdata, 4, 0, 0) < 0) {
        SignalSema(_sceCd_scmd_semid);
        return mode != 8 ? 6 : -1;
    }
    if (SCE_CD_debug > 0) {
        scePrintf(D_002192A0 /* "DiskReady ended\n" */);
    }
    /* Step 4. Read the answer and let go of the lock. */
    ret = UNCACHED_WORD(_sceCd_scmdrdata);
    SignalSema(_sceCd_scmd_semid);
    return ret;
}

/* Tries the newer disk-ready server for 17 binds, then falls back to the old one. */
extern char D_00219280[];

extern char D_002192A0[];

extern char D_002192B8[];

/* Asks the drive whether a disc is in and ready to be read. The game calls it before reading and after the tray has
   been opened and shut.
   In: `mode`, 0 to wait for the answer, 1 to return at once (8 is the library's own no-wait form). Out: 2 when the
   disc is ready, 6 when it is not (-1 in mode 8 when the drive is busy).
   Name: Sony's library name, from Digimon World 4's decomp. Part of Sony's disc library; called by func_006AF0B0.
   Games: Both games; File 2 also has its own copy in cdvd000_f2.c.
   Versions: Japanese. */
// src: DW4 src/sony/libcdvd/cdvd000.c sceCdDiskReady
int sceCdDiskReady(int mode)  {
    int tries;
    int spin;
    int ret;

    if (SCE_CD_debug > 0) {
        scePrintf(D_002192B8 /* "NEW DiskReady Call\n" */);
    }
    /* Step 1. Take the lock for this command, without waiting. Busy: say "not ready". */
    cmd_sem_init();
    if (_sceCd_rcmd_semid != PollSema(_sceCd_rcmd_semid)) {
        return mode != 8 ? 6 : -1;
    }
    sceSifInitRpc(0);
    tries = 0;
    /* Step 2. First use: connect to the drive's "disc ready" service, asking again after a short pause. */
    if (_scmd_dr_bind < 0) {
        while (1) {
            if (sceSifBindRpc(&cddr, CD_DISK_READY_SERVER, 0) < 0) {
                if (SCE_CD_debug > 0) {
                    scePrintf(D_00219280 /* "Libcdvd bind err CdDiskReady\n" */);
                }
                spin = 0x100000;
                while (spin--);
                continue;
            }
            if (cddr.serve != 0) {
                _scmd_dr_bind = 0;
                break;
            }
            /* After 17 tries the service is not there: this console's drive software is the older kind, so use the
               older way. */
            if (tries >= 17) {
                SignalSema(_sceCd_rcmd_semid);
                return sceCdDiskReady_old(mode);
            }
            spin = 0x100000;
            while (spin--);
            tries++;
        }
    }
    /* Step 3. Send the mode and wait. On failure let go of the lock and say "not ready". */
    _dr_mode = mode;
    sceSifWriteBackDCache(&_dr_mode, 4);
    if (sceSifCallRpc(&cddr, 0, 0, &_dr_mode, 4, _sceCd_rcmdrdata, 4, 0, 0) < 0) {
        SignalSema(_sceCd_rcmd_semid);
        return mode != 8 ? 6 : -1;
    }
    if (SCE_CD_debug > 0) {
        scePrintf(D_002192A0 /* "DiskReady ended\n" */);
    }
    /* Step 4. Read the answer and let go of the lock. */
    ret = UNCACHED_WORD(_sceCd_rcmdrdata);
    SignalSema(_sceCd_rcmd_semid);
    return ret;
}

extern volatile int sceCdCbfunc_num;

extern sceSifClientData _sceCd_cd_ncmd;

int _sceCd_scmdrdata[264] __attribute__((aligned(64))) = {0};

int _sceCd_scmdsdata[258] __attribute__((aligned(64))) = {0};

int _sceCd_rcmdrdata[64] __attribute__((aligned(64))) = {0};

extern sceSifClientData _sceCd_cd_scmd;
