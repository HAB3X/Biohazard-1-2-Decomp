// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > open source > newlib > libc_125368_f2.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libc/libc_125368.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

#define Newlib_MallocLock __malloc_lock
#define Newlib_MallocUnlock __malloc_unlock

extern int _impure_ptr;
extern void Newlib_MallocLock(int);
extern void Newlib_MallocUnlock(int);
extern int _malloc_r(int, int);
extern void _free_r(int, int);

// src: SYPHON src/lib/libc/libc_125368.c Libc_Malloc
int Libc_Malloc(int a) __asm__("malloc");

/* Gets a block of memory from the C library's pool (malloc), holding the pool's lock while it does. The game's own
   code gets most of its working memory through this. In: `a`, the size in bytes. Out: the block, or 0 when there is
   none.
   Name: the C library's malloc (the symbol it is linked under); Libc_Malloc is our C name for it.
   Games: File 2 only.
   Versions: Japanese. */
// src: SYPHON src/lib/libc/libc_125368.c Libc_Malloc
int Libc_Malloc(int a)  {
    int r;
    Newlib_MallocLock(_impure_ptr);
    r = _malloc_r(_impure_ptr, a);
    Newlib_MallocUnlock(_impure_ptr);
    return r;
}

// src: SYPHON src/lib/libc/libc_125368.c Libc_Free
void Libc_Free(int a) __asm__("free");

/* Gives a block of memory back to the C library's pool (free), holding the pool's lock while it does. In: `a`, the
   block. The game calls it when it is done with memory it got from Libc_Malloc.
   Name: the C library's free (the symbol it is linked under); Libc_Free is our C name for it.
   Games: File 2 only.
   Versions: Japanese. */
void Libc_Free(int a)  {
    Newlib_MallocLock(_impure_ptr);
    _free_r(_impure_ptr, a);
    Newlib_MallocUnlock(_impure_ptr);
}
