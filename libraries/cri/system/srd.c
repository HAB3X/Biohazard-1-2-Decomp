// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > system > srd.c */
/* CRI sector reader (SRD): the one read request at a time, from the disc or from the host PC, and the checks around
   Sony's file calls.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/srd.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define SVM_LockDev SVM_LockRsc
#define SVM_UnlockDev SVM_UnlockRsc
#include "cri/string_2.h"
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

extern SrdObj srd_obj;
extern char *volatile srd_build;
extern int srd_enter_fg;
extern volatile int srd_dvd_exec_locked;
extern volatile int srd_hst_exec_locked;
extern volatile int srd_geterror_locked;
extern volatile int srd_geterror_call;
extern volatile unsigned int srd_wait_svr_cnt;
extern volatile int srd_debug_geterror;
extern volatile int srd_debug_rdbg_cnt;
extern volatile int srd_debug_rded_cnt;
extern volatile int srd_create_cnt;
extern int srd_destroy_cnt;
extern volatile int srd_history_pre;
extern volatile int srd_history;
extern int srd_filesystem64;
extern int srd_host_lock;
int srd_check_dvd_error(SrdObj *srd);

extern char D_0021E1D0[];
extern char D_0021E0E8[];
extern char D_0021E128[];
extern char D_0021E148[];
extern char D_0021E168[];
extern char D_0021E188[];
extern char D_0021E248[];
extern char D_0021E278[];
extern char D_0021E288[];
extern char D_0021E2A8[];
extern char D_0021E2C8[];
extern char D_0021E2E8[];
extern char D_0021E308[];
extern char D_0021E328[];
extern char D_0021E348[];
extern char D_0021E368[];
extern char D_0021E380[];
extern char D_0021E3A0[];
extern char D_0021E3C0[];
extern char D_0021E3E0[];
extern char D_0021E400[];
extern char D_0021E420[];
void srd_exec_hst(SrdObj *srd);

/* Clears the disc reader's one request record.
   Name: CRI's, from Monster Hunter's symbol list. SRD_Create and SRD_Destroy call it, whenever CRI's file reader loads
   a sound or movie file from the disc.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/srd.c srd_reset_obj
void srd_reset_obj(void) {
    srd_build; /* Reads the version text's address and does nothing with it; the original program has this read. */
    memset(&srd_obj, 0, sizeof(srd_obj));
}

/* Takes the disc reader's one request record. (The reader fetches blocks of the disc for CRI's sound and movie files
   without making the game wait.) Out: the record, or 0 when it is already taken.
   Name: CRI's, from Monster Hunter's symbol list. The disc and host file readers call it at the start of each read
   (dvCiReqRd, htCiReqRd), whenever CRI's file reader loads a sound or movie file from the disc.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/srd.c SRD_Create
SrdObj *SRD_Create(void) {
    SrdObj *srd = 0;

    SVM_LockVar();
    if (srd_obj.used == 0) {
        srd_reset_obj();
        srd_obj.used = 1;
        srd_obj.stat = 0;
        srd_obj.mode = -1;
        srd_obj.abort_request = 0;
        srd_create_cnt++;
        srd = &srd_obj;
    }
    SVM_UnlockVar();
    return srd;
}

/* Gives the disc reader's request record back. It complains on the developers' console when handed a different record
   or when a read is still going on.
   Name: CRI's, from Monster Hunter's symbol list. The disc and host file readers call it at the end of each read,
   whenever CRI's file reader loads a sound or movie file from the disc.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/srd.c SRD_Destroy
void SRD_Destroy(SrdObj *h) {
    SVM_LockVar();
    if (h != &srd_obj) {
        scePrintf(D_0021E0E8 /* "SRD: SRD_Destroy, invalidate srd handle. hn=%0x, srd_obj=%08x\r\n" */, h, &srd_obj);
    } else {
        if (h->stat != 0 && h->stat != 3 && h->stat != 9) {
            scePrintf(D_0021E128 /* "SRD: invalid SRD_Destroy.\r\n" */);
        }
        srd_reset_obj();
        srd_obj.used = 0;
        srd_destroy_cnt++;
    }
    SVM_UnlockVar();
}

