// cc: ee-gcc2.96 -O2 -G0 -DTARGET_PS2
/* BOTH GAMES | libraries > cri > stream joint > sj_mem_0_SJMEM_UngetChunk.c */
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
#define MAX(a, b) ((a) < (b) ? (b) : (a))

void SJMEM_UngetChunk(SJMEM sjmem, Sint32 id, SJCK* ck);

/* Puts back a stretch of data just taken from a fixed-memory pipe, so it will be given out again. Only the stretch
   taken last can go back; anything else is reported as an error, but the pipe's counts have already been moved back
   by then, so a wrong stretch still changes them. In: `id`, the line (1); `ck`, the stretch.
   Name: CRI's, from Monster Hunter's symbol list. Pipe code reaches it through the pipe's table of functions (no code
   calls it by name), whenever a sound held whole in memory or a movie picture is read from a fixed-memory pipe.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/sj_mem.c SJMEM_UngetChunk
void SJMEM_UngetChunk(SJMEM sjmem, Sint32 id, SJCK* ck)  {
    if ((ck->len <= 0) || (ck->data == NULL)) {
        return;
    }

    SJCRS_Lock(); /* the lock: stops another part of the game using a pipe at the same moment */

    if (id == 0) {
        if (sjmem->err_func != NULL) {
            sjmem->err_func(sjmem->err_obj, SJ_ERR_PRM);
        }
    } else if (id == 1) {
        /* Move the reading back by the stretch's length (never before the start), and count its bytes as waiting
           again (never more than the memory holds). */
        sjmem->read_pos = MAX(sjmem->read_pos - ck->len, 0);
        sjmem->data_len = MIN(sjmem->bsize, sjmem->data_len + ck->len);

        /* Check it was the stretch taken last: it must start where the reading now is. */

        if (sjmem->read_pos != (ck->data - sjmem->buf_ptr)) {
            if (sjmem->err_func != NULL) {
                sjmem->err_func(sjmem->err_obj, SJ_ERR_PRM);
            }
        }
    } else {
        ck->len = 0;
        ck->data = NULL;

        if (sjmem->err_func != NULL) {
            sjmem->err_func(sjmem->err_obj, SJ_ERR_PRM);
        }
    }

    SJCRS_Unlock();
}
