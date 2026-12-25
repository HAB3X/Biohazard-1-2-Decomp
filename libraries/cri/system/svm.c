// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > system > svm.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/svm.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define svm_cberr svm_err_func
#define svm_cblock svm_lock_func
#define svm_cbunlock svm_unlock_func
#define svm_init_cnt svm_init_level
#define svm_svr_busy svm_svr_exec_flag
#define svm_tas_func svm_tas_fptr
#include "cri/string_2.h"
#include "cri/svm.h"
#include "libc/newlib_stdio.h"
#define SVM_SVTYPE_NUM 8
#define SVM_SVR_NUM 6
#define SVM_BDR_NUM 8
#define SVM_ERRMSG_LEN 128

/* The kinds of library lock. The names follow CRI's own function names (MH1's symbol list): SVM_LockSync takes kind 3,
   SVM_LockRsc 4, SVM_LockThrd 5 and SVM_LockEtc 1000. Only the first lock taken sets the kind (svm_lock). */
extern enum SvmLockType {
    SVM_LOCK_NONE = 0,
    SVM_LOCK = 1,
    SVM_LOCK_VAR = 2,
    SVM_LOCK_SYNC = 3,
    SVM_LOCK_RSC = 4,
    SVM_LOCK_THRD = 5,
    SVM_LOCK_ETC = 1000
};

typedef struct SvmSvr {
    SvmSvrFunc func;
    void *obj;
} SvmSvr;

typedef struct SvmCb {
    SvmFunc func;
    void *obj;
} SvmCb;

typedef struct SvmErrCb {
    SvmErrFunc func;
    void *obj;
} SvmErrCb;

extern volatile int svm_init_cnt;

extern volatile int svm_lock_level;

extern volatile int svm_lock_type;

extern int svm_exec_cnt[SVM_SVTYPE_NUM];

extern int svm_svr_busy[SVM_SVTYPE_NUM];

extern char svm_errmsg[SVM_ERRMSG_LEN];

extern SvmSvr svm_svr[SVM_SVTYPE_NUM][SVM_SVR_NUM];

extern SvmCb svm_bdr[SVM_BDR_NUM];

extern SvmCb svm_cblock;

extern SvmCb svm_cbunlock;

extern SvmErrCb svm_cberr;

extern SvmTasFunc svm_tas_func;










void svm_reset_variable(void);

