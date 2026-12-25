// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > adx > lsc.c */
/* CRI LSC: a list of up to 16 files that are streamed one after another without a gap.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/lsc.c.
   Words used here: a pipe is CRI's queue of data (SJ) between two parts of the library, with two lanes: free room
   (SJ_LIN_FREE) and waiting data (SJ_LIN_DATA); a loop is a stretch of a sound that plays again and again, as music
   does.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/adxstm_ob.h" /* Outbreak's layout */
#include "cri/lsc.h"
#include "cri/string_2.h"
#include "libc/newlib_stdio.h"

enum LscStmStat {
    LSC_STM_STAT_WAIT = 0,
    LSC_STM_STAT_READ = 1,
    LSC_STM_STAT_END = 2
};

typedef struct LscCrs {
    int word[4];
} LscCrs;

void LSC_LockCrs(LscCrs *crs);
void LSC_UnlockCrs(LscCrs *crs);
LscObj *lsc_Alloc(void);
extern char D_0021EF88[];
extern char D_0021EFB8[];

/* Makes a file queue: a list of up to 16 files (or stretches of files) to be read one after another into one pipe
   (CRI's data queue, see the file top), so sounds or movies can follow each other without a gap. Reading carries on
   whenever the pipe's data falls under 80% of its size. In: `sj`, the pipe. Out: the queue, or 0 with an error report
   when no pipe was given or no queue is free. The sound player and the movie player make one each when they make a
   player (ADXT_Create, mwPlyCreateSofdec).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/lsc.c LSC_Create
LscObj *LSC_Create(SfdSj *sj) {
    LscCrs crs;
    LscObj *lsc;
    int size;
    int i;

    if (sj == 0) {
        LSC_CallErrFunc(D_0021EF88 /* "E0001: Illigal parameter=sj (LSC_Create)\n" */);
        return 0;
    }
    /* Lock the pipes so no other thread takes the same free queue meanwhile. */
    LSC_LockCrs(&crs);
    lsc = lsc_Alloc();
    if (lsc == 0) {
        LSC_CallErrFunc(D_0021EFB8 /* "E0002: Not enough instance (LSC_Create)\n" */);
    } else {
        lsc->stat = LSC_STAT_STOP;
        lsc->sj = sj;
        size = sj->vtbl->getNumData(sj, SJ_LIN_FREE) + sj->vtbl->getNumData(sj, SJ_LIN_DATA);
        lsc->flow_max = size;
        lsc->flow_min = size * 8 / 10;
        for (i = LSC_MAX_STM - 1; i >= 0; i--) {
            lsc->stms[i].stat = LSC_STM_STAT_WAIT;
        }
        lsc->used = 1;
    }
    LSC_UnlockCrs(&crs);
    return lsc;
}

