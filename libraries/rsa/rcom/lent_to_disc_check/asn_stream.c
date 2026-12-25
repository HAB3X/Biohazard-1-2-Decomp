// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > asn_stream.c */
/* NETDNAS.BIN and NETHTTP.BIN: packing to an output and unpacking from an input source, from RSA's scrambling library
   (BSAFE). Packing (BER or DER, the standard way) writes each value as a kind number, its length, then its bytes;
   unpacking reads them back. A packing template is a list that says which values a message holds, in what order, and
   where each goes in the caller's list of values. An output is a record with a write routine; an input source hands
   bytes over a piece at a time, and an input record keeps up to 32,000 bytes of them in its memory.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/asn_stream.c
#include "rcom/bsafe.h"
#include "rcom/asn.h"


/* The routines of an input record. */
extern AsnStreamVtbl asn_stream_asn_flush_stream_vtable;

/* Sets up an input record that reads from the given source: notes the source, clears its memory notes (none taken yet)
   and gives it the routines of an input record.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void ASN_FlushStreamConstructor(AsnStream *ctx, AsnStreamSource *source)
{
    ctx->source = source;
    T_memset(&ctx->buffer, 0, 8);
    ctx->vtbl = &asn_stream_asn_flush_stream_vtable;
}

/* Wipes an input record's memory to zeros and gives it back.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void ASN_FlushStreamDestructor(AsnStream *ctx)
{
    if (ctx->buffer != 0) {
        T_memset(ctx->buffer, 0, ctx->size);
        T_free(ctx->buffer);
    }
}

/* Packs values by a packing template and writes them to an output, through a packing job made for this call and freed
   after. Out: 0 when it worked, else an error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int ASN_EncodeToStream(AsnTemplateEntry *e, unsigned int flags, void *values, AsnOutStream *stream)
{
    AsnEncodeCtx ctx;
    char *extra;
    int status;

    extra = 0;
    do {
        if ((status = ASN_EncodeCtxConstructor(&ctx, stream)) != 0)
            break;
        status = _A_EncodeElement(&ctx, e, values, &extra);
        if (extra != 0)
            T_free(extra);
        ASN_EncodeCtxDestructor(&ctx);
    } while (0);
    return status;
}

/* Packs values by a packing template to an output, like ASN_EncodeToStream, and on failure also gives the name of the
   value that failed. Out: 0 when it worked, else an error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int ASN_EncodeToStreamX(AsnTemplateEntry *e, unsigned int flags, void *values, AsnOutStream *stream, char **extraOut)
{
    AsnEncodeCtx ctx;
    int status;

    do {
        if ((status = ASN_EncodeCtxConstructor(&ctx, stream)) != 0)
            break;
        status = _A_EncodeElement(&ctx, e, values, extraOut);
        ASN_EncodeCtxDestructor(&ctx);
    } while (0);
    return status;
}

/* Unpacks values by a packing template from an input source, fetching more bytes as it needs them, through an input
   record made for this call and freed after. Out: 0 when it worked, else an error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int ASN_DecodeFromStream(AsnTemplateEntry *e, void *info, AsnStreamSource *source, void *values)
{
    AsnStream ctx;
    unsigned int elemLen;
    char *name;
    int status;

    name = 0;
    ASN_FlushStreamConstructor(&ctx, source);
    status = _A_DecodeElement(e, info, 0, 0, &ctx, &elemLen, values, &name);
    if (name != 0)
        T_free(name);
    ASN_FlushStreamDestructor(&ctx);
    return status;
}

/* Unpacks values by a packing template from an input source, like ASN_DecodeFromStream, and on failure also gives the
   name of the value that failed. Out: 0 when it worked, else an error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int ASN_DecodeFromStreamX(AsnTemplateEntry *e, void *info, AsnStreamSource *source, void *values, char **name)
{
    AsnStream ctx;
    unsigned int elemLen;
    int status;

    ASN_FlushStreamConstructor(&ctx, source);
    status = _A_DecodeElement(e, info, 0, 0, &ctx, &elemLen, values, name);
    ASN_FlushStreamDestructor(&ctx);
    return status;
}

/* Refills an input record: takes its 32,000-byte memory on first use, moves the bytes not yet read to the front, and
   asks the source for more unless the source has ended (a read that does not fill the room marks the end). Out: 0, with
   where the bytes are and how many; the out-of-memory error; or the source's error.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int ASN_FlushStreamFlush(ctx, pcur, pcount)
    AsnStream *ctx;
    unsigned char **pcur;
    unsigned int *pcount;
{
    unsigned int written;
    int r;

    if (ctx->buffer == 0) {
        ctx->buffer = T_malloc(32000);
        if (ctx->buffer == 0)
            return BER_ERR_ALLOC;
        *pcur = ctx->buffer + 32000;
        ctx->used = 32000;
        ctx->size = 32000;
        ctx->pos = 0;
    }

    if (*pcur != ctx->buffer) {
        ctx->used = ctx->used - (*pcur - ctx->buffer);
        T_memmove(ctx->buffer, *pcur, ctx->used);

        ctx->pos = 0;
        if (ctx->full == 0) {
            r = ctx->source->vtbl->read(
                    ctx->source,
                    ctx->buffer + ctx->used,
                    &written, ctx->size - ctx->used);
            if (r != 0)
                return r;
            ctx->used = ctx->used + written;
            if (ctx->used < ctx->size)
                ctx->full = 1;
        }
    }

    *pcur = ctx->buffer;
    *pcount = ctx->used;
    return 0;
}
