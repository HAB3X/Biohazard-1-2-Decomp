// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > mpeg video > mpv_scan.c */
/* CRI MPV movie decoder: its table of handles.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/mpv.c.
   Words used here: a header is the short description in front of each part of a movie (the whole movie, a group of
   pictures, one picture); the picture decoder (MPV) unpacks a movie's pictures; the MPEG-2 decoder (M2V) is the picture
   decoder's part for MPEG-2, the newer movie format; error numbers starting 0xFF are CRI's (listed in
   libraries/README.md).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/mpv_ob.h" /* Outbreak's layout */

extern MpvLib mpv_lib;
void MPVM2V_Finish(void);
M2vObj *MPVM2V_Create(MpvHn *hn);
void MPVM2V_Destroy(MpvHn *hn);
int MPVERR_SetCode(MpvHn *mpv, int code);
void mpvlib_FreeLc(void *p, int size);
void mpvlib_AllocLc(void *p, int size);
MpvHn *mpvlib_SearchFreeHn(void);
MpvHn *mpvlib_InitHn(MpvHn *hn);

/* Marks every picture decoder record as free. Runs once at start-up, from MPV_Init, when the game gets its movie
   player ready.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpv.c mpvlib_InitObjTbl
void mpvlib_InitObjTbl(void) {
    MpvHn *hn = mpv_lib.hn;
    int nhn = mpv_lib.nhn;
    int i;

    for (i = 0; i < nhn; i++, hn++) {
        hn->stat = MPV_HN_FREE;
    }
}

/* Shuts the picture decoder library down, its MPEG-2 decoder first. Runs when the game shuts its movie player down
   after a movie (end_movie_playback, through the movie decoder's SFMPV_Finish).
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpv.c MPV_Finish
void MPV_Finish(void) {
    MPVM2V_Finish();
    mpvlib_FreeLc(mpv_lib.pool, MPV_POOL_SIZE);
}

/* Makes a picture decoder with an MPEG-2 decoder of its own. Runs when the game makes its movie player, before a movie
   plays (create_movie_player, through the movie decoder's SFMPV_Create). Out: the decoder, or 0 when all are taken.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpv.c MPV_Create
MpvHn *MPV_Create(void) {
    MpvHn *hn;

    hn = mpvlib_SearchFreeHn();
    if (hn == 0) {
        return 0;
    }
    mpvlib_AllocLc(hn, MPV_HN_SIZE);
    hn = mpvlib_InitHn(hn);
    hn->lower = MPVM2V_Create(hn);
    return hn;
}

/* Finds a picture decoder record that is not in use. Runs from MPV_Create. Out: the record, or 0.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpv.c mpvlib_SearchFreeHn
MpvHn *mpvlib_SearchFreeHn(void) {
    MpvHn *hn = mpv_lib.hn;
    int nhn = mpv_lib.nhn;
    int i;

    for (i = 0; i < nhn; i++, hn++) {
        if (hn->stat == MPV_HN_FREE) {
            return hn;
        }
    }
    return 0;
}

/* Ends a picture decoder: frees its MPEG-2 decoder and gives the record back. Runs when the game removes its movie
   player after a movie (Movie_Destroy, through the movie decoder's sfmpv_DestroySub). Out: 0, or error 0xFF030201
   for a record that is not a valid decoder.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpv.c MPV_Destroy
int MPV_Destroy(MpvHn *hn) {
    if (MPVLIB_CheckHn(hn) != 0) {
        return MPVERR_SetCode(0, 0xFF030201);
    }
    MPVM2V_Destroy(hn);
    mpvlib_FreeLc(hn, MPV_HN_SIZE);
    hn->stat = MPV_HN_FREE;
    return 0;
}

/* Would release memory; empty in this build. MPV_Destroy and MPV_Finish call it.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpv.c mpvlib_FreeLc
void mpvlib_FreeLc(void *p, int size) {
}

/* Sets one numbered setting in every picture decoder in use (each decoder keeps a short list of numbered settings:
   number 8, for example, holds the function it calls after each 16 by 16 dot square of a picture). Runs from
   MPV_SetCond, when the game's movie player changes a setting for all decoders.
   Name: from Monster Hunter's symbol table (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/cri/mpv.c mpvlib_SetCondAll
void mpvlib_SetCondAll(int no, int value) {
    MpvHn *hn = mpv_lib.hn;
    int nhn = mpv_lib.nhn;
    int i;

    for (i = 0; i < nhn; i++, hn++) {
        if (hn->stat == MPV_HN_USED) {
            hn->cond[no] = value;
        }
    }
}

