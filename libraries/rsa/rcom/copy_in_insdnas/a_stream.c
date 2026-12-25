// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > a_stream.c */
/* INSDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (a_stream.c).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/a_stream.c
/* This overlay's C already defines these under their address names. */
#define T_free func_006C8E58

/*
 * The growing input stream of the incremental ASN.1 decoding.
 */
#include "rcom/bsafe.h"

#include "rcom/asn.h"

/* Makes an unpacking job's input memory bigger and reads more input into the new room, unless the input has already
   ended; a short read notes the end. Out: 0, or an error.
   Name: RCOM's own name, from its published source (a_stream.c of RCOM 1.1.0), whose code has the same bytes. File
   2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
int _A_FlushStreamFlushExtended(AsnStream *ctx, unsigned char **outBuf, unsigned int *outLen,
                                 unsigned int growAmount)
{
    unsigned char *newBuf;
    unsigned int newLen;
    unsigned int readCount;
    int status;

    if (growAmount == 0)
        return 0;

    ctx->size = growAmount + 50;
    newBuf = T_malloc(ctx->size);
    if (newBuf == 0)
        return BER_ERR_ALLOC;

    T_memcpy(newBuf, ctx->buffer, ctx->used);
    T_free(ctx->buffer);
    ctx->buffer = newBuf;

    if (!ctx->full) {
        status = ctx->source->vtbl->read(ctx->source, ctx->buffer + ctx->used, &readCount,
                                        ctx->size - ctx->used);
        if (status != 0)
            return status;

        newLen = ctx->used + readCount;
        ctx->used = newLen;
        if (newLen < ctx->size)
            ctx->full = 1;
    }

    *outBuf = ctx->buffer;
    ctx->pos = 0;
    *outLen = ctx->used;
    return 0;
}
