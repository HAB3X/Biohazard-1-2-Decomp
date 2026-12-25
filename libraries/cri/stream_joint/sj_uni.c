// cc: ee-gcc2.96 -O2 -G0 -DTARGET_PS2
/* BOTH GAMES | libraries > cri > stream joint > sj_uni.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/sj_uni.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/common_11.h"
#include "cri/sj_err.h"

#include "cri/cri_xpts.h"
#include "cri/sj_3.h"

#include "cri/string_5.h"

/* One chain link, 16 bytes: the next link on its line, and the stretch of memory it lists. */
typedef struct SJUNI_CK {
    struct SJUNI_CK* next;
    Sint32 unk4;
    SJCK ck;
} SJUNI_CK;

/* One list pipe's record. The library keeps 64 of them (sjuni_obj). */
typedef struct {
    SJ_OBJ sj;
    Sint8 used;
    Sint8 mode;
    UUID* uuid;
    SJUNI_CK* work;
    Sint32 chunk_count;
    SJUNI_CK* chain_pool;
    SJUNI_CK* lines[4];     /* the first chain link of each of the four lines (0: free space, 1: data; NULL: empty) */
    void (*err_func)(void* obj, Sint32 ecode);
    void* err_obj;
} SJUNI_OBJ;

typedef SJUNI_OBJ* SJUNI;

#define SJUNI_MAX_OBJ 64

void SJUNI_Reset(SJUNI sjuni);
void SJUNI_Destroy(SJUNI sjuni);
UUID* SJUNI_GetUuid(SJUNI sjuni);
void SJUNI_Reset(SJUNI sjuni);
void SJUNI_GetChunk(SJUNI sjuni, Sint32 id, Sint32 nbyte, SJCK* ck);
void SJUNI_UngetChunk(SJUNI sjuni, Sint32 id, SJCK* ck);
void SJUNI_PutChunk(SJUNI sjuni, Sint32 id, SJCK* ck);
Sint32 SJUNI_GetNumData(SJUNI sjuni, Sint32 id);
Sint32 SJUNI_IsGetChunk(SJUNI sjuni, Sint32 id, Sint32 nbyte, Sint32* rbyte);
void SJUNI_EntryErrFunc(SJUNI sjuni, void (*func)(void* obj, Sint32 ecode), void* obj);

SJ_IF sjuni_vtbl = {
    NULL,
    NULL,
    NULL,
    (void *)SJUNI_Destroy,
    (void *)SJUNI_GetUuid,
    (void *)SJUNI_Reset,
    (void *)SJUNI_GetChunk,
    (void *)SJUNI_UngetChunk,
    (void *)SJUNI_PutChunk,
    (void *)SJUNI_GetNumData,
    (void *)SJUNI_IsGetChunk,
    (void *)SJUNI_EntryErrFunc
};

Sint32 sjuni_init_cnt = 0;
SJUNI_OBJ sjuni_obj[SJUNI_MAX_OBJ] = {0};

const UUID sjuni_uuid = {
    0x2E534FA3, 0xAF97, 0x11D2, { 0xA5, 0x27, 0x00, 0x60, 0x08, 0x94, 0x48, 0xBC }
};

void SJUNI_Error(void* obj, Sint32 ecode);


