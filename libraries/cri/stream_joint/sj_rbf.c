// cc: ee-gcc2.96 -O2 -G0 -DTARGET_PS2
/* BOTH GAMES | libraries > cri > stream joint > sj_rbf.c */
/* Ring pipes ("SJRBF"): blocks of memory used round and round, where streamed sound and movie data waits between being
   read from the disc and being played. The ADX sound player (ADXT_Create, adxt.c) makes one for the disc data and one
   per sound channel; the movie player makes one too (SFADXT_Create, sfadx_scan4.c). Each pipe has two lines: line 0 is
   free room to write into, line 1 is data waiting to be used. Every change happens under the pipes' lock
   (SJCRS_Lock, sjcrs.c), so the disc reader and the player never change one pipe at the same moment.
   From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/sj_rbf.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "cri/common_11.h"
#include "cri/sj_err.h"
#include "cri/sj_rbf.h"
#include "cri/cri_xpts.h"
#include "cri/string_5.h"

typedef struct {
    SJ_OBJ sj;                                 // 0x00
    Sint32 used;                               // 0x04
    UUID* uuid;                                // 0x08
    Sint32 data_len;                           // 0x0C: bytes of data waiting (line 1)
    Sint32 free_len;                           // 0x10: bytes of free room (line 0)
    Sint32 free_pos;                           // 0x14: where the free room starts in the ring
    Sint32 data_pos;                           // 0x18: where the waiting data starts in the ring
    Sint8* buf;                                // 0x1C: the pipe's memory
    Sint32 bsize;                              // 0x20: the ring's size in bytes
    Sint32 xsize;                              // 0x24: the spare tail's size in bytes
    Sint32 free_taken;                         // 0x28: running byte counts, for checking: free room taken,
    Sint32 free_put;                           // 0x2C: free room given back,
    Sint32 data_taken;                         // 0x30: data taken,
    Sint32 data_put;                           // 0x34: data put in
    void (*err_func)(void* obj, Sint32 ecode); // 0x38
    void* err_obj;                             // 0x3C
} SJRBF_OBJ;

typedef SJRBF_OBJ* SJRBF;

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define SJRBF_MAX_OBJ 256

void SJRBF_Reset(SJRBF sjrbf);

void SJRBF_Destroy(SJRBF sjrbf);

UUID* SJRBF_GetUuid(SJRBF sjrbf);

void SJRBF_Reset(SJRBF sjrbf);

void SJRBF_GetChunk(SJRBF sjrbf, Sint32 id, Sint32 nbyte, SJCK* ck);

void SJRBF_UngetChunk(SJRBF sjrbf, Sint32 id, SJCK* ck);

void SJRBF_PutChunk(SJRBF sjrbf, Sint32 id, SJCK* ck);

Sint32 SJRBF_GetNumData(SJRBF sjrbf, Sint32 id);

Sint32 SJRBF_IsGetChunk(SJRBF sjrbf, Sint32 id, Sint32 nbyte, Sint32* rbyte);

void SJRBF_EntryErrFunc(SJRBF sjrbf, void (*func)(void* obj, Sint32 ecode), void* obj);

#ifdef VERSION_F2
#define SJRBF_BUILD_STR D_002262A8
#else
#define SJRBF_BUILD_STR D_0021F6A8
#endif
extern Char8 SJRBF_BUILD_STR[];

Char8* volatile sj_build = SJRBF_BUILD_STR;

SJ_IF sjrbf_vtbl = {
    NULL,
    NULL,
    NULL,
    (void *)SJRBF_Destroy,
    (void *)SJRBF_GetUuid,
    (void *)SJRBF_Reset,
    (void *)SJRBF_GetChunk,
    (void *)SJRBF_UngetChunk,
    (void *)SJRBF_PutChunk,
    (void *)SJRBF_GetNumData,
    (void *)SJRBF_IsGetChunk,
    (void *)SJRBF_EntryErrFunc
};

Sint32 sjrbf_init_cnt = 0;

SJRBF_OBJ sjrbf_obj[SJRBF_MAX_OBJ] = {0};

const UUID sjrbf_uuid = {
    0x3B9A9E81, 0x0DBB, 0x11D2, { 0xA6, 0xBF, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00 }
};

void SJRBF_Error(void* obj, Sint32 ecode);

/* Starts the ring pipes. The first caller clears all 256 pipe records (one record holds one pipe's state); later
   callers are only counted. The ADX sound player calls it while it starts up.
   Name: from Street Fighter III 3rd Strike's decomp (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/sj_rbf.c SJRBF_Init
void SJRBF_Init()  {
    sj_build; /* Reads the library's version text once and does nothing with it; the original program has this read, and
                 it keeps the text in the finished program. */

    SJCRS_Lock();

    if (sjrbf_init_cnt == 0) {
        memset(sjrbf_obj, 0, sizeof(sjrbf_obj));
    }

    sjrbf_init_cnt += 1;
    SJCRS_Unlock();
}

