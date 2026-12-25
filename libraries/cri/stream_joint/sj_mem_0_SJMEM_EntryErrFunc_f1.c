// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 ONLY | libraries > cri > stream joint > sj_mem_0_SJMEM_EntryErrFunc_f1.c */
/* From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission): src/anniversary/cri/libadxe/sj_mem.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names, which are also Outbreak's
   names in the game's symbol lists. The donor file's other parts are only declared here (named, without their code).
   The words these comments use are explained in libraries/README.md.
   Games: File 1 only. Versions: Japanese. */

#include "cri/sj_3.h"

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

/* Sets the function a fixed-memory pipe calls on an error, and a value handed to it.
   Name: CRI's, from Capcom Fighting Evolution's symbol list. Pipe code reaches it through the pipe's table of functions
   (no code calls it by name), whenever a sound held whole in memory or a movie picture is read from a fixed-memory
   pipe.
   Games: File 1 only.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/sj_mem.c SJMEM_EntryErrFunc
void SJMEM_EntryErrFunc(SJMEM sjmem, void (*func)(void* obj, Sint32 ecode), void* obj)  {
    sjmem->err_func = func;
    sjmem->err_obj = obj;
}
