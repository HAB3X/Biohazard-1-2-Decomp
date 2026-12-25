// cc: ee-gcc2.96 -O2 -G0 -g2
/* FILE 2 ONLY | libraries > cri > system > srd_exec_hst_f2.c */
/* CRI SRD sector reads: the step of a read from the host PC.
   From a matched decomp.me scratch (decomp.me/scratch/gP4sD).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

typedef char s8;
typedef int s32;
typedef long long s64;
typedef signed int Sint32;
typedef signed long Sint64;

typedef struct {
    /* 0x00 */ s8 used;
    /* 0x01 */ s8 devtype;
    /* 0x02 */ s8 stat;
    /* 0x03 */ char pad3[1];
    /* 0x04 */ s32 abort_request;
    /* 0x08 */ s32 lsn;
    /* 0x0C */ s32 sectors;
    /* 0x10 */ void* buf;
    /* 0x14 */ s32 rmode;
    /* 0x18 */ void* host_buf;
    /* 0x1C */ char pad1C[4];
    /* 0x20 */ s32 host_size_low;
    /* 0x24 */ char pad24[4];
    /* 0x28 */ s64 host_sector;
    /* 0x30 */ s32 fd;
    /* 0x34 */ s32 error;
} SRD_OBJ;

typedef SRD_OBJ *SRD;

extern s32 volatile srd_debug_rdbg_cnt;
extern s32 volatile srd_debug_rded_cnt;

void SRD_SetHistory(Sint32 arg0);
Sint32 SRD_SceRead(Sint32 fd, void *buf, Sint32 nbyte);
Sint32 SRD_SceIoctl(Sint32 fd, Sint32 req, void *arg2);
void srd_wait_hst(SRD srd);
Sint64 SRD_SceLseek(Sint32 fd, Sint64 offset, Sint32 whence);

/* Does one round of work on a read from a file on the developer's computer. This copy is written as one list of
   numbered steps to pick from; the steps are the same as in the other copy. In: `srd`, the request record.
   Name: CRI's, from Monster Hunter's symbol list. The file reader's regular work calls it (SRD_ExecServer) while a read
   from the developer's computer is going on.
   Games: File 2 only.
   Versions: Japanese. */
// src: DECOMPME gP4sD.c srd_exec_hst
void srd_exec_hst(SRD srd) {
    s32 executing;
    s64 offset;

    /* Step 1. Asked to give up: a read in flight is waited out; any other request is simply dropped. */
    if (srd->abort_request == 1) {
        switch (srd->stat) {
        case 0:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            break;

        case 2:
            srd_wait_hst(srd);
            srd->stat = 0;
            srd_debug_rded_cnt += 1;
            /* fallthrough */

        case 1:
        case 3:
        case 9:
            srd->stat = 0;
            break;
        }

        srd->abort_request = 0;
    }

    /* Step 2. A request waiting to start: move to the place in the file (blocks of 2,048 bytes) and start the read. */
    switch (srd->stat) {
    case 1:
        SRD_SetHistory(0x2000);
        offset = SRD_SceLseek(srd->fd, (srd->host_sector << 11), 0);
        SRD_SetHistory(0x2001);

        if (offset < 0) {
            srd->stat = 9;
            srd->error = offset;
        }

        SRD_SetHistory(0x2100);
        offset = SRD_SceRead(srd->fd, srd->host_buf, srd->host_size_low);
        SRD_SetHistory(0x2101);

        if (offset >= 0) {
            srd->stat = 2;
            srd_debug_rdbg_cnt += 1;
        } else {
            srd->stat = 9;
            srd->error = offset;
        }

        break;
    }

    /* Step 3. A read in flight: ask the file's device whether it has finished, and mark the request done or failed. */
    switch (srd->stat) {
    case 2:
        SRD_SetHistory(0x2200);

        if (SRD_SceIoctl(srd->fd, 1, &executing) < 0) {
            SRD_SetHistory(0x2201);
            srd->stat = 9;
            srd->error = -1;
        } else {
            SRD_SetHistory(0x2202);

            if (executing == 0) {
                srd->stat = 3;
                srd_debug_rded_cnt += 1;
            }
        }

        break;
    }
}