/* Stops a file queue and frees it. The sound and movie players call it when they free a player (ADXT_Destroy,
   mwSfdDestroy).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/lsc.c LSC_Destroy
void LSC_Destroy(LscObj *lsc) {
    if (lsc != 0) {
        LSC_Stop(lsc);
        lsc->used = 0;
        memset(lsc, 0, sizeof(LscObj));
    }
}

/* Sets the file reader (ADXSTM, the part that reads one file from the disc into a pipe) a queue uses to read its files.
   The sound and movie players set it when they make a player.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/lsc.c LSC_SetStmHndl
void LSC_SetStmHndl(LscObj *lsc, void *stm) {
    lsc->stm = stm;
}

/* Adds a whole file to the end of a queue: a stretch from block 0 that is 0xFFFFF blocks long (about 2 gigabytes, more
   than any file). Out: the entry's number, or -1 on an error. The sound and movie players pass it on (ADXT_EntryFname,
   mwPlyEntryFname).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/lsc.c LSC_EntryFname
int LSC_EntryFname(LscObj *lsc, const char *fname) {
    return LSC_EntryFileRange(lsc, fname, 0, 0, 0xFFFFF);
}

extern char D_0021EFE8[];
extern char D_0021F010[];

/* Adds a stretch of a file to the end of a queue. In: `lsc`, the queue; `fname`, `dir`, the file (`dir`: the place it
   was found, or 0); `ofst`, `nsct`, where the stretch starts and how long it is, in blocks of 2,048 bytes. Out: the
   entry's number, or -1 when the queue is missing, full (16 entries), or no name was given. The entries sit in a ring:
   after entry 15 comes entry 0 again (`% LSC_MAX_STM`). The sound and movie players call it for parts of a packed
   archive (ADXT_EntryAfs, mwPlyEntryAfs); LSC_EntryFname and the queue itself (to repeat a file) call it too.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/lsc.c LSC_EntryFileRange
int LSC_EntryFileRange(LscObj *lsc, const char *fname, void *dir, int ofst, int nsct) {
    LscStm *stm;
    int last;
    unsigned int len;
    unsigned int i;
    int prev;
    int id;

    if (lsc == 0) {
        LSC_CallErrFunc(D_0021EFE8 /* "E0003: Illigal parameter lsc=NULL\n" */);
        return -1;
    }
    if (lsc->nstm >= LSC_MAX_STM) {
        return -1;
    }
    if (fname == 0) {
        LSC_CallErrFunc(D_0021F010 /* "E0011: Illigal parameter fname=%s\n" */, fname);
        return -1;
    }
    /* Step 1. Number the entry one higher than the last one. */
    last = (lsc->wpos + LSC_MAX_STM - 1) % LSC_MAX_STM;
    stm = &lsc->stms[lsc->wpos];
    stm->fname = fname;
    prev = lsc->stms[last].id;
    /* After the largest number (0x7FFFFFFF) the numbering starts again at 0. */
    id = 0;
    if (prev != 0x7FFFFFFF) {
        id = prev + 1;
    }
    stm->id = id;
    /* Step 2. Keep where the caller's name text is (not a copy of it) and the sum of its characters, so the queue can
       notice later if the caller's text has changed. */
    len = strlen(fname);
    stm->fname_sum = 0;
    for (i = 0; i < len; i++) {
        stm->fname_sum += (unsigned char)fname[i];
    }
    /* Step 3. Fill in the stretch, mark the entry as waiting, and count it. A queue that was waiting for a file
       starts working. */
    stm->ofst = ofst;
    stm->nsct = nsct;
    stm->rdsct = 0;
    stm->stat = LSC_STM_STAT_WAIT;
    stm->dir = dir;
    lsc->wpos = (lsc->wpos + 1) % LSC_MAX_STM;
    lsc->nstm++;
    if (lsc->stat == LSC_STAT_WAIT) {
        lsc->stat = LSC_STAT_EXEC;
    }
    return id;
}

/* Empties a stopped queue. A missing queue is reported as an error. The sound player passes it on (ADXT_ResetEntry);
   LSC_Stop calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/lsc.c LSC_ResetEntry
void LSC_ResetEntry(LscObj *lsc) {
    if (lsc == 0) {
        LSC_CallErrFunc(D_0021EFE8 /* "E0003: Illigal parameter lsc=NULL\n" */);
        return;
    }
    if (lsc->stat == LSC_STAT_STOP) {
        lsc->wpos = 0;
        lsc->rpos = 0;
        lsc->nstm = 0;
    }
}

/* Starts a queue from its first entry; a queue already running is stopped first, and an empty queue waits for its first
   file. A missing queue is reported as an error. The sound and movie players call it to start gapless play
   (ADXT_StartSeamless, mwPlyStartSeamless).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/lsc.c LSC_Start
void LSC_Start(LscObj *lsc) {
    if (lsc == 0) {
        LSC_CallErrFunc(D_0021EFE8 /* "E0003: Illigal parameter lsc=NULL\n" */);
        return;
    }
    if (lsc->stat != LSC_STAT_STOP) {
        LSC_Stop(lsc);
    }
    if (lsc->nstm > 0) {
        lsc->stat = LSC_STAT_EXEC;
    } else {
        lsc->stat = LSC_STAT_WAIT;
    }
}