/* Takes CRI's library lock through the function the game registered for that, and counts how deep the lock is held.
   The kind of lock is noted at the first level, for checking at unlock. In: `type`, the kind.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/svm.c svm_lock
void svm_lock(int type)  {
    if (svm_cblock.func != 0) {
        svm_cblock.func(svm_cblock.obj);
        if (svm_lock_level == 0) {
            svm_lock_type = type;
        }
        svm_lock_level++;
    }
}

/* Gives CRI's library lock back through the game's registered function. When the last level is given back, the kind
   must be the kind it was first taken with; a mix-up is reported as an error. In: `type`, the kind.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/svm.c svm_unlock
void svm_unlock(int type)  {
    if (svm_cbunlock.func != 0) {
        svm_lock_level--;
        if (svm_lock_level == 0) {
            if (svm_lock_type != type) {
                SVM_CallErr("2103102:SVM:svm_unlock:lock type miss match.(type org=%d, type now=%d)", svm_lock_type, type);
            }
            svm_lock_type = SVM_LOCK_NONE;
        }
        svm_cbunlock.func(svm_cbunlock.obj);
    }
}

void SVM_Lock(void);

/* Gives back the library lock of the ordinary kind.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/svm.c SVM_Unlock
void SVM_Unlock(void)  {
    svm_unlock(SVM_LOCK);
}

/* Takes the library lock for changing shared values.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/svm.c SVM_LockVar
void SVM_LockVar(void)  {
    svm_lock(SVM_LOCK_VAR);
}

/* Takes the library lock of the "sync" kind (kind 3).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/svm.c SVM_LockSync
void SVM_LockSync(void)  {
    svm_lock(SVM_LOCK_SYNC);
}

/* Gives back the library lock of the "sync" kind (kind 3).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/svm.c SVM_UnlockSync
void SVM_UnlockSync(void)  {
    svm_unlock(SVM_LOCK_SYNC);
}


/* Gives back the library lock of the "resource" kind (kind 4).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/svm.c SVM_UnlockDev (the same bytes as this function, under the donor's name)
void SVM_UnlockRsc(void)  {
    svm_unlock(SVM_LOCK_RSC);
}

/* Gives back the library lock of the "thread" kind (kind 5).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/svm.c SVM_UnlockThrd
void SVM_UnlockThrd(void)  {
    svm_unlock(SVM_LOCK_THRD);
}

/* Gives back the library lock of the "other" kind (kind 1000).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/svm.c SVM_UnlockUsr (the same bytes as this function, under the donor's name)
void SVM_UnlockEtc(void)  {
    svm_unlock(SVM_LOCK_ETC);
}

/* Says which kind of library lock is held now.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/svm.c SVM_GetLockType
int SVM_GetLockType(void)  {
    return svm_lock_type;
}

/* Reports a library error: builds the message from a format text and values, and hands it to the error function the
   game registered. The game's function decides what happens next.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/svm.c SVM_CallErr
void SVM_CallErr(const char *format, ...)  {
    va_list args;

    memset(svm_errmsg, 0, sizeof(svm_errmsg));
    va_start(args, format);
    vsprintf(svm_errmsg, format, args);
    if (svm_cberr.func != 0) {
        svm_cberr.func(svm_cberr.obj, svm_errmsg);
    }
    va_end(args);
}

/* Reports a library error with a ready-made message, through the game's registered error function.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/svm.c SVM_CallErr1
void SVM_CallErr1(const char *msg)  {
    strncpy(svm_errmsg, msg, sizeof(svm_errmsg) - 1);
    if (svm_cberr.func != 0) {
        svm_cberr.func(svm_cberr.obj, svm_errmsg);
    }
}

/* Reports a library error whose message is two texts joined, through the game's registered error function.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/svm.c SVM_CallErr2
void SVM_CallErr2(const char *msg1, const char *msg2)  {
    strncpy(svm_errmsg, msg1, sizeof(svm_errmsg) - 1);
    strncat(svm_errmsg, msg2, sizeof(svm_errmsg) - 1);
    if (svm_cberr.func != 0) {
        svm_cberr.func(svm_cberr.obj, svm_errmsg);
    }
}

void SVM_ItoA(long value, char *buf, long size);

/* Writes two numbers as text with a space between. In: `value1`, `value2`; `buf`, `size`, where to write and the room
   there.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/svm.c SVM_ItoA2
void SVM_ItoA2(long value1, long value2, char *buf, long size)  {
    char *end;

    SVM_ItoA(value1, buf, size);
    strncat(buf, " ", (int)size - strlen(buf) - 1);
    end = buf + strlen(buf);
    SVM_ItoA(value2, end, 4 - strlen(buf));
}

/* Registers a function for the library to call on each of its regular rounds of one kind (for example, on every screen
   refresh). In: `svtype`, the kind of round; `func`, `obj`, the function and a value handed to it. Out: the slot it
   was given, or -1 with an error report when all slots of that kind are taken.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/svm.c SVM_SetCbSvr
int SVM_SetCbSvr(int svtype, SvmSvrFunc func, void *obj)  {
    int id;

    SVM_Lock();
    for (id = 0; id < SVM_SVR_NUM; id++) {
        SvmSvr *svr = &svm_svr[svtype][id];

        if (svr->func == 0) {
            svr->func = func;
            svr->obj = obj;
            break;
        }
    }
    if (id == SVM_SVR_NUM) {
        SVM_CallErr1("1051001:SVM_SetCbSvr:too many server function");
    }
    SVM_Unlock();
    return id == SVM_SVR_NUM ? -1 : id;
}

/* Takes a registered round function out of its slot. In: `svtype`, the kind of round; `id`, the slot. A slot number
   out of range is reported as an error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/svm.c SVM_DelCbSvr
void SVM_DelCbSvr(int svtype, unsigned int id)  {
    if (id >= SVM_SVR_NUM) {
        SVM_CallErr1("1051002:SVM_DelCbSvr:illegal id");
    }
    SVM_Lock();
    svm_svr[svtype][id].func = 0;
    svm_svr[svtype][id].obj = 0;
    SVM_Unlock();
}

/* Registers a round function in a slot chosen by the caller. A slot out of range, or one already holding a function,
   is reported as an error; the function is stored all the same. In: `svtype`, the kind of round; `id`, the slot;
   `func`, `obj`.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/svm.c SVM_SetCbSvrId
void SVM_SetCbSvrId(int svtype, unsigned int id, SvmSvrFunc func, void *obj)  {
    SvmSvr *svr;

    if (id >= SVM_SVR_NUM) {
        SVM_CallErr1("1071201:SVM_SetCbSvrId:illegal id");
    }
    /* the svtype check tests id */
    if (svtype < 0 || (int)id >= SVM_SVTYPE_NUM) {
        SVM_CallErr1("1071202:SVM_SetCbSvrId:illegal svtype");
    }
    SVM_Lock();
    svr = &svm_svr[svtype][id];
    if (svr->func != 0) {
        SVM_CallErr1("2100801:SVM_SetCbSvrId:over write callback function.");
    }
    svr->func = func;
    svr->obj = obj;
    SVM_Unlock();
}

