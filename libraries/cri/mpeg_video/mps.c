// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > mps.c */
/* CRI stream splitter (MPS): starting the library, its handles and its errors.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mps.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/mps.h"

extern MpsHn *mps_curhn;
extern MpsWork *mps_work;
void MPSLIB_InitErrInf(MpsErr *err);
extern char *volatile mpslib_version_dummy; /* match: as a plain pointer its store lands after the byte's load */
extern unsigned char D_00220228;            /* 4 in this build; anything else and MPS_Init jumps to -1 */
void MPSGET_Init(void);

/* Starts the part of the library that splits a movie file into its streams. (A movie file carries pictures and sound
   mixed together in small packets; this part sorts them out.) In: `nhn`, how many movies at once; `work`, its memory.
   Out: 0, or an error.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mps.c MPS_Init
int MPS_Init(int nhn, MpsWork *work) {
    int result;

    mpslib_version_dummy = MPS_GetVersionStr();
    /* A self-check of the build; a mismatch halts the program. */
    if (D_00220228 != 4) {
        for (;;) {
            ((void (*)(void))-1)();
        }
    }
    /* Set up the work memory, then the two helper parts. */
    result = mpslib_InitLibWork(nhn, work);
    if (result != 0) {
        return result;
    }
    mpsutl_Init();
    MPSGET_Init();
    return 0;
}

/* Clears a stream splitter error record.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mps.c mpslib_InitErr
void mpslib_InitErr(MpsErr *err) {
    MPSLIB_InitErrInf(err);
}

/* Empties an error record: no error function, no error number.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mps.c MPSLIB_InitErrInf
void MPSLIB_InitErrInf(MpsErr *err) {
    err->fn = 0;
    err->obj = 0;
    err->code = 0;
}

int mpslib_SetErrSub(MpsErr *err, int code);

/* Records an error number for a stream splitter, or for the library when none is given, and calls the error function.
   Out: the number.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mps.c MPSLIB_SetErr
int MPSLIB_SetErr(MpsHn *mps, int code) {
    if (mps == 0) {
        mpslib_SetErrSub(&mps_work->err, code);
    } else {
        mpslib_SetErrSub(&mps->err, code);
    }
    return code;
}

/* Stores an error number in an error record and, when it is not 0, calls the record's error function. Out: the
   function's result, or 0.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mps.c mpslib_SetErrSub
int mpslib_SetErrSub(MpsErr *err, int code) {
    err->code = code;
    if (code != 0) {
        code = (int)err->fn;
        if (code != 0) {
            code = err->fn(err->obj);
        }
    }
    return code;
}

void mpslib_SetErrFnSub(MpsErr *err, MpsErrFn fn, void *obj);

/* Sets the function a stream splitter calls on an error, or the library's when no splitter is given. Out: 0, or error
   0xFF020101 for a record that is not a valid splitter.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mps.c MPS_SetErrFn
int MPS_SetErrFn(MpsHn *mps, MpsErrFn fn, void *obj) {
    if (mps == 0) {
        mpslib_SetErrFnSub(&mps_work->err, fn, obj);
    } else {
        if (MPSLIB_CheckHn(mps) != 0) {
            return MPSLIB_SetErr(0, 0xFF020101);
        }
        mpslib_SetErrFnSub(&mps->err, fn, obj);
    }
    return 0;
}

/* Stores an error function and its value in an error record.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mps.c mpslib_SetErrFnSub
void mpslib_SetErrFnSub(MpsErr *err, MpsErrFn fn, void *obj) {
    err->fn = fn;
    err->obj = obj;
}

/* Copies out a stream splitter's error record, or the library's when no splitter is given. Out: 0, or error
   0xFF020102.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mps.c MPS_GetErrInf
int MPS_GetErrInf(MpsHn *mps, MpsErr *out) {
    if (mps == 0) {
        *out = mps_work->err;
    } else {
        if (MPSLIB_CheckHn(mps) != 0) {
            return MPSLIB_SetErr(0, 0xFF020102);
        }
        *out = mps->err;
    }
    return 0;
}

/* Checks that a record is a stream splitter in use, and notes it as the one being worked on. Out: 0 when valid, -1
   when not.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mps.c MPSLIB_CheckHn
int MPSLIB_CheckHn(MpsHn *mps) {
    mps_curhn = mps;
    if (mps == 0) {
        return -1;
    }
    return mps->stat != MPS_HN_FREE ? 0 : -1;
}

MpsHn *mpslib_SearchFreeHn(void);
MpsHn *mpslib_InitHn(MpsHn *mps);

/* Makes a stream splitter. Out: the splitter, set up, or 0 when all are taken.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mps.c MPS_Create
MpsHn *MPS_Create(void) {
    MpsHn *mps = mpslib_SearchFreeHn();

    if (mps != 0) {
        return mpslib_InitHn(mps);
    }
    return 0;
}

/* Marks every value of a "system header" record as not read yet (-1). The system header lists what streams a movie
   file holds.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mps.c mpslib_InitSys
void mpslib_InitSys(MpsSysHd *sysHd) {
    sysHd->headerLength = -1;
    sysHd->rateBound = -1;
    sysHd->audioBound = -1;
    sysHd->videoBound = -1;
    sysHd->fixedFlag = -1;
    sysHd->cspsFlag = -1;
    sysHd->audioLockFlag = -1;
    sysHd->videoLockFlag = -1;
}

/* Gives a stream splitter back. Out: 0, or error 0xFF020103 for a record that is not a valid splitter.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mps.c MPS_Destroy
int MPS_Destroy(MpsHn *mps) {
    if (MPSLIB_CheckHn(mps) != 0) {
        return MPSLIB_SetErr(0, 0xFF020103);
    }
    mps->stat = MPS_HN_FREE;
    return 0;
}
