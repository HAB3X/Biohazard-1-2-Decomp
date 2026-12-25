// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > system > srd_0_srd_exec_hst.c */
/* CRI sector reader (SRD): a read from the host PC.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/srd.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define SVM_LockDev SVM_LockRsc
#define SVM_UnlockDev SVM_UnlockRsc
#include "sdk/libkernl.h"
#include "sdk/libcdvd.h"
#include "sdk/sifdev.h"
#include "cri/svm.h"
#include "cri/cri_srd.h"

struct SrdObj {
    signed char used;
    signed char devtype;
    signed char stat;
    signed char mode;
    int abort_request;
    int lsn;
    int sectors;
    void *buf;
    sceCdRMode rmode;
    void *host_buf;
    int pad1c;
    long long host_size;
    long long host_sector;
    int fd;
    int error;
};

extern volatile int srd_debug_rdbg_cnt;
extern volatile int srd_debug_rded_cnt;
void srd_wait_hst(SrdObj *srd);

/* Does one round of work on a read from a file on the developer's computer. In: `srd`, the request record.
   Name: CRI's, from Monster Hunter's symbol list. The file reader's regular work calls it (SRD_ExecServer) while a read
   from the developer's computer is going on.
   Games: Both games; File 1 also has its own copy in srd_exec_hst_f1.c.
   Versions: Japanese. */
// src: DW4 src/cri/srd.c srd_exec_hst
void srd_exec_hst(SrdObj *srd) {
    long ret;
    int busy;

    /* Step 1. Asked to give up: a read in flight is waited out; any other request is simply dropped. */
    if (srd->abort_request == 1) {
        switch (srd->stat) {
        case 2:
            srd_wait_hst(srd);
            srd->stat = 0;
            srd_debug_rded_cnt++;
            /* fall through */
        case 1:
        case 3:
        case 9:
            srd->stat = 0;
            break;
        case 0:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            break;
        }
        srd->abort_request = 0;
    }
    /* Step 2. A request waiting to start: move to the place in the file (blocks of 2,048 bytes) and start the read. */
    if (srd->stat == 1) {
        SRD_SetHistory(0x2000);
        ret = SRD_SceLseek(srd->fd, srd->host_sector << 11, 0);
        SRD_SetHistory(0x2001);
        if (ret < 0) { /* @bug: the read goes ahead all the same. */
            srd->stat = 9;
            srd->error = (int) ret;
        }
        SRD_SetHistory(0x2100);
        ret = SRD_SceRead(srd->fd, srd->host_buf, srd->host_size);
        SRD_SetHistory(0x2101);
        if (ret >= 0) {
            srd->stat = 2;
            srd_debug_rdbg_cnt++;
        } else {
            srd->stat = 9;
            srd->error = (int) ret;
        }
    }
    /* Step 3. A read in flight: ask the file's device whether it has finished, and mark the request done or failed. */
    if (srd->stat == 2) {
        SRD_SetHistory(0x2200);
        if (SRD_SceIoctl(srd->fd, 1, &busy) < 0) {
            SRD_SetHistory(0x2201);
            srd->stat = 9;
            srd->error = -1;
        } else {
            SRD_SetHistory(0x2202);
            if (busy == 0) {
                srd->stat = 3;
                srd_debug_rded_cnt++;
            }
        }
    }
}
