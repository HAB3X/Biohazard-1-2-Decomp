// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > rcom_extra_nsa_b3.c */
/* netdnas: adding two big numbers, and adding a block to a memory pool's list, from RSA's scrambling library (the code
   is the library's own, as open-bn has it). A big number is one too long for the processor, kept as a row of 8-byte
   pieces (64 bits each), lowest piece first. A memory pool is the list of memory blocks one job takes, so all of them
   can be given back together. The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#define CMP_Add func_0071C840
#define CMP_realloc func_0071E3F8
#define CMP_reallocNoCopy func_0071E4F0

#ifdef VERSION_F2
/* File 2's lists name these routines after File 2's addresses. */
#define T_free func_007143C0
#define T_malloc func_00714330
#endif

#include "rcom/bsafe.h"
#include "rcom/cmp.h"


// src: OPENBN ref/rcom-1.1.0 CMP_Add
/* Adds two big numbers, piece by piece from the lowest, carrying 1 into the next piece when a sum runs past the top of
   a piece (as in adding on paper). A carry out of the top piece makes the answer one piece longer. Out: 0, or 256
   (0x100), the out-of-memory error, when the answer needs more room than can be had.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0 CMP_Add
int CMP_Add(CMPInt *a, CMPInt *b, CMPInt *dst)
{
    int bigLen;
    unsigned long *bigV;
    int smallLen;
    unsigned long *smallV;
    unsigned long *out;
    unsigned long carry;
    int i;
    int rc;
    /* Find the longer of the two numbers; make room in the answer for it. */
    if (a->length >= b->length) {
        bigV = a->value;
        bigLen = a->length;
        smallV = b->value;
        smallLen = b->length;
    } else {
        bigV = b->value;
        bigLen = b->length;
        smallV = a->value;
        smallLen = a->length;
    }

    if (dst->allocated < bigLen) {
        rc = CMP_reallocNoCopy(bigLen + 1, dst);
        if (rc != 0)
            return rc;
    }

    /* Add the pieces both numbers have, with the carry. A sum that came out smaller than a piece added ran past the
       top, so the next piece gets a carry of 1. */
    out = dst->value;
    carry = 0;
    i = 0;
    while (i < smallLen) {
        unsigned long t = *smallV + *bigV;
        unsigned long s = t + carry;
        *out = s;
        if (t < *smallV || s < t)
            carry = 1;
        else
            carry = 0;
        i++;
        bigV++;
        smallV++;
        out++;
    }

    /* The longer number's other pieces, with the carry. */
    for (; i < bigLen; i++) {
        unsigned long v = *bigV + carry;
        *out = v;
        out++;
        carry = (v < *bigV);
        bigV++;
    }
    dst->length = i;

    if (carry == 0)
        return 0;

    /* A carry out of the top: one more piece, holding 1. */
    i = i + 1;
    if (dst->allocated < i) {
        rc = CMP_realloc(i, dst);
        if (rc != 0)
            return rc;
    }
    dst->length = i;
    dst->value[bigLen] = 1;
    return 0;
}

// src: OPENBN ref/rcom-1.1.0 B_MemoryPoolAdoptHelper (the same code; this copy takes the size before the block)
/* Adds a block of memory (its size in bytes, its place and its clean-up routine, the routine that frees it; none for
   plain memory) to a memory pool's list. When the list is full it is moved to new memory with room for 10 more entries.
   The same code as B_MemoryPoolAdoptHelper, as open-bn has it, except that this copy takes the size before the block.
   Out: 0, or 600 when no memory was left to grow the list.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int func_00724048(BsafeMemoryPool *pool, unsigned int size, void *data, BsafeDestructorFn destructor)
{
    if (pool->capacity < pool->count + 1) {
        unsigned int newCapacity = pool->count + 10;
        void *newBuf = T_malloc(newCapacity * sizeof(BsafePoolEntry));
        if (newBuf == 0)
            return 600;
        T_memcpy(newBuf, pool->entries, pool->count * sizeof(BsafePoolEntry));
        T_free(pool->entries);
        pool->entries = newBuf;
        pool->capacity = newCapacity;
    }
    pool->entries[pool->count].dataPtr = data;
    pool->entries[pool->count].size = size;
    {
        unsigned int cnt = pool->count;
        pool->entries[cnt].destructor = destructor;
        cnt++;
        pool->count = cnt;
    }
    return 0;
}
