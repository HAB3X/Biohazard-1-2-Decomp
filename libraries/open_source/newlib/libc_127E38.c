// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > newlib > libc_127E38.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libc/libc_127E38.c.
   The functions below compile to the same bytes as Outbreak's, under the game's names for them.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */
#define Libc_Read read
#define Newlib_MallocLock __malloc_lock
#define Newlib_MallocUnlock __malloc_unlock
extern int errno;
extern int Libc_Read(int fd, void* buf, unsigned int cnt);
extern struct reent_00127E38 { int _errno; };

// src: SYPHON src/lib/libc/libc_127E38.c Newlib_ReadR
long Newlib_ReadR(struct reent_00127E38* ptr, int fd, void* buf, unsigned int cnt) __asm__("_read_r");

/* Reads from a file for the C library, and stores the system's error number in the library's working record if it
   failed (newlib's _read_r). Out: the bytes read, or -1.
   Games: Both games.
   Versions: Japanese. */
long Newlib_ReadR(struct reent_00127E38* ptr, int fd, void* buf, unsigned int cnt) {
    long ret;
    errno = 0;
    if ((ret = Libc_Read(fd, buf, cnt)) == -1 && errno != 0)
        ptr->_errno = errno;
    return ret;
}

#include "libgcc/types_7.h"
extern void* _impure_ptr;
extern void Newlib_MallocLock(void* r);
extern void Newlib_MallocUnlock(void* r);
extern void* _realloc_r(void* reent, unsigned int n, unsigned int elem_size);

// src: SYPHON src/lib/libc/libc_127E38.c Libc_Realloc
void* Libc_Realloc(unsigned int n, unsigned int size) __asm__("realloc");

/* Changes the size of a block of memory, moving it if it must (the C library's realloc), holding the pool's lock while
   it does. In: `n` (the donor's name), the block to resize; `size`, the new size in bytes. Out: the block, which may
   have moved, or 0.
   Name: from Syphon Filter's decomp; the C library's name is realloc. The online code's security library (SSL) grows
   its tables and lists with it.
   Games: Both games.
   Versions: Japanese. */
void* Libc_Realloc(unsigned int n, unsigned int size) {
    void* r;
    Newlib_MallocLock(_impure_ptr);
    r = _realloc_r(_impure_ptr, n, size);
    Newlib_MallocUnlock(_impure_ptr);
    return r;
}