/* Registers a function to call at one of the marked points between the library's rounds. In: `id`, the point; `func`,
   `obj`.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/svm.c SVM_SetCbBdr
void SVM_SetCbBdr(int id, SvmFunc func, void *obj)  {
    SVM_Lock();
    svm_bdr[id].func = func;
    svm_bdr[id].obj = obj;
    SVM_Unlock();
}

/* Calls the function registered for one of the marked points between rounds, if there is one. In: `id`, the point.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/svm.c SVM_GotoSvrBorder
void SVM_GotoSvrBorder(int id)  {
    if (svm_bdr[id].func != 0) {
        svm_bdr[id].func(svm_bdr[id].obj);
    }
}

/* Registers the game's function for library errors, and a value handed to it.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/svm.c SVM_SetCbErr
void SVM_SetCbErr(SvmErrFunc func, void *obj)  {
    SVM_Lock();
    svm_cberr.func = func;
    svm_cberr.obj = obj;
    SVM_Unlock();
}

/* Registers the game's function for taking the library lock.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/svm.c SVM_SetCbLock
void SVM_SetCbLock(SvmFunc func, void *obj)  {
    svm_cblock.func = func;
    svm_cblock.obj = obj;
}

/* Registers the game's function for giving the library lock back.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/svm.c SVM_SetCbUnlock
void SVM_SetCbUnlock(SvmFunc func, void *obj)  {
    svm_cbunlock.func = func;
    svm_cbunlock.obj = obj;
}

/* Runs every function registered for one kind of round, marking that kind as busy around each, and counts the round.
   In: `svtype`, the kind. Out: the functions' results combined; non-zero when any still has work.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/svm.c SVM_ExecSvrFunc
int SVM_ExecSvrFunc(int svtype)  {
    SvmSvr *svr;
    int busy;
    int id;

    busy = 0;
    svr = svm_svr[svtype];
    for (id = 0; id < SVM_SVR_NUM; id++, svr++) {
        if (svr->func != 0) {
            svm_svr_busy[svtype] = 1;
            busy |= svr->func(svr->obj);
            svm_svr_busy[svtype] = 0;
        }
    }
    svm_exec_cnt[svtype]++;
    return busy;
}

/* Runs the one round function in a given slot. A slot out of range is reported as an error. In: `svtype`, the kind of
   round; `id`, the slot. Out: the function's result, 0 when the slot is empty.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/svm.c SVM_ExecSvrFuncId
int SVM_ExecSvrFuncId(int svtype, unsigned int id)  {
    SvmSvr *svr;
    int busy;

    busy = 0;
    if (id >= SVM_SVR_NUM) {
        SVM_CallErr1("1071301:SVM_ExecSvrFuncId:illegal id");
    }
    /* the svtype check tests id */
    if (svtype < 0 || (int)id >= SVM_SVTYPE_NUM) {
        SVM_CallErr1("1071302:SVM_ExecSvrFuncId:illegal svtype");
    }
    svr = &svm_svr[svtype][id];
    if (svr->func != 0) {
        busy = svr->func(svr->obj);
    }
    return busy;
}

