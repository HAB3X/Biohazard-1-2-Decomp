// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > asn_alloc.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (asn_alloc.c).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/asn_alloc.c
/*
 * ASN_EncodeAlloc and ASN_EncodeAllocX: encode a value array into a newly allocated ITEM, through
 * the allocating output stream.
 */
#include "rcom/bsafe.h"
#include "rcom/asn.h"
#include "rcom/berder.h"


struct MemPool;


/* The method table of the allocating stream. */
extern AsnOutStreamVtbl asn_alloc_asn_alloc_stream_vtable;


/* Packs values by a template into freshly taken memory. Out: 0 with the bytes in `out`, or an error.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int ASN_EncodeAlloc(AsnTemplateEntry *e, unsigned int flags, void *values, ITEM *out)
{
    AsnAllocStream stream;
    AsnEncodeCtx ctx;
    char *extra;
    int status;

    T_memset(&stream, 0, 8);
    T_memset(&ctx, 0, 32);
    ASN_AllocStreamConstructor(&stream, out);
    status = _A_BSafeError(ASN_EncodeCtxConstructor(&ctx, &stream.base));
    if (status == 0) {
        extra = 0;
        status = _A_BSafeError(_A_EncodeElement(&ctx, e, values, &extra));
        if (extra != 0)
            T_free(extra);
        ASN_EncodeCtxDestructor(&ctx);
    }
    return status;
}


/* Packs values by a template into freshly taken memory, and on failure also gives the name of the item that failed.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int ASN_EncodeAllocX(AsnTemplateEntry *e, unsigned int flags, void *values, ITEM *out,
                     char **extraOut)
{
    AsnEncodeCtx ctx;
    AsnAllocStream stream;
    int status;

    T_memset(&stream, 0, 8);
    T_memset(&ctx, 0, 32);
    ASN_AllocStreamConstructor(&stream, out);
    status = _A_BSafeError(ASN_EncodeCtxConstructor(&ctx, &stream.base));
    if (status == 0) {
        status = _A_BSafeError(_A_EncodeElement(&ctx, e, values, extraOut));
        ASN_EncodeCtxDestructor(&ctx);
    }
    return status;
}

/* Sets up an output that puts whatever is written to it into freshly taken memory.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void ASN_AllocStreamConstructor(AsnAllocStream *ctx, ITEM *out)
{
    ctx->out = out;
    out->data = 0;
    out->len = 0;
    ctx->base.vtbl = &asn_alloc_asn_alloc_stream_vtable;
}

/* The fresh-memory output's "write": takes memory and copies the data in. A second write is an error, since a
   packing job writes everything at once.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int ASN_AllocStreamWrite(AsnAllocStream *ctx, void *data, unsigned int len)
{
    void *p;
    void *dst;
    ITEM *out;
    ITEM *result;
    if (ctx->out->data != 0)
        return BER_ERR_DATA;
    p = T_malloc(len);
    out = ctx->out;
    out->data = p;
    if (p == 0)
        return BER_ERR_ALLOC;
    result = ctx->out;
    dst = result->data;
    result->len = len;
    T_memcpy(dst, data, len);
    return 0;
}