/* Stops a queue, the disc read under way included, and empties it. A missing queue is reported as an error. The sound
   and movie players call it when a sound or movie stops or starts again (ADXT_Stop, ADXT_StartFnameLp).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/lsc.c LSC_Stop
void LSC_Stop(LscObj *lsc) {
    if (lsc == 0) {
        LSC_CallErrFunc(D_0021EFE8 /* "E0003: Illigal parameter lsc=NULL\n" */);
        return;
    }
    if (lsc->stat != LSC_STAT_STOP) {
        lsc->stat = LSC_STAT_STOP;
        if (lsc->stm != 0 && lsc->reading == 1) {
            ADXSTM_Stop(lsc->stm);
            lsc->reading = 0;
        }
        lsc->stm_size = 0;
        LSC_ResetEntry(lsc);
        lsc->errcnt = 0;
    }
}

extern char D_0021F058[];

/* Says whether the entry with a given number is waiting (0), being read (1) or finished (2). -1 with an error report
   when the queue is missing or has no such entry. The movie player passes it on (MWSFLSC_GetStmStat).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/lsc.c LSC_GetStmStat
int LSC_GetStmStat(LscObj *lsc, int id) {
    int i;

    if (lsc == 0) {
        LSC_CallErrFunc(D_0021EFE8 /* "E0003: Illigal parameter lsc=NULL\n" */);
        return -1;
    }
    for (i = 0; i < LSC_MAX_STM; i++) {
        if (lsc->stms[i].id == id) {
            break;
        }
    }
    if (i == LSC_MAX_STM) {
        LSC_CallErrFunc(D_0021F058 /* "E0012: Can not find stream ID =%d\n" */, id);
        return -1;
    }
    return lsc->stms[i].stat;
}

/* Gives how many blocks (2,048 bytes each) have been read of the entry with a given number. Out: the count; 0 with an
   error report when the queue is missing or has no such entry. The movie player passes it on (MWSFLSC_GetStmRdSct).
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   How the games differ: File 2 also has its own copy in func_0013CF80_f2.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/lsc.c LSC_GetStmRdSct
int LSC_GetStmRdSct(LscObj *lsc, int id) {
    int i;

    if (lsc == 0) {
        LSC_CallErrFunc(D_0021EFE8 /* "E0003: Illigal parameter lsc=NULL\n" */);
        return 0;
    }
    for (i = 0; i < LSC_MAX_STM; i++) {
        if (lsc->stms[i].id == id) {
            break;
        }
    }
    if (i == LSC_MAX_STM) {
        LSC_CallErrFunc(D_0021F058 /* "E0012: Can not find stream ID =%d\n" */, id);
        return 0;
    }
    return lsc->stms[i].rdsct;
}

extern char D_0021F080[];

/* Sets how little data, in bytes, may be left in a queue's pipe before reading carries on. A missing queue or a value
   outside the pipe's size is reported as an error. The sound and movie players set it when they start gapless play.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/lsc.c LSC_SetFlowLimit
void LSC_SetFlowLimit(LscObj *lsc, int min) {
    if (lsc == 0) {
        LSC_CallErrFunc(D_0021EFE8 /* "E0003: Illigal parameter lsc=NULL\n" */);
        return;
    }
    if (min < 0 || lsc->flow_max < min) {
        LSC_CallErrFunc(D_0021F080 /* "E0010: Illigal parameter min=%d\n" */, min);
        return;
    }
    lsc->flow_min = min;
}

/* Gives how little data, in bytes, may be left in a queue's pipe before reading carries on. -1 with an error report
   when the queue is missing. Called only from code not yet turned into C (asm).
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   How the games differ: File 2 also has its own copy in func_0013D080_f2.c.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/lsc.c LSC_GetFlowLimit
int LSC_GetFlowLimit(LscObj *lsc) {
    if (lsc == 0) {
        LSC_CallErrFunc(D_0021EFE8 /* "E0003: Illigal parameter lsc=NULL\n" */);
        return -1;
    }
    return lsc->flow_min;
}

extern LscStatFunc lsc_stat_func;
extern void *lsc_stat_obj;
extern void *lsc_stat_usr;
extern LscErrFunc lsc_err_func;
extern void *lsc_err_obj;
char lsc_err_msg[256] = {0};

