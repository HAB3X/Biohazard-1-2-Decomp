// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > newlib > libc_125368.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libc/libc_125368.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define Newlib_MallocLock __malloc_lock
#define Newlib_MallocUnlock __malloc_unlock

extern int _impure_ptr;

extern void Newlib_MallocLock(int);

extern int _malloc_r(int, int);

extern void Newlib_MallocUnlock(int);

// src: SYPHON src/lib/libc/libc_125368.c Libc_Malloc
int Libc_Malloc(int a) __asm__("malloc");

/* Gets a block of memory from the C library's pool (malloc), holding the pool's lock while it does. The game's own
   code gets most of its working memory through this. In: `a`, the size in bytes. Out: the block, or 0 when there is
   none.
   Games: Both games; File 2 also has its own copy in libc_125368_f2.c.
   Versions: Japanese. */
// src: SYPHON src/lib/libc/libc_125368.c Libc_Malloc
int Libc_Malloc(int a)  {
    int r;
    Newlib_MallocLock(_impure_ptr);
    r = _malloc_r(_impure_ptr, a);
    Newlib_MallocUnlock(_impure_ptr);
    return r;
}

extern void _free_r(int, int);

// src: SYPHON src/lib/libc/libc_125368.c Libc_Free
void Libc_Free(int a) __asm__("free");

/* Gives a block of memory back to the C library's pool (free), holding the pool's lock while it does. In: `a`, the
   block.
   Games: Both games; File 2 also has its own copy in libc_125368_f2.c.
   Versions: Japanese. */
void Libc_Free(int a)  {
    Newlib_MallocLock(_impure_ptr);
    _free_r(_impure_ptr, a);
    Newlib_MallocUnlock(_impure_ptr);
}

#if 0 /* merge_units */

extern void Newlib_MallocLock(void *);

#endif /* merge_units */
#define Newlib_MallocLock(a0) (Newlib_MallocLock((int)(a0))) /* merge_units */
#if 0 /* merge_units */

extern void Newlib_MallocUnlock(void *);

#endif /* merge_units */
#define Newlib_MallocUnlock(a0) (Newlib_MallocUnlock((int)(a0))) /* merge_units */
#if 0 /* merge_units */

extern void _free_r(void *, void *);

#endif /* merge_units */
#define _free_r(a0, a1) (_free_r((int)(a0), (int)(a1))) /* merge_units */
#undef Newlib_MallocLock /* merge_units */
#undef Newlib_MallocUnlock /* merge_units */
#undef _free_r /* merge_units */
