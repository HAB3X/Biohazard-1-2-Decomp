// cc: ee-gcc2.96 -O2 -G0 -DTARGET_PS2
/* BOTH GAMES | libraries > cri > stream joint > sj_mem_0_SJMEM_Destroy.c */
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

void SJMEM_Destroy(SJMEM sjmem);

/* Gives a fixed-memory pipe's record back.
   Name: CRI's, from Monster Hunter's symbol list. Pipe code reaches it through the pipe's table of functions (no code
   calls it by name), whenever a sound held whole in memory or a movie picture is read from a fixed-memory pipe.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/sj_mem.c SJMEM_Destroy
void SJMEM_Destroy(SJMEM sjmem)  {
    if (sjmem != NULL) {
        memset(sjmem, 0, sizeof(SJMEM_OBJ));
        sjmem->used = 0;
    }
}