/* Stores the function called when a queue runs out of files; `obj` and `usr` are two values of the caller's own handed
   back with each call; 0 for `func` removes it. No code in either game calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/lsc.c LSC_EntryChgStatFunc
void LSC_EntryChgStatFunc(LscStatFunc func, void *obj, void *usr) {
    if (func == 0) {
        lsc_stat_func = 0;
        lsc_stat_obj = 0;
        lsc_stat_usr = 0;
        return;
    }
    lsc_stat_func = func;
    lsc_stat_obj = obj;
    lsc_stat_usr = usr;
}

/* Calls the "out of files" function stored by LSC_EntryChgStatFunc, if there is one. lsc_StatEnd calls it when a
   queue's last file is done.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/lsc.c LSC_CallStatFunc
void LSC_CallStatFunc(void) {
    if (lsc_stat_func != 0) {
        lsc_stat_func(lsc_stat_obj, lsc_stat_usr);
    }
}

/* Sets whether each file goes back to the end of the queue when it is done (`loop` 1), so the queue repeats for ever. A
   missing queue is reported as an error. The sound and movie players pass it on (ADXT_SetSeamlessLp, mwPlySetLpFlg).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/lsc.c LSC_SetLpFlg
void LSC_SetLpFlg(LscObj *lsc, int loop) {
    if (lsc == 0) {
        LSC_CallErrFunc(D_0021EFE8 /* "E0003: Illigal parameter lsc=NULL\n" */);
        return;
    }
    lsc->loop = loop;
}

/* Gives back the lock on the pipes (SJCRS, the lock that stops other threads from changing a pipe meanwhile), taken by
   LSC_LockCrs. LSC_Create and LSC_Init call it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/lsc.c LSC_UnlockCrs
void LSC_UnlockCrs(LscCrs *crs) {
    SJCRS_Unlock();
}

/* Stores the function the file queues report errors to, and `obj`, a value of the caller's own handed back with each
   call; 0 removes it. The sound and movie players set it when they start (ADXT_Init, mwPlyInitSfdFx).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/lsc.c LSC_EntryErrFunc
void LSC_EntryErrFunc(LscErrFunc func, void *obj) {
    if (func == 0) {
        lsc_err_func = 0;
        lsc_err_obj = 0;
        return;
    }
    lsc_err_func = func;
    lsc_err_obj = obj;
}

/* Builds an error message from a pattern with places for values ("%d" for a number, "%s" for a text) and the values,
   and hands it to the error function the game stored. The queue calls it for every error it finds.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/lsc.c LSC_CallErrFunc
void LSC_CallErrFunc(const char *format, ...) {
    va_list args;

    va_start(args, format);
    vsprintf(lsc_err_msg, format, args);
    va_end(args);
    if (lsc_err_func != 0) {
        lsc_err_func(lsc_err_obj, lsc_err_msg);
    }
}

/* Would add the queues' regular work to CRI's list of jobs it runs over and over (see svm.c); empty in this build,
   as the sound library's background job runs the queues itself (LSC_ExecServer). LSC_Init calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/lsc.c lsc_EntrySvrInt
void lsc_EntrySvrInt(void) {
}

/* Would take the queues' regular work out of CRI's list of jobs it runs over and over; empty in this build. LSC_Finish
   calls it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/lsc.c lsc_DeleteSvrInt
void lsc_DeleteSvrInt(void) {
}

extern char D_0021F0D8[]; /* "E0013: '%s' is different from entry file name.(LSC_ExecServer)\n" */