/* Starts the list pipes: the first caller clears all 64 records (a record is the memory that describes one pipe);
   later callers are only counted. ADXT_Init and the movie library's start (mwPlyInitSfdFx) call it.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/sj_uni.c SJUNI_Init
void SJUNI_Init() {
    if (sjuni_init_cnt == 0) {
        memset(sjuni_obj, 0, sizeof(sjuni_obj));
    }

    sjuni_init_cnt += 1;
}


/* Counts one user of the list pipes out; the last one clears all 64 records. ADXT_Finish and the movie library's
   shut-down call it.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/sj_uni.c SJUNI_Finish
void SJUNI_Finish() {
    if (--sjuni_init_cnt == 0) {
        memset(sjuni_obj, 0, sizeof(sjuni_obj));
    }
}


/* Makes a list pipe: a pipe that owns no data memory, only lists of stretches of memory that live elsewhere. (A pipe
   is CRI's queue: one part puts data in, another takes it out.) It has four lines, each a chain of stretches; line 0
   lists free space and line 1 data. In: `mode`, SJUNI_MODE_JOIN (1) to join stretches that touch in memory, or
   SJUNI_MODE_SEPA (0) to keep every stretch separate; `work`, `wksize`, memory for the chain links (16 bytes each,
   so `wksize` / 16 links). Out: the pipe, or 0 when all 64 records are in use.
   The sound output (ps2rna.c) makes one per sound channel in join mode, to hold sound on its way to the second
   processor.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/sj_uni.c SJUNI_Create
SJ SJUNI_Create(Sint32 mode, Sint8* work, Sint32 wksize) {
    SJUNI sjuni;
    Sint32 i;

    /* Step 1. Find a record not in use; none left gives 0. */
    for (i = 0; i < SJUNI_MAX_OBJ; i++) {
        if (sjuni_obj[i].used == 0) {
            break;
        }
    }

    if (i == SJUNI_MAX_OBJ) {
        return NULL;
    }

    /* Step 2. Fill it in: the pipe's table of functions, the mode, the kind mark, the link memory and the default error
       reporter; then empty its lines. */
    sjuni = &sjuni_obj[i];
    sjuni->used = 1;
    sjuni->sj.vtbl = &sjuni_vtbl;
    sjuni->mode = mode;
    sjuni->uuid = &sjuni_uuid;
    sjuni->work = (SJUNI_CK*)work;
    sjuni->chunk_count = wksize / 16; // 16 is the size of SJUNI_CK
    sjuni->err_func = SJUNI_Error;
    sjuni->err_obj = sjuni;
    SJUNI_Reset(sjuni);
    return sjuni;
}


/* Gives a list pipe's record back: clears it, so it can be used for a new pipe. The sound output (ps2rna.c) calls it,
   through the pipe's table of functions, when it lets a channel go.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/sj_uni.c SJUNI_Destroy
void SJUNI_Destroy(SJUNI sjuni) {
    if (sjuni != NULL) {
        memset(sjuni, 0, sizeof(SJUNI_OBJ));
        sjuni->used = 0;
    }
}


/* Gives the pipe's kind mark: a fixed 16-byte number (a UUID) every list pipe shares, so other code can tell a list
   pipe from other kinds. Code reaches it through the pipe's table of functions.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/sj_uni.c SJUNI_GetUuid
UUID* SJUNI_GetUuid(SJUNI sjuni) {
    return sjuni->uuid;
}


/* Sets the function a list pipe calls on an error, and a value handed to it. Code reaches it through the pipe's
   table of functions; nothing in Outbreak was seen to change the default (SJUNI_Error).
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/sj_uni.c SJUNI_EntryErrFunc
void SJUNI_EntryErrFunc(SJUNI sjuni, void (*func)(void* obj, Sint32 ecode), void* obj) {
    sjuni->err_func = func;
    sjuni->err_obj = obj;
}


/* Empties a list pipe: every chain link goes back on the spare chain, and the four lines are empty. SJUNI_Create calls
   it, and code reaches it through the pipe's table of functions.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/sj_uni.c SJUNI_Reset
void SJUNI_Reset(SJUNI sjuni) {
    Sint32 i;
    SJUNI_CK* work = sjuni->work;

    /* Step 1. Link every chain link to the next one, each listing nothing, to make the spare chain. */
    sjuni->chain_pool = work;

    for (i = 0; i < (sjuni->chunk_count - 1); i++) {
        work[i].next = &work[i + 1];
        work[i].ck.data = NULL;
        work[i].ck.len = 0;
    }

    work[i].next = NULL;
    work[i].ck.data = NULL;
    work[i].ck.len = 0;

    /* Step 2. Empty the four lines. */
    for (i = 0; i < 4; i++) {
        sjuni->lines[i] = 0;
    }
}


