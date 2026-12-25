// cc: ee-gcc2.96 -O2 -G0
/* FILE 2 ONLY | libraries > open source > newlib > 001915C8_f2.c */
/* From SOCOM II's decomp (DabDavis/socom2-decomp, used with the owner's permission): src/auto/main/001915C8.c.
   The function below compiles to the same bytes as Outbreak's. SOCOM II's decomp calls it calloc; the game's
   symbol lists and its code (it calls _memalign_r) show it is memalign.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

void __malloc_lock(void *reent);
void __malloc_unlock(void *reent);
void *_memalign_r(void *reent, unsigned int align, unsigned int size);

extern void *_impure_ptr; /* newlib's record of the running job's C-library state */

/* The C library's memalign: gets a block of heap memory (memory handed out as the game asks for it) that starts at a
   multiple of `align` bytes. The heap is locked while _memalign_r does the work. In: `align`; `size`, in bytes.
   Out: the block, or 0 when there is no room.
   Games: File 2 only.
   Versions: Japanese. */
// src: SOCOM2 src/auto/main/001915C8.c calloc (the same bytes as this function, under the donor's name)
void *memalign(unsigned int align, unsigned int size) {
    void *result;

    __malloc_lock(_impure_ptr);                       /* lock the heap: no other job may change it meanwhile */
    result = _memalign_r(_impure_ptr, align, size);
    __malloc_unlock(_impure_ptr);
    return result;
}
