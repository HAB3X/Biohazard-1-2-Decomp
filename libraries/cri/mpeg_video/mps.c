// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > mps.c */
/* CRI stream splitter (MPS): starting the library, its handles and its errors.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mps.c.
   Words used here: a header is the short description in front of each part of a movie (the whole movie, a group of
   pictures, one picture); the stream splitter (MPS) sorts the picture and sound packets of a movie file apart; error
   numbers starting 0xFF are CRI's (listed in libraries/README.md).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/mps.h"

/* The stream splitter (MPS) is the part of CRI's movie library that splits a movie file into its streams: a movie
   file carries pictures and sound mixed together in small packets, and this part sorts them out. Each movie being
   played has one splitter record (MpsHn). Each record, and the library as a whole, has an error record (MpsErr): the
   last error number and the game's error function to call with it, along with a value of the game's own. The error
   numbers are CRI's (libraries/README.md): 0xFF0201.. are the splitter's "this record is not a splitter in use"
   errors, one number for each function that checks. */

extern MpsHn *mps_curhn;
extern MpsWork *mps_work;
void MPSLIB_InitErrInf(MpsErr *err);
extern char *volatile mpslib_version_dummy; /* match: without volatile the game's code comes out in another order */
extern unsigned char D_00220228;            /* the byte-order mark (named by its address, 0x00220228): 4 in this
                                               build; anything else and MPS_Init stops the game */
void MPSGET_Init(void);

/* Starts the part of the library that splits a movie file into its streams. (A movie file carries pictures and sound
   mixed together in small packets; this part sorts them out.) Runs once at start-up, when the game gets its movie
   player ready (init_movie_player, through the movie decoder's SFMPS_Init); the player sees nothing. In: `nhn`, how
   many movies at once; `work`, its memory. Out: 0, or an error number.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mps.c MPS_Init
int MPS_Init(int nhn, MpsWork *work) {
    int result;

    mpslib_version_dummy = MPS_GetVersionStr();
    /* A self-check: are numbers stored in memory the way the library was built for (the order of a number's bytes)?
       The mark D_00220228 holds 4 when they are. If not, the game stops dead: it jumps to the memory place -1, where
       there is no code, for ever. */
    if (D_00220228 != 4) {
        for (;;) {
            ((void (*)(void))-1)();
        }
    }
    /* Set up the work memory, then the splitter's two helper parts: mpsutl (CRI's name for the splitter's small
       shared jobs) and MPSGET (the part that reads values out of the movie data). */
    result = mpslib_InitLibWork(nhn, work);
    if (result != 0) {
        return result;
    }
    mpsutl_Init();
    MPSGET_Init();
    return 0;
}

/* Clears a stream splitter's error record (its last error number and the game's error function). Runs once at
   start-up, when mpslib_InitLibWork sets up the library's memory.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mps.c mpslib_InitErr
void mpslib_InitErr(MpsErr *err) {
    MPSLIB_InitErrInf(err);
}

/* Empties an error record: no error function, no error number. Runs at start-up and each time a splitter record is
   set up for a movie (mpslib_InitHn).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mps.c MPSLIB_InitErrInf
void MPSLIB_InitErrInf(MpsErr *err) {
    err->fn = 0;
    err->obj = 0;
    err->code = 0;
}

int mpslib_SetErrSub(MpsErr *err, int code);

/* Records an error number for a stream splitter, or for the library when none is given, and calls the error function
   (a function the game hands the library, to be told of faults). Runs when a splitter job fails, for example when it
   is handed a record that is not a splitter in use. Out: the number.
   Name: from Monster Hunter's symbol table (CRI's own name).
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

/* Stores an error number in an error record and, when it is not 0, calls the record's error function if one is set.
   Runs each time MPSLIB_SetErr records an error. Out: what the error function gives back; 0 when there is no error
   or no function.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mps.c mpslib_SetErrSub
int mpslib_SetErrSub(MpsErr *err, int code) {
    err->code = code;
    if (code != 0) {
        /* Test whether an error function is set. The same box, `code`, holds it for the test: that is how the
           original was written, and writing it any other way changes the game's code. */
        code = (int)err->fn;
        if (code != 0) {
            code = err->fn(err->obj);
        }
    }
    return code;
}

void mpslib_SetErrFnSub(MpsErr *err, MpsErrFn fn, void *obj);

/* Sets the game's function a stream splitter calls when it meets an error, and `obj`, a value of the game's own
   handed to that function; with no splitter given, the library's. Runs when the movie decoder makes its splitter, as
   the game makes its movie player (SFMPS_Create). Out: 0, or error 0xFF020101 (CRI's number for "this record is not
   a splitter in use", from this function).
   Name: from Monster Hunter's symbol table (CRI's own name).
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

/* Stores the game's error function, and the value of the game's own that goes with it, in an error record. Runs from
   MPS_SetErrFn.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mps.c mpslib_SetErrFnSub
void mpslib_SetErrFnSub(MpsErr *err, MpsErrFn fn, void *obj) {
    err->fn = fn;
    err->obj = obj;
}

/* Copies out a stream splitter's error record (its last error number and error function), or the library's when no
   splitter is given. Nothing in the game calls it. Out: 0, or error 0xFF020102 when the record is not a splitter in
   use.
   Name: from Monster Hunter's symbol table (CRI's own name).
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

/* Checks that a record is a stream splitter in use. Runs at the start of most splitter jobs, before they touch the
   record. It also notes the record in mps_curhn (the splitter last checked). Out: 0 when it is, -1 when not.
   Name: from Monster Hunter's symbol table (CRI's own name).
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

/* Makes a stream splitter. Runs when the game makes its movie player, before a movie plays (create_movie_player,
   through the movie decoder's SFMPS_Create), and when the decoder looks a movie file over first. Out: the splitter,
   set up, or 0 when all are taken.
   Name: from Monster Hunter's symbol table (CRI's own name).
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
   file holds. Runs each time a splitter record is set up for a movie (mpslib_InitHn).
   Name: from Monster Hunter's symbol table (CRI's own name).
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

/* Gives a stream splitter record back, free for the next movie. Runs when the game removes its movie player after a
   movie (Movie_Destroy, through the decoder's sfmps_DestroySub), and when the library shuts down (MPS_Finish). Out:
   0, or error 0xFF020103 when the record is not a splitter in use.
   Name: from Monster Hunter's symbol table (CRI's own name).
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