/* Asks the disc reader to read blocks from the game disc. The read itself is started later by the reader's regular
   round. In: `srd`, the request record; `lsn`, the first block (a block, or sector, is 2,048 bytes of the disc);
   `sectors`, how many; `buf`, where to put them; `mode`, the drive's read settings. Out: 1 when the request was taken;
   0 when the drive or the record is busy.
   Name: CRI's, from Monster Hunter's symbol list. The disc file reader calls it for each read (dvCiReqRd), whenever
   CRI's file reader loads a sound or movie file from the disc.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/srd.c SRD_ReqRdDvd
int SRD_ReqRdDvd(SrdObj *srd, int lsn, int sectors, void *buf, sceCdRMode *mode) {
    int ret;
    int busy;

    ret = 0;
    SRD_SetHistory(0x1200);
    busy = sceCdSync(1);
    SRD_SetHistory(0x1201);
    if (busy == 1) {
        return 0;
    }
    SVM_LockVar();
    if (srd->stat == 0 || srd->stat == 3 || srd->stat == 9) {
        srd->devtype = 1;
        srd->stat = 1;
        srd->lsn = lsn;
        srd->rmode = *mode;
        srd->sectors = sectors;
        srd->buf = buf;
        srd->abort_request = 0;
        ret = 1;
    }
    SVM_UnlockVar();
    return ret;
}

/* Asks the disc reader to read from an open file on the developer's computer in place of the disc. In: `srd`, the
   request record; `fd`, the file; `sector`, `size`, where and how much; `buf`, where to put it. Out: 1 when taken; 0
   when the record is busy.
   Name: CRI's, from Monster Hunter's symbol list. CRI's reader for files on the developer's computer calls it (htci.c).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/srd.c SRD_ReqRdHst
int SRD_ReqRdHst(SrdObj *srd, int fd, long long sector, long long size, void *buf) {
    int queued = 0;

    SVM_LockVar();
    if (srd->stat == 0 || srd->stat == 3 || srd->stat == 9) {
        srd->devtype = 2;
        srd->stat = 1;
        srd->fd = fd;
        srd->host_buf = buf;
        srd->host_size = size;
        srd->host_sector = sector;
        srd->abort_request = 0;
        queued = 1;
    }
    SVM_UnlockVar();
    return queued;
}

/* Gives the state of the read request: 0 none, 1 asked for, 2 reading, 3 done, 9 failed.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/srd.c SRD_GetStat
char SRD_GetStat(SrdObj *srd) {
    return srd->stat;
}

/* Waits a very short while: 512 turns of an empty counting loop, a tiny fraction of a second.
   Name: CRI's, from Monster Hunter's symbol list. SRD_WaitComplete and srd_wait_hst use it between checks.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/srd.c srd_wait
void srd_wait(void) {
    int i;

    for (i = 0x3FFF; i > -1; i -= 32) {
    }
}

/* Waits until the disc drive has finished what it is doing.
   Name: CRI's, from Monster Hunter's symbol list. SRD_WaitComplete calls it when the game has to wait for a disc read
   to end.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/srd.c srd_wait_dvd
void srd_wait_dvd(SrdObj *srd) {
    SRD_SetHistory(0x1300);
    sceCdSync(0);
    SRD_SetHistory(0x1301);
}

/* Waits until a read from a file on the developer's computer has ended. (Development consoles could read files from a
   connected computer in place of the disc.) In: `srd`, the reader. It asks the file system again and again; an error
   is stored in the reader, and after 36,865 rounds (0x9000 + 1) it gives up with a message. SRD_WaitComplete and
   srd_exec_hst call it; a retail disc never reads from a computer, so players never wait here.
   Name: from Digimon World 4's decomp; the game's own text has it too ("srd_wait_hst timeout").
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/srd.c srd_wait_hst
void srd_wait_hst(SrdObj *srd) {
    int busy;
    int ret;
    int count;

    busy = 1;
    count = 0;
    for (;;) {
        if (busy != 1) { /* the file system said the read is over */
            return;
        }
        /* Ask the file system (request 1: "still busy?"); the two marks before and after record in
           srd_history where the reader was, so developers can see where it hung. */
        SRD_SetHistory(0x1100);
        ret = SRD_SceIoctl(srd->fd, 1, &busy);
        SRD_SetHistory(0x1101);
        if (ret < 0) { /* the ask failed: state 9 (ended with an error) and the error number kept */
            srd->stat = 9;
            srd->error = ret;
            return;
        }
        srd_wait(); /* a short pause before asking again */
        if (++count > 0x9000) {
            scePrintf(D_0021E148 /* "SRD: srd_wait_hst timeout.\r\n" */);
            return;
        }
    }
}

