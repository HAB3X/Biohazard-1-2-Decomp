// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > asn_stream.c */
/* INSDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (asn_stream.c).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/asn_stream.c
/* This overlay's C already defines these under their address names. */
#define ASN_EncodeCtxConstructor func_006BB698
#define T_free func_006C8E58

/*
 * The ASN.1 streams of BSAFE: encoding into an output stream (ASN_EncodeToStream/X), and decoding
 * from an input source through the flush stream.
 */
#include "rcom/bsafe.h"
#include "rcom/asn.h"

/* The method table of the flush stream. */
extern AsnStreamVtbl asn_stream_asn_flush_stream_vtable;

/* Sets up an input that reads from a given source, with no memory taken yet.
   Name: RCOM's own name, from its published source (asn_stream.c of RCOM 1.1.0), whose code has the same bytes. File
   2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
void ASN_FlushStreamConstructor(AsnStream *ctx, AsnStreamSource *source)
{
    ctx->source = source;
    T_memset(&ctx->buffer, 0, 8);
    ctx->vtbl = &asn_stream_asn_flush_stream_vtable;
}

/* Wipes and frees an input's memory.
   Name: RCOM's own name, from its published source (asn_stream.c of RCOM 1.1.0), whose code has the same bytes. File
   2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
void ASN_FlushStreamDestructor(AsnStream *ctx)
{
    if (ctx->buffer != 0) {
        T_memset(ctx->buffer, 0, ctx->size);
        T_free(ctx->buffer);
    }
}

/* Packs values by a template and writes them to an output. Out: 0, or an error.
   Name: RCOM's own name, from its published source (asn_stream.c of RCOM 1.1.0), whose code has the same bytes. File
   2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Packs values by a template to an output, and on failure also gives the name of the item that failed.
   Name: RCOM's own name, from its published source (asn_stream.c of RCOM 1.1.0), whose code has the same bytes. File
   2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Unpacks values by a template from an input source, fetching more as needed. Out: 0, or an error.
   Name: RCOM's own name, from its published source (asn_stream.c of RCOM 1.1.0), whose code has the same bytes. File
   2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Unpacks values by a template from an input source, and on failure also gives the name of the item that failed.
   Name: RCOM's own name, from its published source (asn_stream.c of RCOM 1.1.0), whose code has the same bytes. File
   2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Refills an input: takes its 32,000-byte memory on first use, moves the unread bytes to the front, and asks the
   source for more unless it has run dry. Out: 0, or an error.
   Name: RCOM's own name, from its published source (asn_stream.c of RCOM 1.1.0), whose code has the same bytes. File
   2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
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
