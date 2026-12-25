// cc: ee-gcc2.9-991111-01+as210 -O2 -G0
/* FILE 2 ONLY | libraries > sony > libcdvd > cdvd000_f2.c */
/* Sony's CD and DVD library (libcdvd): finding a file on the disc and asking whether the drive is ready.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission):
   src/sony/libcdvd/cdvd000.c.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */
#define init_thid my_thid
#define init_thparam my_th_info
#include "sdk/libkernl/eekernel.h"
#include "sdk/libcdvd.h"
#include "cri/string_2.h"

typedef struct _CdSearchBuffer {
    sceCdlFILE file;
    char name[256];
    struct _CdSearchBuffer *self;
    int layer;
} CdSearchBuffer;

extern int ncmd_sema_keep_cmd;
extern int _sf_bind;
extern int _scmd_dr_bind;
extern int init_thid;
extern struct ThreadParam init_thparam;
extern CdSearchBuffer _sf_data;
extern int sfrdata[16];
extern sceSifClientData cdrdsf;
extern sceSifClientData cddr;
extern int _dr_mode;
extern char D_0021FD28[];
extern char D_0021FD48[];
extern char D_0021FD60[];
extern char D_0021FD70[];
extern char D_0021FD80[];
extern char D_0021FE80[];
extern char D_0021FEA0[];
extern char D_0021FEB8[];

void cmd_sem_init(void);

/* Looks up a file on the disc by name, on a chosen layer of a two-layer DVD, and reports where it is and how big.
   In: `fp`, where to put the answer; `name`, the file's path; `layer`, 0 or 1. Out: 1 when found, 0 when not found or
   the drive was busy.
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
   sceCdSearchFile and CRI's disc file code (dvci.c) call it when the game looks up a file before reading it.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/sony/libcdvd/cdvd000.c sceCdLayerSearchFile
int sceCdLayerSearchFile(sceCdlFILE *fp, const char *name, int layer) {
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
    /* Step 2. First use: connect to the drive's file-search service, asking again after a short pause until it is
       up. */
    if (_sf_bind < 0) {
        while (1) {
            if (sceSifBindRpc(&cdrdsf, CD_SEARCH_SERVER, 0) < 0) {
                if (SCE_CD_debug > 0) {
                    scePrintf(D_0021FD28 /* "Libcdvd bind err CdSearchFile\n" */);
                }
                spin = 0x100000; /* a short pause: 1,048,576 empty turns of the loop */
                while (spin--) {
                }
                continue;
            }
            if (cdrdsf.serve != 0) {
                _sf_bind = 0;
                break;
            }
            spin = 0x100000;
            while (spin--) {
            }
        }
    }
    for (i = 0; i < 256 && (_sf_data.name[i] = name[i]) != 0; i++) {
    }
    if (i == 256) {
        _sf_data.name[255] = 0;
    }
    /* Step 3. The name has been copied into the request (cut to 255 letters and the end mark, 256 bytes). */
    if (SCE_CD_debug > 0) {
        scePrintf(D_0021FD48 /* "ee call cmd search %s\n" */, _sf_data.name);
    }
    /* Step 4. Add the layer, send the request to the drive's processor (a remote call) and wait. On failure let go of
       the lock. */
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
        scePrintf(D_0021FD60 /* "search name %s\n" */, fp->name);
    }
    if (SCE_CD_debug > 0) {
        scePrintf(D_0021FD70 /* "search size %d\n" */, fp->size);
    }
    if (SCE_CD_debug > 0) {
        scePrintf(D_0021FD80 /* "search loc lbn %d\n" */, fp->lsn);
    }
    /* Step 6. Read the "found" mark, let go of the lock, and return the mark. */
    ret = UNCACHED_WORD(sfrdata);
    SignalSema(_sceCd_ncmd_semid);
    return ret;
}

/* Asks the drive whether a disc is in and ready to be read.
   In: `mode`, 0 to wait for the answer, 1 to return at once (8 is the library's own no-wait form). Out: 2 when the
   disc is ready, 6 when it is not (-1 in mode 8 when the drive is busy).
   Name: Sony's, from Capcom Fighting Evolution's symbol list.
   The online disc check (inetdnas2_f2.c) calls it while it waits for the disc.
   Games: File 2 only.
   Versions: Japanese. */
// src: DW4 src/sony/libcdvd/cdvd000.c sceCdDiskReady
int sceCdDiskReady(int mode) {
    int tries;
    int spin;
    int ret;

    if (SCE_CD_debug > 0) {
        scePrintf(D_0021FEB8 /* "NEW DiskReady Call\n" */);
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
                    scePrintf(D_0021FE80 /* "Libcdvd bind err CdDiskReady\n" */);
                }
                spin = 0x100000; /* a short pause: 1,048,576 empty turns of the loop */
                while (spin--) {
                }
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
            while (spin--) {
            }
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
        scePrintf(D_0021FEA0 /* "DiskReady ended\n" */);
    }
    /* Step 4. Read the answer and let go of the lock. */
    ret = UNCACHED_WORD(_sceCd_rcmdrdata);
    SignalSema(_sceCd_rcmd_semid);
    return ret;
}