/* Counts one user of the ring pipes out; the last one clears all 256 pipe records. Called when the sound player
   shuts down.
   Name: from Street Fighter III 3rd Strike's decomp (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/sj_rbf.c SJRBF_Finish
void SJRBF_Finish()  {
    SJCRS_Lock();

    if (--sjrbf_init_cnt == 0) {
        memset(sjrbf_obj, 0, sizeof(sjrbf_obj));
    }

    SJCRS_Unlock();
}

/* Makes a ring pipe: a block of memory used round and round, the usual way streamed sound and movie data waits between
   being read from the disc and being played. A spare tail after the block holds a copy of the block's start, so a
   stretch that crosses the end can still be handed out in one piece. In: `buf`, the memory; `bsize`, the ring's size;
   `xsize`, the tail's size (all in bytes). Out: the pipe, or 0 when all 256 records are in use. The sound player calls
   it when it sets up a sound stream; the movie player when it sets up a movie.
   Name: from Street Fighter III 3rd Strike's decomp (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/sj_rbf.c SJRBF_Create
SJ SJRBF_Create(Sint8* buf, Sint32 bsize, Sint32 xsize)  {
    SJRBF sjrbf;
    Sint32 i;

    SJCRS_Lock();

    /* Find the first unused record. */
    for (i = 0; i < SJRBF_MAX_OBJ; i++) {
        if (sjrbf_obj[i].used == 0) {
            break;
        }
    }

    sjrbf = NULL;

    /* Fill it in: mark it used, give it the pipe's list of functions, the memory and sizes, its kind mark and the
       default error function, then empty it. */
    if (i != SJRBF_MAX_OBJ) {
        sjrbf = &sjrbf_obj[i];
        sjrbf->used = 1;
        sjrbf->sj.vtbl = &sjrbf_vtbl;
        sjrbf->buf = buf;
        sjrbf->bsize = bsize;
        sjrbf->xsize = xsize;
        sjrbf->uuid = &sjrbf_uuid;
        sjrbf->err_func = SJRBF_Error;
        sjrbf->err_obj = sjrbf;
        SJRBF_Reset(sjrbf);
    }

    SJCRS_Unlock();
    return sjrbf;
}

