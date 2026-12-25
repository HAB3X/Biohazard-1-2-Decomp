// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_resize.c */
/* INSDNAS.BIN, File 2's DNAS installer: RSA's RCOM 1.1.0 crypto library (its BSAFE part), a resizable block of
   memory with an optional clean-up function; algorithm and key records keep their error details in one. The DNAS
   check (Sony's disc and network check, run before File 2 goes online) uses this library to scramble, unscramble and
   check its data; the player sees only the check's progress. Names are RSA's, from the RCOM 1.1.0 source in open-bn
   (the published source of Sony's BB Navigator).
   Games: File 2 only.
   Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/bsafe_resize.c
/* This overlay's C already defines these under their address names. */
#define T_free func_006C8E58

#include "rcom/bsafe.h"

/* Sets up an empty resizable block: no memory, no size, no clean-up function. Runs during the DNAS check, when a
   record is made.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
void ResizeContextConstructor(BsafePoolEntry *ctx)
{
    ctx->destructor = 0;
    T_memset(ctx, 0, sizeof(BsafePoolEntry));
}

/* Frees a resizable block: runs its clean-up function if one is set, then wipes it with zeros and frees it. Runs
   during the DNAS check, when a record is destroyed.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
void ResizeContextDestructor(BsafePoolEntry *ctx)
{
    if (ctx->destructor != 0) {
        ctx->destructor(ctx->dataPtr);
    }
    T_memset(ctx->dataPtr, 0, ctx->size);
    ctx->size = 0;
    T_free(ctx->dataPtr);
}

/* Gives a resizable block a new size. It runs the pending clean-up function; then, unless the size is unchanged, it
   wipes the old contents and resizes the memory (the contents are not kept, as they were wiped). Out: 0, or BE_ALLOC
   when memory runs out (the block is then empty). Runs during the DNAS check, when a record notes the details of an
   error.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int ResizeContextMakeNewContext(BsafePoolEntry *ctx, unsigned int newSize)
{
    if (ctx->destructor != 0)
        ctx->destructor(ctx->dataPtr);
    if (ctx->size == newSize)
        return 0;
    T_memset(ctx->dataPtr, 0, ctx->size);
    ctx->dataPtr = T_realloc(ctx->dataPtr, newSize);
    if (ctx->dataPtr == 0) {
        ctx->size = 0;
        return BE_ALLOC;
    }
    ctx->size = newSize;
    return 0;
}