/* Adds up the bytes of all the stretches on one line of a list pipe. In: `id`, the line, 0 to 3. Out: the total in
   bytes; an unknown line is reported as an error (SJ_ERR_PRM, a bad value) and gives 0. The sound status display
   (adxt_disp_rna_stat) asks it, through the pipe's table of functions.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/sj_uni.c SJUNI_GetNumData
Sint32 SJUNI_GetNumData(SJUNI sjuni, Sint32 id) {
    SJUNI_CK* chunk;
    Sint32 num_data;

    if ((Uint32)id >= 4) {
        if (sjuni->err_func != NULL) {
            sjuni->err_func(sjuni->err_obj, SJ_ERR_PRM);
        }

        return 0;
    }

    chunk = sjuni->lines[id];
    num_data = 0;

    while (chunk != NULL) {
        num_data += chunk->ck.len;
        chunk = chunk->next;
    }

    return num_data;
}


/* Takes the first stretch off one line of a list pipe. In: `id`, the line, 0 to 3; `nbyte`, the most bytes wanted;
   `ck`, where to put the stretch's address (its place in memory) and length (empty when there is none). Code
   reaches it through the pipe's table of functions.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/sj_uni.c SJUNI_GetChunk
void SJUNI_GetChunk(SJUNI sjuni, Sint32 id, Sint32 nbyte, SJCK* ck) {
    SJCK sjck0;
    SJCK sjck1;
    SJUNI_CK* cur;

    /* An unknown line is reported as an error. */
    if ((Uint32)id >= 4) {
        if (sjuni->err_func != NULL) {
            sjuni->err_func(sjuni->err_obj, SJ_ERR_PRM);
        }

        ck->data = NULL;
        ck->len = 0;
        return;
    }

    /* Hold the library's lock (it stops two parts working on a pipe at once) while the line changes. */
    SJCRS_Lock();
    cur = sjuni->lines[id];

    /* The first stretch fits: hand it out whole and put its chain link back on the spare chain. */
    if (cur != NULL) {
        sjck0 = cur->ck;

        if (nbyte >= sjck0.len) {
            *ck = sjck0;
            sjuni->lines[id] = cur->next;
            cur->next = sjuni->chain_pool;
            sjuni->chain_pool = cur;
        /* It is longer than wanted: in "join" mode, cut off the front and leave the rest on the line; otherwise hand
           out nothing. */
        } else if (sjuni->mode == SJUNI_MODE_JOIN) {
            SJ_SplitChunk(&sjck0, nbyte, &sjck0, &sjck1);
            *ck = sjck0;
            cur->ck = sjck1;
        } else {
            ck->data = NULL;
            ck->len = 0;
        }
    } else {
        ck->data = NULL;
        ck->len = 0;
    }

    SJCRS_Unlock();
}


/* Adds a stretch to the end of one line of a list pipe. In join mode a stretch that follows straight on in memory
   from the line's last one is simply joined to it. In: `id`, the line, 0 to 3; `ck`, the stretch. An empty stretch is
   ignored; an unknown line or no spare chain link left is reported as an error. The sound output (ps2rna.c) puts each
   channel's buffer on the free line with it, through the pipe's table of functions.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/sj_uni.c SJUNI_PutChunk
void SJUNI_PutChunk(SJUNI sjuni, Sint32 id, SJCK* ck) {
    SJUNI_CK* last;
    SJUNI_CK* cur;
    SJUNI_CK** next_of_last;

    if ((Uint32)id >= 4) {
        if (sjuni->err_func != NULL) {
            sjuni->err_func(sjuni->err_obj, SJ_ERR_PRM);
        }

        return;
    }

    if (ck->len <= 0 || ck->data == NULL) {
        return;
    }

    /* Hold the library's lock while the line changes. */
    SJCRS_Lock();
    next_of_last = &sjuni->lines[id];
    cur = *next_of_last;
    last = NULL;

    /* Find the line's last stretch. */
    while (cur != NULL) {
        last = cur;
        cur = cur->next;
        next_of_last = &last->next;
    }

    /* Join when possible; otherwise take a spare chain link and hang the stretch on the end. No spare link left is
       reported as an error. */
    if (sjuni->mode == SJUNI_MODE_JOIN && last != NULL && (last->ck.data + last->ck.len == ck->data)) {
        last->ck.len += ck->len;
    } else {
        last = sjuni->chain_pool;

        if (last == NULL) {
            if (sjuni->err_func != NULL) {
                sjuni->err_func(sjuni->err_obj, SJ_ERR_PRM);
            }
        } else {
            sjuni->chain_pool = sjuni->chain_pool->next;
            last->ck = *ck;
            last->next = NULL;
            *next_of_last = last;
        }
    }

    SJCRS_Unlock();
}