/* Starts reading a queue's next file. It first stops the file reader and lets go of the file before; then the reader is
   pointed at the entry's stretch and started. If the file name's text has changed since the entry was added (its sum of
   characters differs), the error "'name' is different from entry file name" is reported and nothing is read.
   lsc_ExecHndl runs it while a queue waits for its next file.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/lsc.c lsc_StatWait
void lsc_StatWait(LscObj *lsc) {
    LscStm *stm = &lsc->stms[lsc->rpos];
    const char *fname;
    unsigned int len;
    unsigned int i;
    int sum;

    if (lsc->nstm <= 0) {
        return;
    }
    /* Stop the reader and let go of the file before, then check the name text is unchanged. */
    ADXSTM_StopNw(lsc->stm);
    ADXSTM_ReleaseFileNw(lsc->stm);
    fname = stm->fname;
    len = strlen(fname);
    sum = 0;
    for (i = 0; i < len; i++) {
        sum += (unsigned char)fname[i];
    }
    if (sum != stm->fname_sum) {
        LSC_CallErrFunc(D_0021F0D8, stm->fname);
        return;
    }
    ADXSTM_BindFileNw(lsc->stm, stm->fname, stm->dir, stm->ofst, stm->nsct);
    ADXSTM_SetEos(lsc->stm, stm->nsct);
    lsc->stm_size = stm->nsct;
    stm->rdsct = 0;
    lsc->reading = 0;
    ADXSTM_SetBufSize(lsc->stm, lsc->flow_min, lsc->flow_max);
    ADXSTM_Seek(lsc->stm, 0);
    ADXSTM_Start(lsc->stm);
    lsc->reading = 1;
    stm->stat = LSC_STM_STAT_READ;
}

/* Moves a queue on when a file is done: steps to the next entry, calls the "out of files" function when none are left,
   and, when the queue repeats, adds the finished file again at the end. lsc_ExecHndl runs it.
   Name: from Capcom Fighting Evolution's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/lsc.c lsc_StatEnd
void lsc_StatEnd(LscObj *lsc) {
    const char *fname = 0;
    void *dir = 0;
    int ofst = 0;
    int nsct = 0;
    LscStm *stm;

    if (lsc->stm == 0) {
        return;
    }
    if (lsc->loop == 1) {
        stm = &lsc->stms[lsc->rpos];
        fname = stm->fname;
        dir = stm->dir;
        ofst = stm->ofst;
        nsct = stm->nsct;
    }
    lsc->rpos = (lsc->rpos + 1) % LSC_MAX_STM;
    if (--lsc->nstm <= 0) {
        LSC_CallStatFunc();
        lsc->stat = LSC_STAT_WAIT;
    }
    if (lsc->loop == 1) {
        LSC_EntryFileRange(lsc, fname, dir, ofst, nsct);
    }
}

extern char D_0021F118[];

/* Follows a file that is being read: notes how many blocks have come, marks the entry finished when the reader is done,
   and marks the queue failed on a read error. A queue with no file reader is reported as an error ("lsc->fp=NULL").
   lsc_ExecHndl runs it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/lsc.c lsc_StatRead
void lsc_StatRead(LscObj *lsc) {
    LscStm *stm;
    int stat;

    if (lsc->stm == 0) {
        LSC_CallErrFunc(D_0021F118 /* "E0007: lsc->fp=NULL\n" */);
        return;
    }
    stm = &lsc->stms[lsc->rpos];
    stat = ADXSTM_GetStat(lsc->stm);
    if (stat == ADXSTM_STAT_ERROR) {
        lsc->stat = LSC_STAT_ERROR;
    } else if (stat == ADXSTM_STAT_READ) {
        stm->rdsct = ADXSTM_Tell(lsc->stm);
    } else if (stat == ADXSTM_STAT_READEND) {
        stm->rdsct = lsc->stm_size;
        stm->stat = LSC_STM_STAT_END;
    }
}

/* Does one pass of work for a queue that is running (not stopped, waiting or failed), has entries, and is not paused
   (`pause` 1 is paused), by the present entry's state: being read, finished, or waiting to start. One pass can go
   through all three. LSC_ExecServer runs it for every queue, over and over while files are read.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/lsc.c lsc_ExecHndl
void lsc_ExecHndl(LscObj *lsc) {
    if (lsc->pause != 1 && lsc->stat == LSC_STAT_EXEC && lsc->nstm > 0) {
        if (lsc->stms[lsc->rpos].stat == LSC_STM_STAT_READ) {
            lsc_StatRead(lsc);
        }
        if (lsc->stms[lsc->rpos].stat == LSC_STM_STAT_END) {
            lsc_StatEnd(lsc);
        }
        if (lsc->stms[lsc->rpos].stat == LSC_STM_STAT_WAIT) {
            lsc_StatWait(lsc);
        }
    }
}
