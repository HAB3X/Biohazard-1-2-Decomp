// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > cri > stream joint > sj_mem_access.c */
/* The memory stream joint's identifier, buffer and size.
   From Street Fighter III 3rd Strike's decomp (sf3-3s-decomp, used with the author's permission):
   src/anniversary/cri/libadxe/sj_mem.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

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

/* Gives the fixed mark that says which kind of pipe this is.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/sj_mem.c SJMEM_GetUuid
UUID* SJMEM_GetUuid(SJMEM sjmem)  {
    return sjmem->uuid;
}

/* Gives the address of a fixed-memory pipe's data.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/sj_mem.c SJMEM_GetBufPtr
Sint8* SJMEM_GetBufPtr(SJMEM sjmem)  {
    return sjmem->buf_ptr;
}

/* Gives the size of a fixed-memory pipe's data.
   Games: Both games.
   Versions: Japanese. */
// src: SF3 src/anniversary/cri/libadxe/sj_mem.c SJMEM_GetBufSize
Sint32 SJMEM_GetBufSize(SJMEM sjmem)  {
    return sjmem->bsize;
}
