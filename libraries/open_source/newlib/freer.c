// cc: ee-gcc2.96 -O2 -G0 -g -fno-builtin
/* BOTH GAMES | libraries > open source > newlib > freer.c */
/* From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/newlib/freer.c.
   The functions below compile to the same bytes as Outbreak's. They keep the donor's names; where Outbreak's name
   differs, a #define line near the top swaps it in. The donor file's other parts are only declared here (named, without
   their code).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#include "libc/newlib_mallocr.h"
#define RARG struct _reent *reent_ptr,
#define MALLOC_LOCK __malloc_lock(reent_ptr)
#define MALLOC_UNLOCK __malloc_unlock(reent_ptr)
#define malloc_getpagesize 4096
#define check_chunk(P)

/* Gives unused memory at the top of the C library's memory pool back to the system, when there is at least a page of
   it. In: `pad`, how much to keep back. Out: 1 when memory was given back, 0 when not.
   Name: newlib's own name, as Digimon World 4's decomp has it. The C library's free calls it after a block is given
   back, so it runs whenever the game frees memory from that pool.
   Games: Both games.
   Versions: Japanese. */
// src: DW4 src/newlib/freer.c _malloc_trim_r
int _malloc_trim_r(RARG size_t pad)  {
  /* sbrk is the system call that moves the end of the program's memory: 0 asks where it is, a minus amount gives
     memory back. MINSIZE (16 bytes) is the smallest block the pool keeps. */
  long  top_size;        /* the unused top block's size in bytes */
  long  extra;           /* how many bytes to give back */
  char* current_brk;     /* where the program's memory ends now */
  char* new_brk;         /* where it ends after giving memory back */

  unsigned long pagesz = malloc_getpagesize;

  MALLOC_LOCK;

  /* Step 1. Work out how many whole pages are spare. Under one page: nothing to do. */
  top_size = chunksize(top);
  extra = ((top_size - pad - MINSIZE + (pagesz-1)) / pagesz - 1) * pagesz;

  if (extra < (long)pagesz)
  {
    MALLOC_UNLOCK;
    return 0;
  }

  else
  {
    /* Step 2. Check the pool's top really is the end of the program's memory; if another caller has taken memory
       beyond it, leave it. */
    current_brk = (char*)(MORECORE (0));
    if (current_brk != (char*)(top) + top_size)
    {
      MALLOC_UNLOCK;
      return 0;
    }

    else
    {
      /* Step 3. Ask the system to take the pages back. If it refuses, find out where the end now is and correct the
         pool's records. */
      new_brk = (char*)(MORECORE (-extra));
      
      if (new_brk == (char*)(MORECORE_FAILURE))
      {
        current_brk = (char*)(MORECORE (0));
        top_size = current_brk - (char*)top;
        if (top_size >= (long)MINSIZE)
        {
          sbrked_mem = current_brk - sbrk_base;
          set_head(top, top_size | PREV_INUSE);
        }
        check_chunk(top);
	MALLOC_UNLOCK;
        return 0; 
      }

      else
      {
        /* Step 4. On success, shorten the top block by what was given back. */
        set_head(top, (top_size - extra) | PREV_INUSE);
        sbrked_mem -= extra;
        check_chunk(top);
	MALLOC_UNLOCK;
        return 1;
      }
    }
  }
}
