// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > asn_alloc.c */
/* INSDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (asn_alloc.c).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/asn_alloc.c
/* This overlay's C already defines these under their address names. */
#define ASN_EncodeCtxConstructor func_006BB698
#define T_free func_006C8E58

/*
 * ASN_EncodeAlloc and ASN_EncodeAllocX: encode a value array into a newly allocated ITEM, through
 * the allocating output stream.
 */
#include "rcom/bsafe.h"
#include "rcom/asn.h"
#include "rcom/berder.h"

/* The method table of the allocating stream. */
extern AsnOutStreamVtbl asn_alloc_asn_alloc_stream_vtable;

/* Packs values by a template into freshly taken memory. Out: 0 with the bytes in `out`, or an error.
   Name: RCOM's own name, from its published source (asn_alloc.c of RCOM 1.1.0), whose code has the same bytes. File
   2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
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
   Name: RCOM's own name, from its published source (asn_alloc.c of RCOM 1.1.0), whose code has the same bytes. File
   2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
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
   Name: RCOM's own name, from its published source (asn_alloc.c of RCOM 1.1.0), whose code has the same bytes. File
   2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
void ASN_AllocStreamConstructor(AsnAllocStream *ctx, ITEM *out)
{
    ctx->out = out;
    out->data = 0;
    out->len = 0;
    ctx->base.vtbl = &asn_alloc_asn_alloc_stream_vtable;
}

/* The fresh-memory output's "write": takes memory and copies the data in. A second write is an error, since a
   packing job writes everything at once.
   Name: RCOM's own name, from its published source (asn_alloc.c of RCOM 1.1.0), whose code has the same bytes. File
   2's disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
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