/* Waits until the read in progress is done, and marks the request as done. In: `h`, the request record.
   Name: CRI's, from Monster Hunter's symbol list. The disc file reader calls it when it must wait for a read to end
   (dvCiReqRd).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/srd.c SRD_WaitComplete
void SRD_WaitComplete(SrdObj *h) {
    short i;
    int stat;
    SrdObj *srd;

    /* Step 1. Take the reader's "at work" mark, so the regular round stays out; try up to 1,000 times. */
    for (i = 0; i < 1000; i++) {
        SVM_Lock();
        if (srd_enter_fg == 1) {
            SVM_Unlock();
            srd_wait();
            continue;
        }
        srd_enter_fg = 1;
        SVM_Unlock();
        break;
    }
    /* Step 2. If a read is going on, wait for the disc or for the developer's computer, whichever it reads from.
       Unless it failed, mark it done. */
    stat = h->stat;
    if (stat == 2) {
        srd = &srd_obj;
        if (srd->devtype == 1) {
            srd_wait_dvd(h);
        }
        if (srd->devtype == stat) {
            srd_wait_hst(h);
        }
        if (h->stat != 9) {
            h->stat = 3;
            srd_debug_rded_cnt++;
        }
    }
    /* Step 3. Give the mark back. */
    srd_enter_fg = 0;
}

/* Waits until the read in progress is done, for the reader's one request.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/srd.c SRD_WaitCompleteVoid
void SRD_WaitCompleteVoid(void) {
    SRD_WaitComplete(&srd_obj);
}

/* Asks for the read in progress to be given up. The reader's next round carries it out. It complains on the
   developers' console when there is no record or when giving up was already asked for.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/srd.c SRD_Break
void SRD_Break(SrdObj *object) {
    SVM_LockVar();
    if (object == 0) {
        scePrintf(D_0021E168 /* "SRD: SRD_Break handle is NULL\r\n" */);
    } else if (object->abort_request == 1) {
        scePrintf(D_0021E188 /* "SRD: Already Break!\r\n" */);
    } else {
        object->abort_request = 1;
    }
    SVM_UnlockVar();
}

/* Does one round of work on a read from the game disc. In: `srd`, the request record.
   Name: CRI's, from Monster Hunter's symbol list. SRD_ExecServer calls it on each round while a disc read is going on.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/srd.c srd_exec_dvd
void srd_exec_dvd(SrdObj *srd) {
    int busy;
    int result;

    /* Step 1. Asked to give up: a read in flight is stopped at the drive and waited out; a request not yet started,
       done or failed is simply dropped. */
    if (srd->abort_request == 1) {
        switch (srd->stat) {
        case 2:
            SRD_SetHistory(0x1600);
            busy = sceCdBreak();
            SRD_SetHistory(0x1601);
            if (busy == 0) {
                scePrintf(D_0021E1D0 /* "SRD: sceCdBreak is fail. %d\n" */, srd_debug_geterror);
            }
            SRD_SetHistory(0x1700);
            sceCdSync(0);
            SRD_SetHistory(0x1701);
            srd->stat = 0;
            srd_debug_rded_cnt++;
            break;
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
    /* Step 2. A request waiting to start: tell the drive to read. If the drive refuses, the request has failed. */
    if (srd->stat == 1) {
        SRD_SetHistory(0x1800);
        busy = sceCdRead(srd->lsn, srd->sectors, srd->buf, &srd->rmode);
        SRD_SetHistory(0x1801);
        if (busy == 1) {
            srd_debug_rdbg_cnt++;
            srd->stat = 2;
        } else {
            srd->stat = 9;
            srd->error = -1;
        }
    }
    /* Step 3. A read in flight: ask whether the drive has finished, and check for a drive error. Finished: mark the
       request done, or failed. */
    if (srd->stat == 2) {
        SRD_SetHistory(0x1900);
        busy = sceCdSync(1);
        SRD_SetHistory(0x1901);
        result = srd_check_dvd_error(srd);
        if (busy == 0) {
            srd->stat = (result == 1) ? 9 : 3;
            srd_debug_rded_cnt++;
        }
    }
}

/* Says whether the disc reader's round is running right now.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/srd.c SRD_IsExecute
int SRD_IsExecute(void) {
    return srd_enter_fg;
}

/* Does one round of work on the disc reader's request, unless a round is already running. Two switches
   (SRD_LockedForDvdExec, SRD_LockedForHstExec) can make a round hold the device lock: a mark that stops other parts of
   the program using the disc drive or the developer's computer at the same time.
   Name: CRI's, from Monster Hunter's symbol list. The sound file server (ADXT_ExecFsSvr) and the file readers call it,
   many times a second while the game loads sound or movie files.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/srd.c SRD_ExecServer
void SRD_ExecServer(void) {
    SrdObj *srd = &srd_obj;

    if (SVM_TestAndSet(&srd_enter_fg) == 0) {
        return;
    }
    if (srd->devtype == 1) {
        if (srd_dvd_exec_locked == 1) {
            SVM_LockDev();
        }
        srd_exec_dvd(srd);
        if (srd_dvd_exec_locked == 1) {
            SVM_UnlockDev();
        }
    }
    if (srd->devtype == 2) {
        if (srd_hst_exec_locked == 1) {
            SVM_LockDev();
        }
        srd_exec_hst(srd);
        if (srd_hst_exec_locked == 1) {
            SVM_UnlockDev();
        }
    }
    srd_enter_fg = 0;
}

/* Says where the last request reads from: 1 the game disc, 2 the developer's computer.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/srd.c SRD_GetDevTypeNow
signed char SRD_GetDevTypeNow(void) {
    return srd_obj.devtype;
}

/* Gives the error number of the last request.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/srd.c SRD_GetErrCode
int SRD_GetErrCode(void) {
    return srd_obj.error;
}

/* Waits until the disc reader's round is not running, by counting. It gives up with a message after what the library
   takes to be about ten seconds.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/srd.c SRD_WaitForExecServer
void SRD_WaitForExecServer(void) {
    srd_wait_svr_cnt = 0;
    while (srd_enter_fg == 1) {
        srd_wait_svr_cnt++;
        if (srd_wait_svr_cnt > 0x19640000) {
            scePrintf(D_0021E248 /* "SRD: SRD_WaitForExecServer timeout.(10sec)\n" */);
            break;
        }
    }
}

