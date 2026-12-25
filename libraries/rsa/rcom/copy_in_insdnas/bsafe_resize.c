// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > bsafe_resize.c */
/* INSDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (bsafe_resize.c).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/bsafe_resize.c
/* This overlay's C already defines these under their address names. */
#define T_free func_006C8E58

/*
 * The resize context of BSAFE: a buffer with a pending destructor (ResizeContextConstructor,
 * ResizeContextDestructor, ResizeContextMakeNewContext).
 */
#include "rcom/bsafe.h"

/* Sets up an empty resizable working memory.
   Games: File 2 only.
   Versions: Japanese. */
void ResizeContextConstructor(BsafePoolEntry *ctx)
{
    ctx->destructor = 0;
    T_memset(ctx, 0, sizeof(BsafePoolEntry));
}

/* Frees a resizable working memory: runs its clean-up function if one is set, then wipes and frees it.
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

/* Gives a resizable working memory a new size: runs the pending clean-up function, and unless the size is unchanged,
   wipes the old contents and takes memory afresh. Out: 0, or an error when memory runs out.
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
