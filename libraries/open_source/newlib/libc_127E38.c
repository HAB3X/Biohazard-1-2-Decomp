// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > newlib > libc_127E38.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libc/libc_127E38.c.
   The functions below compile to the same bytes as Outbreak's, under the C library's names.
   Everything else of the file is a declaration here.
   The words these comments use are explained in libraries/README.md. */
extern int errno;
extern int read(int fd, void* buf, unsigned int cnt);
extern struct reent_00127E38 { int _errno; };

/* Reads from a file for the C library, and stores the system's error number in the library's working record if it
   failed (newlib's _read_r). Out: the bytes read, or -1. */
// src: SYPHON src/lib/libc/libc_127E38.c Newlib_ReadR
long _read_r(struct reent_00127E38* ptr, int fd, void* buf, unsigned int cnt) {
    long ret;
    errno = 0;
    if ((ret = read(fd, buf, cnt)) == -1 && errno != 0)
        ptr->_errno = errno;
    return ret;
}

#include "libgcc/types_7.h"
extern void* _impure_ptr;
extern void __malloc_lock(void* r);
extern void __malloc_unlock(void* r);
extern void* _realloc_r(void* reent, void* ptr, unsigned int size);

/* Changes the size of a block of memory, moving it if it must (the C library's realloc), holding the pool's lock while
   it does. In: `ptr`, the block to resize; `size`, the new size in bytes. Out: the block, which may
   have moved, or 0.
   Name: the C library's own; Syphon Filter's decomp calls it Libc_Realloc. The online code's security library (SSL)
   grows its tables and lists with it. */
// src: SYPHON src/lib/libc/libc_127E38.c Libc_Realloc
void* realloc(void* ptr, unsigned int size) {
    void* r;
    __malloc_lock(_impure_ptr);
    r = _realloc_r(_impure_ptr, ptr, size);
    __malloc_unlock(_impure_ptr);
    return r;
}