/* Sets the switch for whether a round on the game disc holds the device lock. It waits for a running round to end
   first.
   Name: CRI's, from Monster Hunter's symbol list. No code calls it by name.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/srd.c SRD_LockedForDvdExec
void SRD_LockedForDvdExec(int value) {
    SRD_WaitForExecServer();
    srd_dvd_exec_locked = (signed char)value;
}

/* Sets the switch for whether a round on the developer's computer holds the device lock. It waits for a running round
   to end first.
   Name: CRI's, from Monster Hunter's symbol list. No code calls it by name.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/srd.c SRD_LockedForHstExec
void SRD_LockedForHstExec(int value) {
    SRD_WaitForExecServer();
    srd_hst_exec_locked = (char)value;
}

/* Sets the switch for whether asking the drive for its error holds the lock. It waits for a running round to end
   first.
   Name: CRI's, from Monster Hunter's symbol list. No code calls it by name.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/srd.c SRD_LockedForGetError
void SRD_LockedForGetError(int value) {
    SRD_WaitForExecServer();
    srd_geterror_locked = (char)value;
}

/* Sets the switch for whether the drive is asked for its error at all. It waits for a running round to end first.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/srd.c SRD_CallForGetError
void SRD_CallForGetError(int value) {
    SRD_WaitForExecServer();
    srd_geterror_call = (char)value;
}

/* Marks the disc reader's request as failed.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/srd.c SRD_SetError
void SRD_SetError(void) {
    srd_obj.stat = 9;
}

/* Says whether the disc drive is busy. Out: 1 when it is.
   Name: CRI's, from Monster Hunter's symbol list. SRD_GetReadStatus asks it, for the developers' status print
   (SRD_DebugPrint).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/srd.c SRD_GetReadStatusDvd
int SRD_GetReadStatusDvd(void) {
    int busy;

    SRD_SetHistory(0x2300);
    busy = sceCdSync(1);
    SRD_SetHistory(0x2301);
    return busy;
}

/* Says whether a read from the developer's computer is still going on. Out: 1 when it is.
   Name: CRI's, from Monster Hunter's symbol list. SRD_GetReadStatus asks it, for the developers' status print
   (SRD_DebugPrint).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/srd.c SRD_GetReadStatusHost
int SRD_GetReadStatusHost(void) {
    int status;

    if (srd_obj.stat == 2) {
        SVM_Lock();
        SRD_SetHistory(0x2400);
        if (SRD_SceIoctl(srd_obj.fd, 1, &status) < 0) {
            SRD_SetHistory(0x2401);
        } else {
            SRD_SetHistory(0x2402);
            if (status != 0) {
                SVM_Unlock();
                return 1;
            }
        }
        SVM_Unlock();
    }
    return 0;
}

/* Says whether a read is going on: 2 from the game disc, 1 from the developer's computer, 0 none.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/srd.c SRD_GetReadStatus
int SRD_GetReadStatus(void) {
    if (srd_obj.devtype == 1) {
        return SRD_GetReadStatusDvd() * 2;
    }
    if (srd_obj.devtype == 2) {
        return SRD_GetReadStatusHost();
    }
    return 0;
}

/* Prints the disc reader's state for developers: whether a round is running, the last error, the request's state and
   where it reads from. Out: 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/srd.c SRD_DebugPrint
int SRD_DebugPrint(void) {
    scePrintf(D_0021E278 /* "SRD: SRD Info.\n" */);
    scePrintf(D_0021E288 /* " srd_enter_fg       = %d\n" */, srd_enter_fg);
    scePrintf(D_0021E2A8 /* " srd_debug_geterror = %d\n" */, srd_debug_geterror);
    scePrintf(D_0021E2C8 /* " srd_obj.stat       = %d\n" */, srd_obj.stat);
    if (srd_obj.devtype == 1) {
        scePrintf(D_0021E2E8 /* " srd_obj.devtype    = DVD\n" */);
    }
    if (srd_obj.devtype == 2) {
        scePrintf(D_0021E308 /* " srd_obj.devtype    = HOST\n" */);
    }
    scePrintf(D_0021E328 /* " Read Status(DVD=2/HST=1) = %d\n" */, SRD_GetReadStatus());
    return 0;
}

