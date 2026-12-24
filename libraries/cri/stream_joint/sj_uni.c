// cc: ee-gcc2.96 -O2 -G0 -DTARGET_PS2
/* BOTH GAMES | libraries > cri > stream joint > sj_uni.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/sj_uni.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#include "cri/common_11.h"
#include "cri/sj_err.h"

#include "cri/cri_xpts.h"
#include "cri/sj_3.h"

#include "cri/string_5.h"

typedef struct SJUNI_CK {
    struct SJUNI_CK* next;
    Sint32 unk4;
    SJCK ck;
} SJUNI_CK;

typedef struct {
    SJ_OBJ sj;
    Sint8 used;
    Sint8 mode;
    UUID* uuid;
    SJUNI_CK* work;
    Sint32 chunk_count;
    SJUNI_CK* chain_pool;
    SJUNI_CK* unk18[4];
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


/* Starts the list pipes. The first caller clears all the records; later callers are only counted.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/sj_uni.c SJUNI_Init
void SJUNI_Init() {
    if (sjuni_init_cnt == 0) {
        memset(sjuni_obj, 0, sizeof(sjuni_obj));
    }

    sjuni_init_cnt += 1;
}


/* Counts one user of the list pipes out; the last one clears all the records.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/sj_uni.c SJUNI_Finish
void SJUNI_Finish() {
    if (--sjuni_init_cnt == 0) {
        memset(sjuni_obj, 0, sizeof(sjuni_obj));
    }
}


/* Makes a list pipe: a pipe that owns no data memory, only lists of stretches that live elsewhere. It has four lines,
   each a chain of stretches. In: `mode`, how stretches are joined; `work`, `wksize`, memory for the chain links (16
   bytes each). Out: the pipe, or 0 when all the records are in use.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/sj_uni.c SJUNI_Create
SJ SJUNI_Create(Sint32 mode, Sint8* work, Sint32 wksize) {
    SJUNI sjuni;
    Sint32 i;

    for (i = 0; i < SJUNI_MAX_OBJ; i++) {
        if (sjuni_obj[i].used == 0) {
            break;
        }
    }

    if (i == SJUNI_MAX_OBJ) {
        return NULL;
    }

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


/* Gives a list pipe's record back.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/sj_uni.c SJUNI_Destroy
void SJUNI_Destroy(SJUNI sjuni) {
    if (sjuni != NULL) {
        memset(sjuni, 0, sizeof(SJUNI_OBJ));
        sjuni->used = 0;
    }
}


/* Gives the fixed mark that says which kind of pipe this is.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/sj_uni.c SJUNI_GetUuid
UUID* SJUNI_GetUuid(SJUNI sjuni) {
    return sjuni->uuid;
}


/* Sets the function a list pipe calls on an error, and a value handed to it.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/sj_uni.c SJUNI_EntryErrFunc
void SJUNI_EntryErrFunc(SJUNI sjuni, void (*func)(void* obj, Sint32 ecode), void* obj) {
    sjuni->err_func = func;
    sjuni->err_obj = obj;
}


/* Empties a list pipe: every chain link goes back on the spare chain, and the four lines are empty.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/sj_uni.c SJUNI_Reset
void SJUNI_Reset(SJUNI sjuni) {
    Sint32 i;
    SJUNI_CK* work = sjuni->work;

    sjuni->chain_pool = work;

    for (i = 0; i < (sjuni->chunk_count - 1); i++) {
        work[i].next = &work[i + 1];
        work[i].ck.data = NULL;
        work[i].ck.len = 0;
    }

    work[i].next = NULL;
    work[i].ck.data = NULL;
    work[i].ck.len = 0;

    for (i = 0; i < 4; i++) {
        sjuni->unk18[i] = 0;
    }
}


/* Adds up the bytes of all the stretches on one line of a list pipe. In: `id`, the line, 0 to 3. An unknown line is
   reported as an error and gives 0.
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

    chunk = sjuni->unk18[id];
    num_data = 0;

    while (chunk != NULL) {
        num_data += chunk->ck.len;
        chunk = chunk->next;
    }

    return num_data;
}


/* Takes the first stretch off one line of a list pipe. In: `id`, the line, 0 to 3; `nbyte`, the most wanted; `ck`,
   where to put the stretch's address and length (empty when there is none).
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

    SJCRS_Lock();
    cur = sjuni->unk18[id];

    /* The first stretch fits: hand it out whole and put its chain link back on the spare chain. */
    if (cur != NULL) {
        sjck0 = cur->ck;

        if (nbyte >= sjck0.len) {
            *ck = sjck0;
            sjuni->unk18[id] = cur->next;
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


/* Adds a stretch to the end of one line of a list pipe. In "join" mode a stretch that follows straight on in memory
   from the line's last one is simply joined to it. In: `id`, the line; `ck`, the stretch.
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

    SJCRS_Lock();
    next_of_last = &sjuni->unk18[id];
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


/* Puts a stretch back at the front of one line of a list pipe, as if it had not been taken. In "join" mode a stretch
   that ends where the line's first one begins is joined to it. In: `id`, the line; `ck`, the stretch.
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

    SJCRS_Lock();
    temp = sjuni->unk18[id];

    if ((sjuni->mode == SJUNI_MODE_JOIN) && (temp != NULL) && (ck->data + ck->len == temp->ck.data)) {
        temp->ck.data = ck->data;
        temp->ck.len += ck->len;
    } else {
        temp = sjuni->chain_pool;

        if (temp == NULL) {
            if (sjuni->err_func != NULL) {
                sjuni->err_func(sjuni->err_obj, SJ_ERR_PRM);
            }
        } else {
            sjuni->chain_pool = sjuni->chain_pool->next;
            temp->ck = *ck;
            temp->next = NULL;
            temp->next = sjuni->unk18[id];
            sjuni->unk18[id] = temp;
        }
    }

    SJCRS_Unlock();
}


/* Says whether a stretch of a given size could be taken from a line of a list pipe right now. In: `id`, the line;
   `nbyte`, the size; `rbyte`, where to put the first stretch's length. Out: 1 when it could: in "join" mode the first
   stretch must be at least that long; otherwise exactly that long.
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

    if (sjuni->unk18[id] == NULL) {
        return 0;
    }

    ck = sjuni->unk18[id]->ck;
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


/* Counts the stretches on one line of a list pipe.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/sj_uni.c SJUNI_GetNumChunk
Sint32 SJUNI_GetNumChunk(SJ sj, Sint32 id) {
    SJUNI sjuni = (SJUNI)sj;
    SJUNI_CK* chunk = sjuni->unk18[id];
    Sint32 num_chunk = 0;

    while (chunk != NULL) {
        chunk = chunk->next;
        num_chunk += 1;
    }

    return num_chunk;
}


/* Counts the spare chain links a list pipe has left: how many more stretches it could hold.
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