/* Runs the functions registered for the round made on every screen refresh.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/svm.c SVM_ExecSvrVint
int SVM_ExecSvrVint(void)  {
    return SVM_ExecSvrFunc(SVM_SVTYPE_VINT);
}

/* Runs the functions the game registered for its own round on every screen refresh.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/svm.c SVM_ExecSvrUsrVsync
int SVM_ExecSvrUsrVsync(void)  {
    return SVM_ExecSvrFunc(SVM_SVTYPE_USRVSYNC);
}

/* Runs the library's functions registered for the screen-refresh round.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/svm.c SVM_ExecSvrVsync
int SVM_ExecSvrVsync(void)  {
    return SVM_ExecSvrFunc(SVM_SVTYPE_VSYNC);
}

/* Runs the file system's functions registered for the screen-refresh round.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/svm.c SVM_ExecSvrVsync1
int SVM_ExecSvrVsync1(void)  {
    return SVM_ExecSvrFunc(SVM_SVTYPE_FSVSYNC);
}

/* Runs the functions registered for the file system's round.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/svm.c SVM_ExecSvrFs
int SVM_ExecSvrFs(void)  {
    return SVM_ExecSvrFunc(SVM_SVTYPE_FS);
}

/* Runs the functions registered for the round made from the game's main loop.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/svm.c SVM_ExecSvrMain
int SVM_ExecSvrMain(void)  {
    return SVM_ExecSvrFunc(SVM_SVTYPE_MAIN);
}

/* Runs the library's functions registered for the round made when nothing else needs doing.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/svm.c SVM_ExecSvrMwIdle
int SVM_ExecSvrMwIdle(void)  {
    return SVM_ExecSvrFunc(SVM_SVTYPE_MWIDLE);
}

/* Runs the game's functions registered for the round made when nothing else needs doing.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/svm.c SVM_ExecSvrUsrIdle
int SVM_ExecSvrUsrIdle(void)  {
    return SVM_ExecSvrFunc(SVM_SVTYPE_USRIDLE);
}

/* Gives how many rounds of one kind have been run. In: `svtype`, the kind, 0 to 6. Out: the count, 0 for a kind out
   of range. matching construct: hand search — the bounds test and the element address are computed before the
   branch, as retail does. In plain words: the code checks the kind and finds the counter first, and only then
   decides which to return.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/svm.c SVM_GetExecCount
int SVM_GetExecCount(int svtype)  {
    int ok = (unsigned int)svtype < 7;
    int *p = &svm_exec_cnt[svtype];
    if (ok) {
        return *p;
    }
    return 0;
}

void svm_reset_variable(void);

/* Starts the part of the library that runs the regular rounds and holds the locks. The first caller clears its
   records; later callers are only counted.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/svm.c SVM_Init
void SVM_Init(void)  {
    if (svm_init_cnt == 0) {
        svm_reset_variable();
    }
    svm_init_cnt++;
}

/* Raises a flag and says whether it was down before, as one step no other job can break into. It is how one job claims
   something. Uses the game's own function for this when one is registered, otherwise the library lock. In: `flag`.
   Out: 1 when the flag was down (the caller now holds it), 0 when it was already up.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/svm.c SVM_TestAndSet
int SVM_TestAndSet(int *flag)  {
    int old;
    int ret;

    if (svm_tas_func != 0) {
        ret = svm_tas_func(flag);
    } else {
        SVM_Lock();
        old = *flag;
        *flag = 1;
        ret = old != 1;
        SVM_Unlock();
    }
    return ret;
}

int SVM_SetCbTestAndSet(SvmTasFunc func);

/* Is meant to take away the game's registered flag-claiming function. It calls the setter with 0, and the setter
   refuses while a function is set, so it changes nothing.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/svm.c SVM_DelCbTestAndSet
void SVM_DelCbTestAndSet(void)  {
    SVM_SetCbTestAndSet(0);
}

/* Takes the library lock of the ordinary kind.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/svm.c SVM_Lock
void SVM_Lock(void) {
    svm_lock(SVM_LOCK);
}

/* Takes the library lock of the "resource" kind (kind 4).
   Games: Both games.
   Versions: Japanese. */
void SVM_LockRsc(void) {
    svm_lock(SVM_LOCK_RSC);
}

/* Takes the library lock of the "thread" kind (kind 5).
   Games: Both games.
   Versions: Japanese. */
void SVM_LockThrd(void) {
    svm_lock(SVM_LOCK_THRD);
}

/* Takes the library lock of the "other" kind (kind 1000).
   Games: Both games.
   Versions: Japanese. */
void SVM_LockEtc(void) {
    svm_lock(SVM_LOCK_ETC);
}

/* Gives back the library lock taken for changing shared values.
   Games: Both games.
   Versions: Japanese. */
void SVM_UnlockVar(void) {
    svm_unlock(SVM_LOCK_VAR);
}
