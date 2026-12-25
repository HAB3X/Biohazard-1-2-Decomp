// cc: ee-gcc2.96 -O2 -G0 -DTARGET_PS2
/* BOTH GAMES | libraries > cri > stream joint > sj_mem_0_SJMEM_GetChunk.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/sj_mem.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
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

#define MIN(a, b) ((a) < (b) ? (a) : (b))

void SJMEM_GetChunk(SJMEM sjmem, Sint32 id, Sint32 nbyte, SJCK* ck);

/* Takes the next stretch of data out of a fixed-memory pipe. A pipe has two lines: line 1 is data waiting to be used,
   line 0 is free room; this kind of pipe never has free room. In: `sjmem`, the pipe; `id`, the line; `nbyte`, the most
   wanted; `ck`, where to put the stretch's address and length. An unknown line is reported as an error.
   Name: CRI's, from Monster Hunter's symbol list. Pipe code reaches it through the pipe's table of functions (no code
   calls it by name), whenever a sound held whole in memory or a movie picture is read from a fixed-memory pipe.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/sj_mem.c SJMEM_GetChunk
void SJMEM_GetChunk(SJMEM sjmem, Sint32 id, Sint32 nbyte, SJCK* ck)  {
    Sint32 len;

    SJCRS_Lock(); /* the lock: stops another part of the game using a pipe at the same moment */

    if (id == 0) {
        ck->len = 0;
        ck->data = NULL;
    } else if (id == 1) {
        /* Give out as much as is waiting, up to the amount asked for, from where the reading has got to; then move
           the reading on past it. */
        len = sjmem->data_len;
        len = MIN(len, nbyte);
        ck->len = len;
        ck->data = sjmem->buf_ptr + sjmem->read_pos;
        sjmem->read_pos += len;
        sjmem->data_len -= ck->len;
    } else {
        ck->len = 0;
        ck->data = NULL;

        if (sjmem->err_func != NULL) {
            sjmem->err_func(sjmem->err_obj, SJ_ERR_PRM);
        }
    }

    SJCRS_Unlock();
}
