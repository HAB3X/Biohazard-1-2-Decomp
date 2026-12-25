// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > mpv_scan3.c */
/* CRI MPV movie decoder: starting the library, a handle's buffers and the conditions.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpv.c.
   Words used here: a header is the short description in front of each part of a movie (the whole movie, a group of
   pictures, one picture); the picture decoder (MPV) unpacks a movie's pictures; error numbers starting 0xFF are CRI's
   (listed in libraries/README.md).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define mpv_InitLibErr MPVERR_Init
#define mpv_ReportError MPVERR_SetCode
#include "cri/mpv_ob.h" /* Outbreak's layout */

extern char cri_mpv_version[];
extern char *volatile mpv_version_ptr;
extern MpvLib mpv_lib;
extern unsigned char *mpv_clamp;
void MPV_MbCbFn(void);
void mpvlib_SetCondAll(int no, int value);
void MPVM2V_Init(void);
int MPVLIB_ConvOix(int flags);
void mpvlib_ChkCacheMode(void);
void mpvlib_InitClip(unsigned char *copy);
void mpvlib_InitObjTbl(void);
void mpv_InitHw(MpvPool *pool);
void mpvlib_InitWork(int nhn, char *work);
int mpvlib_ChkFatal(void);

/* Starts the picture decoder library. Runs once at start-up, when the game gets its movie player ready
   (init_movie_player, through the movie decoder's SFMPV_Init). In: `count`, how many decoders; `work`, their memory.
   Out: 0. A failed self-check stops the game for good (a bad build record, error 0xFF03FF02, does); only error
   0xFF03FF05 is passed back instead, and this build's self-check never gives that number.
   Name: from Digimon World 4's decomp (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpv.c MPV_Init
int MPV_Init(int count, void *work) {
    int result;
    MpvPool *pool;

    mpv_version_ptr = cri_mpv_version;
    /* Step 1. Self-check. */
    result = mpvlib_ChkFatal();
    if (result != 0) {
        if (result != 0xFF03FF05) {
            for (;;) {
            }
        }
        return result;
    }
    /* Step 2. Lay out the work memory, clear the error record, build the "keep in range" table, mark all decoders
       free, and start the MPEG-2 decoder. */
    mpvlib_ChkCacheMode();
    mpvlib_InitWork(count, (char *)MPVLIB_ConvOix((int)work));
    pool = mpv_lib.pool;
    mpv_InitLibErr();
    mpvlib_InitClip(pool->clamp);
    mpvlib_InitObjTbl();
    mpv_InitHw(pool);
    MPVM2V_Init();
    return 0;
}

/* Points a picture decoder at the work areas all decoders share, and at the "keep in range" table. Runs from
   mpvlib_InitHn, when the game makes its movie player.
   Name: from Digimon World 4's decomp (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpv.c mpv_BindHnBuffers
void mpv_BindHnBuffers(MpvHn *hn) {
    MpvPool *pool = mpv_lib.pool;

    hn->mbBuf = pool->mb;
    hn->blkBuf = pool->blk;
    hn->dctBuf = pool->dct;
    hn->clampY = mpv_clamp;
    hn->clampC = mpv_clamp;
}

/* Sets one of a picture decoder's numbered settings. With no decoder given, the library's default and every decoder in
   use are changed. Runs when the game makes its movie player (SFMPV_Create) and when the movie decoder changes a
   picture setting (SFD_SetMpvCond). Out: 0, or error 0xFF030202 for a record that is not a valid decoder.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpv.c MPV_SetCond
int MPV_SetCond(MpvHn *hn, int no, int value) {
    int *cond;

    /* The setting that holds the function to call after each 16 by 16 dot square: when the game gives none, the empty
       MPV_MbCbFn stands in. */
    if (no == MPV_COND_CBFN && value == 0) {
        value = (int)MPV_MbCbFn;
    }
    if (hn == 0) {
        mpvlib_SetCondAll(no, value);
        cond = mpv_lib.cond;
    } else {
        if (MPVLIB_CheckHn(hn) != 0) {
            return mpv_ReportError(0, 0xFF030202);
        }
        cond = hn->cond;
    }
    cond[no] = value;
    return 0;
}

