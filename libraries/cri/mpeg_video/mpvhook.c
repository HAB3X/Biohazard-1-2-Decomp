// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > mpvhook.c */
/* CRI MPV's hooks: each wrapper calls the M2V (MPEG-2) decoder entry point that mpv_InstallHooks put in the table,
   when there is one. From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission):
   src/cri/mpvhook.c. The table's pointers are named after the m2vapi_ entry each one holds; the #defines map the
   donor's pointer names to them.
   Words used here: a pipe is CRI's queue of data (SJ) that carries movie data from one part of the library to the next;
   a macroblock is a square of 16 by 16 dots of a picture; the MPEG-2 decoder (M2V) is the picture decoder's part for
   MPEG-2, the newer movie format.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define mpvhook_fn_Init m2vapi_Init
#define mpvhook_fn_Finish m2vapi_Finish
#define mpvhook_fn_Create m2vapi_Create
#define mpvhook_fn_Destroy m2vapi_Destroy
#define mpvhook_fn_SetCond m2vapi_SetCond
#define mpvhook_fn_MbCbFn m2vapi_MbCbFn
#define mpvhook_fn_SetErrFunc m2vapi_SetErrFunc
#define mpvhook_fn_GetErrInf m2vapi_GetErrInf
#define mpvhook_fn_DecodeFrm m2vapi_DecodeFrm
#define mpvhook_fn_SkipFrm m2vapi_SkipFrm
#include "cri/mpv.h"
#include "cri/mpvhook.h"

/* Says whether the table of MPEG-2 decoder functions has been filled (mpv_InstallHooks, at start-up). Runs before each
   picture of an MPEG-2 movie (MPVM2V_DecodePicAtr). Out: 1 when it has, 0 when not.
   Name: from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpvhook.c mpvhook_IsInstalled
int mpvhook_IsInstalled(void) {
    return mpvhook_installed;
}

/* Gives the MPEG-2 decoder's version text, or 0 when none is set up. Nothing in the game calls it.
   Name: from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpvhook.c mpvhook_GetVersionStr
char *mpvhook_GetVersionStr(void) {
    if (mpvhook_fn_GetVersionStr != 0) {
        return mpvhook_fn_GetVersionStr();
    }
    return 0;
}

/* Starts the MPEG-2 decoder with room for `nobj` decoder records. It only passes the call on to the MPEG-2 decoder,
   through the table of its functions filled at start-up (mpv_InstallHooks), when that table has been filled. Runs once
   at start-up, from MPVM2V_Init, when the game gets its movie player ready.
   Name: from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpvhook.c mpvhook_Init
void mpvhook_Init(int nobj, char *work, unsigned int size) {
    if (mpvhook_fn_Init != 0) {
        mpvhook_fn_Init(nobj, work, size);
    }
}

/* Shuts the MPEG-2 decoder down. It only passes the call on to the MPEG-2 decoder, through the table of its functions
   filled at start-up (mpv_InstallHooks), when that table has been filled. Runs when the game shuts its movie player
   down after a movie (MPVM2V_Finish).
   Name: from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpvhook.c mpvhook_Finish
void mpvhook_Finish(void) {
    if (mpvhook_fn_Finish != 0) {
        mpvhook_fn_Finish();
    }
}

/* Makes an MPEG-2 decoder. It only passes the call on to the MPEG-2 decoder, through the table of its functions filled
   at start-up (mpv_InstallHooks), when that table has been filled. Out: the decoder, or 0. Runs when the game makes its
   movie player, before a movie plays (MPVM2V_Create).
   Name: from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpvhook.c mpvhook_Create
M2vObj *mpvhook_Create(void) {
    if (mpvhook_fn_Create != 0) {
        return mpvhook_fn_Create();
    }
    return 0;
}

/* Frees an MPEG-2 decoder. It only passes the call on to the MPEG-2 decoder, through the table of its functions filled
   at start-up (mpv_InstallHooks), when that table has been filled. Runs when the game removes its movie player after a
   movie (MPVM2V_Destroy).
   Name: from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpvhook.c mpvhook_Destroy
void mpvhook_Destroy(M2vObj *lower) {
    if (mpvhook_fn_Destroy != 0) {
        mpvhook_fn_Destroy(lower);
    }
}

/* Calls the MPEG-2 decoder's function for each block of a picture. It only passes the call on to the MPEG-2 decoder,
   through the table of its functions filled at start-up (mpv_InstallHooks), when that table has been filled. MPEG-2
   decoders use it as their stand-in when the game gives no function of its own for this (m2v_SetCond).
   Name: from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpvhook.c mpvhook_MbCbFn
void mpvhook_MbCbFn(void) {
    if (mpvhook_fn_MbCbFn != 0) {
        mpvhook_fn_MbCbFn();
    }
}

/* Sets one numbered setting of an MPEG-2 decoder. It only passes the call on to the MPEG-2 decoder, through the table
   of its functions filled at start-up (mpv_InstallHooks), when that table has been filled. Nothing in the game calls
   it.
   Name: from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpvhook.c mpvhook_SetCond
void mpvhook_SetCond(M2vObj *lower, int no, M2vCondFn fn) {
    if (mpvhook_fn_SetCond != 0) {
        mpvhook_fn_SetCond(lower, no, fn);
    }
}

/* Sets the function an MPEG-2 decoder reports errors to. It only passes the call on to the MPEG-2 decoder, through the
   table of its functions filled at start-up (mpv_InstallHooks), when that table has been filled. Nothing in the game
   calls it.
   Name: from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpvhook.c mpvhook_SetErrFunc
void mpvhook_SetErrFunc(M2vObj *lower, int (*func)(void *obj), void *obj) {
    if (mpvhook_fn_SetErrFunc != 0) {
        mpvhook_fn_SetErrFunc(lower, func, obj);
    }
}

/* Copies out an MPEG-2 decoder's error record. It only passes the call on to the MPEG-2 decoder, through the table of
   its functions filled at start-up (mpv_InstallHooks), when that table has been filled. Nothing in the game calls it.
   Name: from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpvhook.c mpvhook_GetErrInf
void mpvhook_GetErrInf(M2vObj *lower, M2vErrInf *inf) {
    if (mpvhook_fn_GetErrInf != 0) {
        mpvhook_fn_GetErrInf(lower, inf);
    }
}

/* Would decode a picture. It only passes the call on to the MPEG-2 decoder, through the table of its functions filled
   at start-up (mpv_InstallHooks), when that table has been filled. Nothing in the game calls it.
   Name: from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpvhook.c mpvhook_DecodeFrm
void mpvhook_DecodeFrm(void) {
    if (mpvhook_fn_DecodeFrm != 0) {
        mpvhook_fn_DecodeFrm();
    }
}

/* Skips to the next picture in a pipe of movie data. It only passes the call on to the MPEG-2 decoder, through the
   table of its functions filled at start-up (mpv_InstallHooks), when that table has been filled. Nothing in the game
   calls it.
   Name: from Digimon World 4's decomp.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpvhook.c mpvhook_SkipFrm
void mpvhook_SkipFrm(M2vObj *lower, SfdSj *sj) {
    if (mpvhook_fn_SkipFrm != 0) {
        mpvhook_fn_SkipFrm(lower, sj);
    }
}
