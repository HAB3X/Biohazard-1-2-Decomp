// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > a_stream.c */
/* NETDNAS.BIN and NETHTTP.BIN: growing an unpacking job's input memory, from RSA's scrambling library (BSAFE).
   Unpacking reads packed values (each a kind number, a length and its bytes) back; an input source hands the bytes over
   a piece at a time, and the job keeps what it has read in its input memory.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/a_stream.c
#include "rcom/bsafe.h"


#include "rcom/asn.h"

/* Makes an unpacking job's input memory bigger, to the size asked for plus 50 bytes, keeps what it already holds, and
   reads more from the input source into the new room, unless the source has already ended; a read that does not fill
   the room marks the end. Nothing happens for a size of 0. Out: 0, with where the bytes are and how many; the
   out-of-memory error; or the source's error.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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
