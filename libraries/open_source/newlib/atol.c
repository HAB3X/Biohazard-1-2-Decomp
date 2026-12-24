// cc: ee-gcc2.96 -O2 -G0
/* BOTH GAMES | libraries > open source > newlib > atol.c */
/* From Syphon Filter's decomp (syphon-filter-decomp, used with the author's permission): src/lib/libgcc/libgcc_6.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese. */

#define D_00489738 _impure_ptr
#define D_0058805C errno
#define Libc_Close close
#define Newlib_MallocLock __malloc_lock
#define Newlib_MallocUnlock __malloc_unlock
#define Newlib_Mcmp __mcmp
#include "libgcc/types_7.h"

extern int strtol(int, int, int);

/* Reads a whole number written as text in base ten (the C library's atol).
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libgcc/libgcc_6.c atol
int atol(int a0)  {
    return strtol(a0, 0, 10);
}

/* merge_units: end func_00121C10 */

/* merge_units: begin fabs */

/* Finds an item in a sorted list by halving: look at the middle, and carry on in the half that must hold the item (the
   C library's bsearch). In: `key`, what to find; `base`, `nmemb`, `size`, the list, its length and the size of one
   item; `compar`, the function that compares two items. Out: the item, or 0 when it is not in the list.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libgcc/libgcc_6.c Libc_Bsearch
void* Libc_Bsearch(const void* key, const void* base, unsigned int nmemb, unsigned int size, int (*compar)(const void*, const void*))  {
    void* current;
    unsigned int lower = 0;
    unsigned int upper = nmemb;
    unsigned int index;
    int result;
    if (nmemb == 0 || size == 0)
        return 0;
    while (lower < upper) {
        index = (lower + upper) / 2;
        current = (void*)(((char*)base) + (index * size));
        result = compar(key, current);
        if (result < 0)
            upper = index;
        else if (result > 0)
            lower = index + 1;
        else
            return current;
    }
    return 0;
}

extern void* D_00489738;

extern void Newlib_MallocLock(void* r);

extern void Newlib_MallocUnlock(void* r);

void* Newlib_CallocR(void* reent, unsigned int n, unsigned int elem_size) __asm__("_calloc_r");

extern void* Newlib_CallocR(void* reent, unsigned int n, unsigned int elem_size);

/* Gets a block of memory for `n` items of `size` bytes each, filled with zeros (the C library's calloc). The memory
   pool is locked for the duration. Out: the block, or 0.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libgcc/libgcc_6.c Libc_Calloc
void* Libc_Calloc(unsigned int n, unsigned int size)  {
    void* r;
    Newlib_MallocLock(D_00489738);
    r = Newlib_CallocR(D_00489738, n, size);
    Newlib_MallocUnlock(D_00489738);
    return r;
}

extern void* _malloc_r(void* reent, unsigned int n);

extern void* memset(void* p, int c, unsigned int n);

typedef struct { unsigned int prev_size; unsigned int size; } chunk_00121D68;

#define mem2chunk(mem) ((chunk_00121D68*)((char*)(mem) - 8))
#define chunksize(p) ((p)->size & ~3)

#define MALLOC_ZERO(charp, nbytes) \
do { \
  unsigned int mzsz = (nbytes); \
  if(mzsz <= 9*sizeof(mzsz)) { \
    unsigned int* mz = (unsigned int*) (charp); \
    if(mzsz >= 5*sizeof(mzsz)) { *mz++ = 0; *mz++ = 0; \
      if(mzsz >= 7*sizeof(mzsz)) { *mz++ = 0; *mz++ = 0; \
        if(mzsz >= 9*sizeof(mzsz)) { *mz++ = 0; *mz++ = 0; }}} \
    *mz++ = 0; *mz++ = 0; *mz = 0; \
  } else memset((charp), 0, mzsz); \
} while(0)

/* The worker behind calloc: gets the memory, then fills the whole block with zeros. In: `reent`, the C library's
   working record; `n`, `elem_size`. Out: the block, or 0.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libgcc/libgcc_6.c Newlib_CallocR
void* Newlib_CallocR(void* reent, unsigned int n, unsigned int elem_size)  {
    chunk_00121D68* p;
    unsigned int csz;
    unsigned int sz = n * elem_size;
    void* mem = _malloc_r(reent, sz);
    if (mem == 0) return 0;
    else {
        p = mem2chunk(mem);
        csz = chunksize(p);
        MALLOC_ZERO(mem, csz - 4);
        return mem;
    }
}

extern int D_0058805C;

extern int Libc_Close(int fd);

extern struct reent_00121E20 { int _errno; };

// src: SYPHON src/lib/libgcc/libgcc_6.c Newlib_CloseR
int Newlib_CloseR(struct reent_00121E20* ptr, int fd) __asm__("_close_r");

/* Closes a file for the C library, and stores the system's error number in the library's working record if it failed
   (newlib's _close_r). In: `ptr`, the working record; `fd`, the file. Out: 0, or -1.
   Games: Both games.
   Versions: Japanese. */
