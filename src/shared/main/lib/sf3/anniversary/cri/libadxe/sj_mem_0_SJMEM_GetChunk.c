// cc: ee-gcc2.96 -O2 -G0 -DXPT_TGT_EE -DTARGET_PS2
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/sj_mem.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#include "sf3/common.h"
#include "sf3/private/libadxe/sj_err.h"

#include "sf3/cri_xpts.h"
#include "sf3/sj.h"

#include "sf3/string.h"

typedef struct {
    SJ_OBJ sj;
    Sint32 used;
    UUID* uuid;
    Sint32 unkC;
    Sint32 unk10;
    Sint8* buf_ptr;
    Sint32 bsize;
    void (*err_func)(void* obj, Sint32 ecode);
    void* err_obj;
} SJMEM_OBJ;

typedef SJMEM_OBJ* SJMEM;

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) < (b) ? (b) : (a))
#define SJMEM_MAX_OBJ 32

void SJMEM_Reset(SJMEM sjmem);
void SJMEM_Destroy(SJMEM sjmem);
UUID* SJMEM_GetUuid(SJMEM sjmem);
void SJMEM_Reset(SJMEM sjmem);
void SJMEM_GetChunk(SJMEM sjmem, Sint32 id, Sint32 nbyte, SJCK* ck);
void SJMEM_UngetChunk(SJMEM sjmem, Sint32 id, SJCK* ck);
void SJMEM_PutChunk(SJMEM sjmem, Sint32 id, SJCK* ck);
Sint32 SJMEM_GetNumData(SJMEM sjmem, Sint32 id);
Sint32 SJMEM_IsGetChunk(SJMEM sjmem, Sint32 id, Sint32 nbyte, Sint32* rbyte);
void SJMEM_EntryErrFunc(SJMEM sjmem, void (*func)(void* obj, Sint32 ecode), void* obj);

extern SJ_IF sjmem_vtbl;

extern Sint32 sjmem_init_cnt;
extern SJMEM_OBJ sjmem_obj[SJMEM_MAX_OBJ];

extern const UUID sjmem_uuid;

void SJMEM_Error(void* obj, Sint32 ecode);

void SJMEM_Init();

void SJMEM_Finish();

SJ SJMEM_Create(Sint8* data, Sint32 bsize);

void SJMEM_Destroy(SJMEM sjmem);

UUID* SJMEM_GetUuid(SJMEM sjmem);

void SJMEM_EntryErrFunc(SJMEM sjmem, void (*func)(void* obj, Sint32 ecode), void* obj);

void SJMEM_Reset(SJMEM sjmem);

Sint32 SJMEM_GetNumData(SJMEM sjmem, Sint32 id);


// src: SF3 src/anniversary/cri/libadxe/sj_mem.c SJMEM_GetChunk
void SJMEM_GetChunk(SJMEM sjmem, Sint32 id, Sint32 nbyte, SJCK* ck) {
    Sint32 len;

    SJCRS_Lock();

    if (id == 0) {
        ck->len = 0;
        ck->data = NULL;
    } else if (id == 1) {
        len = sjmem->unkC;
        len = MIN(len, nbyte);
        ck->len = len;
        ck->data = sjmem->buf_ptr + sjmem->unk10;
        sjmem->unk10 += len;
        sjmem->unkC -= ck->len;
    } else {
        ck->len = 0;
        ck->data = NULL;

        if (sjmem->err_func != NULL) {
            sjmem->err_func(sjmem->err_obj, SJ_ERR_PRM);
        }
    }

    SJCRS_Unlock();
}

void SJMEM_PutChunk(SJMEM sjmem, Sint32 id, SJCK* ck);

void SJMEM_UngetChunk(SJMEM sjmem, Sint32 id, SJCK* ck);

Sint32 SJMEM_IsGetChunk(SJMEM sjmem, Sint32 id, Sint32 nbyte, Sint32* rbyte);

Sint8* SJMEM_GetBufPtr(SJMEM sjmem);

Sint32 SJMEM_GetBufSize(SJMEM sjmem);