/* Gives a ring pipe's record back: clears it so SJRBF_Create can use it again. Called when a stream or movie ends.
   Name: from Street Fighter III 3rd Strike's decomp (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/sj_rbf.c SJRBF_Destroy
void SJRBF_Destroy(SJRBF sjrbf)  {
    SJCRS_Lock();

    if (sjrbf != NULL) {
        memset(sjrbf, 0, sizeof(SJRBF_OBJ));
        sjrbf->used = 0;
    }

    SJCRS_Unlock();
}

/* Gives the pipe's kind mark: a 16-byte number every ring pipe shares (sjrbf_uuid), which other pipe code checks to
   tell a ring pipe from the other kinds.
   Name: from Street Fighter III 3rd Strike's decomp (CRI's own name).
   Pipe code reaches it through the pipe's table of functions; no code calls it by name.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/sj_rbf.c SJRBF_GetUuid
UUID* SJRBF_GetUuid(SJRBF sjrbf)  {
    return sjrbf->uuid;
}

/* Sets the function a ring pipe calls on an error (a bad line number), and a value handed to it. Other CRI code can set
   it through the pipe's list of functions; SJRBF_Create sets the default, SJRBF_Error.
   Name: from Street Fighter III 3rd Strike's decomp (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/sj_rbf.c SJRBF_EntryErrFunc
void SJRBF_EntryErrFunc(SJRBF sjrbf, void (*func)(void* obj, Sint32 ecode), void* obj)  {
    sjrbf->err_func = func;
    sjrbf->err_obj = obj;
}

/* Empties a ring pipe: no data waiting, all of it free room, both lines starting at the ring's start, and the four
   running counts back to 0. Runs when a pipe is made, and when other CRI code resets the pipe through its list of functions.
   Name: from Street Fighter III 3rd Strike's decomp (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/sj_rbf.c SJRBF_Reset
void SJRBF_Reset(SJRBF sjrbf)  {
    SJCRS_Lock();
    sjrbf->data_put = 0;
    sjrbf->data_len = 0;
    sjrbf->free_pos = 0;
    sjrbf->data_pos = 0;
    sjrbf->free_taken = 0;
    sjrbf->free_put = 0;
    sjrbf->data_taken = 0;
    sjrbf->free_len = sjrbf->bsize;
    SJCRS_Unlock();
}

/* Says how many bytes are on a line of a ring pipe: data waiting (line 1) or free room (line 0). An unknown line is
   reported as an error. Other CRI code asks it, through the pipe's list of functions, how much is ready to play or free to read into.
   Name: from Street Fighter III 3rd Strike's decomp (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/sj_rbf.c SJRBF_GetNumData
Sint32 SJRBF_GetNumData(SJRBF sjrbf, Sint32 id)  {
    if (id == 1) {
        return sjrbf->data_len;
    } else if (id == 0) {
        return sjrbf->free_len;
    } else {
        if (sjrbf->err_func != NULL) {
            sjrbf->err_func(sjrbf->err_obj, SJ_ERR_PRM);
        }

        return 0;
    }
}

/* Takes a stretch out of a ring pipe: free room to write into (line 0) or waiting data to use (line 1). The stretch is
   one piece of memory; it stops at the ring's end plus the spare tail. In: `id`, the line; `nbyte`, the most wanted;
   `ck`, where to put the stretch's start (its place in memory) and length in bytes. A bad line gives an empty stretch
   and an error.
   Name: from Street Fighter III 3rd Strike's decomp (CRI's own name).
   Pipe code reaches it through the pipe's table of functions (no code calls it by name), each time sound or movie data
   moves through a ring pipe.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/sj_rbf.c SJRBF_GetChunk
void SJRBF_GetChunk(SJRBF sjrbf, Sint32 id, Sint32 nbyte, SJCK* ck)  {
    SJCRS_Lock();

    /* Free room: as much as is free, fits before the end of the tail, and was asked for. Move the write point round
       the ring. */
    if (id == 0) {
        ck->len = MIN(MIN(sjrbf->free_len, sjrbf->bsize - sjrbf->free_pos + sjrbf->xsize), nbyte);
        ck->data = sjrbf->buf + sjrbf->free_pos;
        sjrbf->free_pos = (sjrbf->free_pos + ck->len) % sjrbf->bsize;
        sjrbf->free_len -= ck->len;
        sjrbf->free_taken += ck->len;
    /* Waiting data: the same from the read point. */
    } else if (id == 1) {
        ck->len = MIN(MIN(sjrbf->data_len, sjrbf->bsize - sjrbf->data_pos + sjrbf->xsize), nbyte);
        ck->data = sjrbf->buf + sjrbf->data_pos;
        sjrbf->data_pos = (sjrbf->data_pos + ck->len) % sjrbf->bsize;
        sjrbf->data_len -= ck->len;
        sjrbf->data_taken += ck->len;
    } else {
        ck->len = 0;
        ck->data = NULL;

        if (sjrbf->err_func != NULL) {
            sjrbf->err_func(sjrbf->err_obj, SJ_ERR_PRM);
        }
    }

    SJCRS_Unlock();
}

/* Hands a stretch back into a ring pipe on the other line: room that has been filled becomes waiting data (line 1);
   data that has been used becomes free room (line 0). In: `id`, the line it goes onto; `ck`, the stretch. An empty
   stretch is ignored.
   Name: from Street Fighter III 3rd Strike's decomp (CRI's own name).
   Pipe code reaches it through the pipe's table of functions (no code calls it by name), each time sound or movie data
   moves through a ring pipe.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/sj_rbf.c SJRBF_PutChunk
void SJRBF_PutChunk(SJRBF sjrbf, Sint32 id, SJCK* ck)  {
    ptrdiff_t overrun; /* bytes that ran past the ring's end into the tail */
    ptrdiff_t pos;     /* first the stretch's start, then its end, as places in the ring (in bytes) */

    if ((ck->len <= 0) || (ck->data == NULL)) {
        return;
    }

    SJCRS_Lock();

    /* Filled room becomes data. Keep the tail and the ring's start as copies of each other: data written at the ring's
       start is copied into the tail, and data written into the tail is copied to the ring's start. */
    if (id == 1) {
        pos = ck->data - sjrbf->buf;
        sjrbf->data_len += ck->len;

        if (pos < sjrbf->xsize) {
            memcpy(sjrbf->buf + (sjrbf->bsize + pos), ck->data, MIN(ck->len, sjrbf->xsize - pos));
        }

        pos = (ck->data - sjrbf->buf) + ck->len;

        if (sjrbf->bsize < pos) {
            overrun = MIN(ck->len, pos - (ptrdiff_t)sjrbf->bsize);
            memcpy(sjrbf->buf, sjrbf->buf + (pos - overrun), overrun);
        }

        sjrbf->data_put += ck->len;
    /* Used data becomes free room. */
    } else if (id == 0) {
        sjrbf->free_len += ck->len;
        sjrbf->free_put += ck->len;
    } else {
        ck->len = 0;
        ck->data = NULL;

        if (sjrbf->err_func != NULL) {
            sjrbf->err_func(sjrbf->err_obj, SJ_ERR_PRM);
        }
    }

    SJCRS_Unlock();
}

