// cc: ee-gcc2.96 -O2 -G0 -DTARGET_PS2
/* BOTH GAMES | libraries > cri > stream joint > sj_mem_0_SJMEM_Create.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/sj_mem.c.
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

typedef struct {
    SJ_OBJ sj;
    Sint32 used;
    UUID* uuid;
    Sint32 data_len;  /* bytes of data still waiting to be read */
    Sint32 read_pos;  /* how far into the memory the reading has got, in bytes */
    Sint8* buf_ptr;
    Sint32 bsize;
    void (*err_func)(void* obj, Sint32 ecode);
    void* err_obj;
} SJMEM_OBJ;

typedef SJMEM_OBJ* SJMEM;

#define SJMEM_MAX_OBJ 32

void SJMEM_Reset(SJMEM sjmem);

void SJMEM_Reset(SJMEM sjmem);

extern SJ_IF sjmem_vtbl;

extern SJMEM_OBJ sjmem_obj[SJMEM_MAX_OBJ];

extern const UUID sjmem_uuid;

void SJMEM_Error(void* obj, Sint32 ecode);

/* Makes a fixed-memory pipe: a pipe over a block of data that is already complete, such as a sound held whole in
   memory. The data can be taken out once, from start to end. In: `data`, `bsize`, the block. Out: the pipe, or 0 when
   all the records are in use.
   Name: CRI's, from Monster Hunter's symbol list. The sound player makes one when it plays a sound held whole in memory
   (ADXT_StartMem2, ADXT_StartMemIdx), and the movie decoder for each picture's data (MPV_DecodeFrm).
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/sj_mem.c SJMEM_Create
SJ SJMEM_Create(Sint8* data, Sint32 bsize)  {
    SJMEM sjmem;
    Sint32 i;

    /* Find a free record, fill it in, and set it to "all the data is waiting". */
    for (i = 0; i < SJMEM_MAX_OBJ; i++) {
        if (sjmem_obj[i].used == 0) {
            break;
        }
    }

    if (i == SJMEM_MAX_OBJ) {
        return NULL;
    }

    sjmem = &sjmem_obj[i];
    sjmem->used = 1;
    sjmem->sj.vtbl = &sjmem_vtbl;
    sjmem->buf_ptr = data;
    sjmem->bsize = bsize;
    sjmem->uuid = &sjmem_uuid;
    sjmem->err_func = SJMEM_Error;
    sjmem->err_obj = sjmem;
    SJMEM_Reset(sjmem);
    return sjmem;
}

void SJMEM_Reset(SJMEM sjmem);
