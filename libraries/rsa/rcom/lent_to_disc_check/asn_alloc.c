// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > asn_alloc.c */
/* NETDNAS.BIN and NETHTTP.BIN: packing into newly taken memory, from RSA's scrambling library (BSAFE). Packing (BER or
   DER, the standard way) writes each value as a kind number, its length, then its bytes; unpacking reads them back. A
   packing template is a list that says which values a message holds, in what order, and where each goes in the caller's
   list of values. A packing job writes its bytes to an output; the output here takes memory for them and keeps them.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/asn_alloc.c
#include "rcom/bsafe.h"
#include "rcom/asn.h"
#include "rcom/berder.h"


struct MemPool;


/* The routines of the output that takes memory. */
extern AsnOutStreamVtbl asn_alloc_asn_alloc_stream_vtable;


/* Packs values by a packing template into newly taken memory, through an output that takes memory and a packing job
   made for this call. Its error numbers are turned into the library's own. Out: 0, with the bytes and their length in
   the caller's place; or an error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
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


/* Packs values by a packing template into newly taken memory, like ASN_EncodeAlloc, and on failure also gives the name
   of the value that failed. Out: 0, or an error number.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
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

/* Sets up an output that puts what is written to it into newly taken memory, to be given back in the caller's place
   (empty to start with).
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void ASN_AllocStreamConstructor(AsnAllocStream *ctx, ITEM *out)
{
    ctx->out = out;
    out->data = 0;
    out->len = 0;
    ctx->base.vtbl = &asn_alloc_asn_alloc_stream_vtable;
}

/* The write routine of the output that takes memory: takes memory of the length written and copies the bytes in. A
   second write is refused with the bad-value error, because a packing job writes everything in one go. Out: 0, the
   bad-value error, or the out-of-memory error.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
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