int Newlib_CloseR(struct reent_00121E20* ptr, int fd)  {
    int ret;
    D_0058805C = 0;
    if ((ret = Libc_Close(fd)) == -1 && D_0058805C != 0)
        ptr->_errno = D_0058805C;
    return ret;
}

typedef unsigned int __ULong;

typedef int __Long;

typedef struct _Bigint {
    struct _Bigint *_next;
    int _k, _maxwds, _sign, _wds;
    __ULong _x[1];
} _Bigint;

extern int Newlib_Mcmp(_Bigint *a, _Bigint *b);

#define Storeinc(a,b,c) (((unsigned short *)a)[0] = (unsigned short)c, ((unsigned short *)a)[1] = (unsigned short)b, a++)
#define Sign_Extend(a,b)

/* One step of the long division the C library uses to print decimal numbers exactly. It works out one digit: how many
   times the big number `S` goes into the big number `b`, and leaves the remainder in `b`. Both are held as lists of
   32-bit pieces. Out: the digit.
   Games: Both games.
   Versions: Japanese. */
// src: SYPHON src/lib/libgcc/libgcc_6.c Newlib_Quorem
int Newlib_Quorem(_Bigint *b, _Bigint *S)  {
    int n;
    __Long borrow, y;
    __ULong carry, q, ys;
    __ULong *bx, *bxe, *sx, *sxe;
    __Long z;
    __ULong si, zs;

    /* Step 1. `b` shorter than `S`: the digit is 0. */
    n = S->_wds;
    if (b->_wds < n)
        return 0;
    sx = S->_x;
    sxe = sx + --n;
    bx = b->_x;
    bxe = bx + n;
    /* Step 2. Guess the digit from the top pieces. The guess is right or one too small. */
    q = *bxe / (*sxe + 1);
    /* Step 3. Take the guess times `S` off `b`, piece by piece in 16-bit halves, carrying and borrowing as on paper.
       Drop top pieces that became zero. */
    if (q) {
        borrow = 0;
        carry = 0;
        do {
            si = *sx++;
            ys = (si & 0xffff) * q + carry;
            zs = (si >> 16) * q + (ys >> 16);
            carry = zs >> 16;
            y = (*bx & 0xffff) - (ys & 0xffff) + borrow;
            borrow = y >> 16;
            Sign_Extend (borrow, y);
            z = (*bx >> 16) - (zs & 0xffff) + borrow;
            borrow = z >> 16;
            Sign_Extend (borrow, z);
            Storeinc (bx, z, y);
        } while (sx <= sxe);
        if (!*bxe) {
            bx = b->_x;
            while (--bxe > bx && !*bxe)
                --n;
            b->_wds = n;
        }
    }
    /* Step 4. If `b` is still not smaller than `S`, the guess was one too small: add one and take `S` off once more. */
    if (Newlib_Mcmp (b, S) >= 0) {
        q++;
        borrow = 0;
        carry = 0;
        bx = b->_x;
        sx = S->_x;
        do {
            si = *sx++;
            ys = (si & 0xffff) + carry;
            zs = (si >> 16) + (ys >> 16);
            carry = zs >> 16;
            y = (*bx & 0xffff) - (ys & 0xffff) + borrow;
            borrow = y >> 16;
            Sign_Extend (borrow, y);
            z = (*bx >> 16) - (zs & 0xffff) + borrow;
            borrow = z >> 16;
            Sign_Extend (borrow, z);
            Storeinc (bx, z, y);
        } while (sx <= sxe);
        bx = b->_x;
        bxe = bx + n;
        if (!*bxe) {
            while (--bxe > bx && !*bxe)
                --n;
            b->_wds = n;
        }
    }
    return q;
}