/* Gives how many reads have ended since the reader started. A developers' counter.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/srd.c SRD_GetReadEndCount
int SRD_GetReadEndCount(void) {
    return srd_debug_rded_cnt;
}

/* Gives how many reads have begun since the disc reader started. A developers' counter.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/srd.c SRD_GetReadBeginCount
int SRD_GetReadBeginCount(void) {
    return srd_debug_rdbg_cnt;
}

/* Notes a number that stands for a place in the disc reader's code, keeping the one before it. If the console hangs in
   a disc call, developers can see from the two numbers which call it was.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/srd.c SRD_SetHistory
void SRD_SetHistory(int value) {
    srd_history_pre = srd_history;
    srd_history = value;
}

/* Gives the place number noted last by SRD_SetHistory.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/srd.c SRD_GetHistory
int SRD_GetHistory(void) {
    return srd_history;
}

/* Sets whether positions in files on the developer's computer are kept in the larger number size (one that holds
   positions past 2 gigabytes, for bigger files).
   Name: CRI's, from Monster Hunter's symbol list. CRI's reader for files on the developer's computer calls it (htci.c).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/srd.c SRD_SetFilesystem64
void SRD_SetFilesystem64(int mode) {
    srd_filesystem64 = mode;
    if (mode == 1) {
        scePrintf(D_0021E348 /* "SRD: 64bit Host filesystem.\r\n" */);
    }
}

/* Says whether positions in files on the developer's computer are kept in the larger number size (see
   SRD_SetFilesystem64).
   Name: CRI's, from Monster Hunter's symbol list. CRI's reader for files on the developer's computer calls it (htci.c).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/srd.c SRD_GetFilesystem64
int SRD_GetFilesystem64(void) {
    return srd_filesystem64;
}

/* Sets whether calls to the developer's computer hold the device lock (see SRD_ExecServer): it sets both that switch
   and the switch for the reader's own rounds on the computer. When switched on, it prints "SRD: Enable HostLock" for
   developers.
   Name: CRI's, from Monster Hunter's symbol list. CRI's reader for files on the developer's computer calls it (htci.c).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/srd.c SRD_SetLockHost
void SRD_SetLockHost(int value) {
    srd_hst_exec_locked = (char)value;
    srd_host_lock = srd_hst_exec_locked;
    if (value == 1) {
        scePrintf(D_0021E368 /* "SRD: Enable HostLock\r\n" */);
    }
}

