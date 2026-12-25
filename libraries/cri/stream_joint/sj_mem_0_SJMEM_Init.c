// cc: ee-gcc2.96 -O2 -G0 -DTARGET_PS2
/* BOTH GAMES | libraries > cri > stream joint > sj_mem_0_SJMEM_Init.c */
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

#define SJMEM_MAX_OBJ 32

extern Sint32 sjmem_init_cnt;

SJMEM_OBJ sjmem_obj[SJMEM_MAX_OBJ] = {0};

/* Starts the fixed-memory pipes. The first caller clears all the records; later callers are only counted.
   Name: CRI's, from Monster Hunter's symbol list. Runs when the sound library (ADXT_Init) or the movie library
   (mwPlyInitSfdFx) starts.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/sj_mem.c SJMEM_Init
void SJMEM_Init()  {
    if (sjmem_init_cnt == 0) {
        memset(sjmem_obj, 0, sizeof(sjmem_obj));
    }

    sjmem_init_cnt += 1;
}