/* Puts a stretch back at the front of one line of a list pipe, as if it had not been taken. In join mode a stretch
   that ends where the line's first one begins is joined to it. In: `id`, the line, 0 to 3; `ck`, the stretch. An
   empty stretch is ignored; an unknown line or no spare chain link left is reported as an error. Code reaches it
   through the pipe's table of functions.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/sj_uni.c SJUNI_UngetChunk
void SJUNI_UngetChunk(SJUNI sjuni, Sint32 id, SJCK* ck) {
    SJUNI_CK* temp;

    if ((Uint32)id >= 4) {
        if (sjuni->err_func != NULL) {
            sjuni->err_func(sjuni->err_obj, SJ_ERR_PRM);
        }

        return;
    }

    if (ck->len <= 0 || ck->data == NULL) {
        return;
    }

    /* Hold the library's lock while the line changes. */
    SJCRS_Lock();
    temp = sjuni->lines[id];

    /* Join mode, and the stretch ends where the first one begins: grow the first one backwards. */
    if ((sjuni->mode == SJUNI_MODE_JOIN) && (temp != NULL) && (ck->data + ck->len == temp->ck.data)) {
        temp->ck.data = ck->data;
        temp->ck.len += ck->len;
    } else {
        /* Otherwise take a spare chain link (none left is an error) and put it at the front of the line. */
        temp = sjuni->chain_pool;

        if (temp == NULL) {
            if (sjuni->err_func != NULL) {
                sjuni->err_func(sjuni->err_obj, SJ_ERR_PRM);
            }
        } else {
            sjuni->chain_pool = sjuni->chain_pool->next;
            temp->ck = *ck;
            temp->next = NULL;              /* set twice: the library's code does this */
            temp->next = sjuni->lines[id];
            sjuni->lines[id] = temp;
        }
    }

    SJCRS_Unlock();
}


/* Says whether a stretch of a given size could be taken from a line of a list pipe right now. In: `id`, the line,
   0 to 3; `nbyte`, the size in bytes; `rbyte`, where to put the first stretch's length (0 when the line is empty).
   Out: 1 when it could: in join mode the first stretch must be at least that long; otherwise exactly that long. 0
   when not, or for an unknown line (reported as an error). Code reaches it through the pipe's table of functions.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/sj_uni.c SJUNI_IsGetChunk
Sint32 SJUNI_IsGetChunk(SJUNI sjuni, Sint32 id, Sint32 nbyte, Sint32* rbyte) {
    SJCK ck;

    *rbyte = 0;

    if ((Uint32)id >= 4) {
        if (sjuni->err_func != NULL) {
            sjuni->err_func(sjuni->err_obj, SJ_ERR_PRM);
        }

        return 0;
    }

    if (sjuni->lines[id] == NULL) {
        return 0;
    }

    ck = sjuni->lines[id]->ck;
    *rbyte = ck.len;

    if (sjuni->mode == SJUNI_MODE_JOIN) {
        if (ck.len >= nbyte) {
            return 1;
        } else {
            return 0;
        }
    } else {
        return (ck.len == nbyte);
    }
}


/* Counts the stretches on one line of a list pipe. In: `id`, the line, 0 to 3; unlike the functions above, it does
   not check `id`. Out: the count. No caller found.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/sj_uni.c SJUNI_GetNumChunk
Sint32 SJUNI_GetNumChunk(SJ sj, Sint32 id) {
    SJUNI sjuni = (SJUNI)sj;
    SJUNI_CK* chunk = sjuni->lines[id];
    Sint32 num_chunk = 0;

    while (chunk != NULL) {
        chunk = chunk->next;
        num_chunk += 1;
    }

    return num_chunk;
}


/* Counts the spare chain links a list pipe has left: how many more stretches it could hold. No caller
   found.
   Name: CRI's, from Monster Hunter's symbol list.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/sj_uni.c SJUNI_GetNumChainPool
Sint32 SJUNI_GetNumChainPool(SJ sj) {
    SJUNI sjuni = (SJUNI)sj;
    SJUNI_CK* chunk = sjuni->chain_pool;
    Sint32 num_chain_pool = 0;

    while (chunk != NULL) {
        chunk = chunk->next;
        num_chain_pool += 1;
    }

    return num_chain_pool;
}