/* Puts back a stretch just taken from a ring pipe, onto the line it came from, as if it had not been taken. Only the
   stretch taken last can go back; anything else is reported as an error. Either way the line's "taken" count goes down
   by the stretch's length, even when the stretch is refused. In: `id`, the line; `ck`, the stretch. An empty stretch
   is ignored. Other CRI code calls it through the pipe's list of functions.
   Name: from Street Fighter III 3rd Strike's decomp (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/sj_rbf.c SJRBF_UngetChunk
void SJRBF_UngetChunk(SJRBF sjrbf, Sint32 id, SJCK* ck)  {
    Sint32 a;
    Sint32 b;

    if ((ck->len <= 0) || (ck->data == NULL)) {
        return;
    }

    SJCRS_Lock();

    if (id == 0) {
        /* Free room: `a` is where the free room would start if the stretch went back, `b` where the stretch starts
           (both as places in the ring). They agree only for the stretch taken last. */
        a = (sjrbf->free_pos + sjrbf->bsize - ck->len) % sjrbf->bsize;
        b = (Sint32)(ck->data - sjrbf->buf) % sjrbf->bsize;

        /* The stretch taken last: move the write point back and give the room back. Anything else is an error. */
        if (a == b) {
            sjrbf->free_pos = a;
            sjrbf->free_len += ck->len;
        } else {
            if (sjrbf->err_func != NULL) {
                sjrbf->err_func(sjrbf->err_obj, SJ_ERR_PRM);
            }
        }

        sjrbf->free_taken -= ck->len; /* lowered even when refused */
    } else if (id == 1) {
        /* Waiting data: the same check on the data line. */
        a = (sjrbf->data_pos + sjrbf->bsize - ck->len) % sjrbf->bsize;
        b = (Sint32)(ck->data - sjrbf->buf) % sjrbf->bsize;

        if (a == b) {
            sjrbf->data_pos = a;
            sjrbf->data_len += ck->len;
        } else {
            if (sjrbf->err_func != NULL) {
                sjrbf->err_func(sjrbf->err_obj, SJ_ERR_PRM);
            }
        }

        sjrbf->data_taken -= ck->len; /* lowered even when refused */
    } else {
        /* A bad line: empty the stretch and report it. */
        ck->len = 0;
        ck->data = NULL;

        if (sjrbf->err_func != NULL) {
            sjrbf->err_func(sjrbf->err_obj, SJ_ERR_PRM);
        }
    }

    SJCRS_Unlock();
}

/* Says whether a stretch of a given size could be taken from a line of a ring pipe right now, in one piece, without
   taking it. In: `id`, the line; `nbyte`, the size; `rbyte`, where to put how much could be had. Out: 1 when the full
   size could. The same sums as SJRBF_GetChunk, with nothing moved.
   Name: from Street Fighter III 3rd Strike's decomp (CRI's own name).
   Pipe code reaches it through the pipe's table of functions; no code calls it by name.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/sj_rbf.c SJRBF_IsGetChunk
Sint32 SJRBF_IsGetChunk(SJRBF sjrbf, Sint32 id, Sint32 nbyte, Sint32* rbyte)  {
    Sint32 avail; /* the bytes that could be had in one piece */

    SJCRS_Lock();

    /* As much as is on the line, fits before the end of the tail, and was asked for. A bad line gives 0 and an error. */
    if (id == 0) {
        avail = MIN(sjrbf->free_len, sjrbf->bsize - sjrbf->free_pos + sjrbf->xsize);
        avail = MIN(avail, nbyte);
    } else if (id == 1) {
        avail = MIN(sjrbf->data_len, sjrbf->bsize - sjrbf->data_pos + sjrbf->xsize);
        avail = MIN(avail, nbyte);
    } else {
        avail = 0;

        if (sjrbf->err_func != NULL) {
            sjrbf->err_func(sjrbf->err_obj, SJ_ERR_PRM);
        }
    }

    *rbyte = avail;
    SJCRS_Unlock();
    return avail == nbyte;
}

/* Gives where a ring pipe's memory starts. The ADX decoder (adxsjd.c) and the movie code
   (mwsfd_scan4.c) call it to reach the pipe's memory directly.
   Name: from Street Fighter III 3rd Strike's decomp (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/sj_rbf.c SJRBF_GetBufPtr
void* SJRBF_GetBufPtr(SJ sj)  {
    SJRBF sjrbf = (SJRBF)sj;
    return sjrbf->buf;
}

/* Gives the size of a ring pipe's ring in bytes (the spare tail not counted), for the same callers as SJRBF_GetBufPtr.
   Name: from Street Fighter III 3rd Strike's decomp (CRI's own name).
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/sj_rbf.c SJRBF_GetBufSize
Sint32 SJRBF_GetBufSize(SJ sj)  {
    SJRBF sjrbf = (SJRBF)sj;
    return sjrbf->bsize;
}
