// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > newlib > libc_125368.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libc/libc_125368.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md. */


extern int _impure_ptr;

extern void __malloc_lock(int);

extern void *_malloc_r(int, unsigned int);

extern void __malloc_unlock(int);

/* Gets a block of memory from the C library's pool (malloc), holding the pool's lock while it does. The game's own
   code gets most of its working memory through this. In: `size`, in bytes. Out: the block, or 0 when there is
   none. */
// src: SYPHON src/lib/libc/libc_125368.c Libc_Malloc
void *malloc(unsigned int size)  {
    void *r;
    __malloc_lock(_impure_ptr);
    r = _malloc_r(_impure_ptr, size);
    __malloc_unlock(_impure_ptr);
    return r;
}

extern void _free_r(int, void *);

/* Gives a block of memory back to the C library's pool (free), holding the pool's lock while it does. In: `p`, the
   block. */
// src: SYPHON src/lib/libc/libc_125368.c Libc_Free
void free(void *p)  {
    __malloc_lock(_impure_ptr);
    _free_r(_impure_ptr, p);
    __malloc_unlock(_impure_ptr);
}