/* Says whether calls to the developer's computer hold the device lock.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/srd.c SRD_GetLockHost
int SRD_GetLockHost(void) {
    return srd_host_lock;
}

/* Takes the device lock, if the switch says calls to the developer's computer hold it.
   Name: CRI's, from Monster Hunter's symbol list. The file calls below (SRD_SceOpen, SRD_SceRead and the others) use it
   around each call.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/srd.c srd_sw_lock
void srd_sw_lock(void) {
    if (srd_host_lock == 1) {
        SVM_LockDev();
    }
}

/* Gives the device lock back, if srd_sw_lock took it.
   Name: CRI's, from Monster Hunter's symbol list. The file calls below (SRD_SceOpen, SRD_SceRead and the others) use it
   around each call.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/srd.c srd_sw_unlock
void srd_sw_unlock(void) {
    if (srd_host_lock == 1) {
        SVM_UnlockDev();
    }
}

/* Moves the disc drive's reading head to a block ahead of time, so a later read there starts sooner. In: `lsn`, the
   block. Out: 0 when done, or when the reader's round was running and nothing was done; otherwise the drive's error
   number.
   Name: CRI's, from Monster Hunter's symbol list. The disc file reader calls it (dvCiSetSeekPos) to get ready for a
   read it knows is coming.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/srd.c SRD_SetDvdSeekPos
int SRD_SetDvdSeekPos(int lsn) {
    int ok;
    int err;
    int ret;

    ret = SVM_TestAndSet(&srd_enter_fg);
    err = 0;
    if (ret != 0) {
        SRD_SetHistory(0x9600);
        ok = sceCdSeek(lsn);
        SRD_SetHistory(0x9601);
        if (ok == 0) {
            err = sceCdGetError();
        }
        srd_enter_fg = 0;
        ret = err;
    }
    return ret;
}

/* Moves the position in a file through Sony's file call (the 64-bit one when that is switched on), holding the device
   lock if set to, and printing a message for developers on an error. Out: the new position, or a negative error.
   Name: CRI's, from Monster Hunter's symbol list. CRI's reader for files on the developer's computer calls it (htci.c).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/srd.c SRD_SceLseek
long long SRD_SceLseek(int fd, long long offset, int whence) {
    long long ret;

    srd_sw_lock();
    if (srd_filesystem64 == 1) {
        ret = sceLseek64(fd, offset, whence);
        if (ret < 0) {
            scePrintf(D_0021E380 /* "SRD: sceLseek64 error = %d\r\n" */, ret);
        }
    } else {
        ret = sceLseek(fd, offset, whence);
        if (ret < 0) {
            scePrintf(D_0021E3A0 /* "SRD: sceLseek error = %d\r\n" */, ret);
        }
    }
    srd_sw_unlock();
    return ret;
}

/* Makes a special request of a file's device through Sony's call, holding the device lock if set to, and printing a
   message for developers on an error.
   Name: CRI's, from Monster Hunter's symbol list. CRI's reader for files on the developer's computer calls it (htci.c).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/srd.c SRD_SceIoctl
int SRD_SceIoctl(int fd, int cmd, int *result) {
    int ret;

    srd_sw_lock();
    ret = sceIoctl(fd, cmd, result);
    if (ret < 0) {
        scePrintf(D_0021E3C0 /* "SRD: sceIoctl error = %d\r\n" */, ret);
    }
    srd_sw_unlock();
    return ret;
}

/* Opens a file through Sony's call, holding the device lock if set to, and printing a message for developers on an
   error. Out: the file number, or a negative error.
   Name: CRI's, from Monster Hunter's symbol list. CRI's reader for files on the developer's computer calls it (htci.c).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/srd.c SRD_SceOpen
int SRD_SceOpen(const char *name, int flags) {
    int ret;

    srd_sw_lock();
    ret = sceOpen(name, flags);
    if (ret < 0) {
        scePrintf(D_0021E3E0 /* "SRD: sceOpen error = %d\r\n" */, ret);
    }
    srd_sw_unlock();
    return ret;
}

/* Closes a file through Sony's call, holding the device lock if set to, and printing a message for developers on an
   error.
   Name: CRI's, from Monster Hunter's symbol list. CRI's reader for files on the developer's computer calls it (htci.c).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/srd.c SRD_SceClose
int SRD_SceClose(int fd) {
    int ret;

    srd_sw_lock();
    ret = sceClose(fd);
    if (ret < 0) {
        scePrintf(D_0021E400 /* "SRD: sceClose error = %d\r\n" */, ret);
    }
    srd_sw_unlock();
    return ret;
}

/* Reads from a file through Sony's call, holding the device lock if set to, and printing a message for developers on
   an error. Out: the bytes read, or a negative error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/srd.c SRD_SceRead
int SRD_SceRead(int fd, void *buf, int size) {
    int ret;

    srd_sw_lock();
    ret = sceRead(fd, buf, size);
    if (ret < 0) {
        scePrintf(D_0021E420 /* "SRD: sceRead error = %d\r\n" */, ret);
    }
    srd_sw_unlock();
    return ret;
}
