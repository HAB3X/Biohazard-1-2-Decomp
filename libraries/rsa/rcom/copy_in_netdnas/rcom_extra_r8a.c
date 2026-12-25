// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > rcom_extra_r8a.c */
/* netdnas: the constructor of the ASN.1 flush stream, from the RSA RCOM library (the body is the library's own).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#define ASN_FlushStreamConstructor func_0071B818
#define asn_stream_asn_flush_stream_vtable D_00759948

#ifdef VERSION_F2
/* File 2's lists name these routines after File 2's addresses. */
#define D_00759948 f2_D_007456E8
#endif

#include "rcom/asn.h"
#include "rcom/bsafe.h"

void *T_memset_ret(void *s, int c, unsigned int n) __asm__("T_memset");
/* The method table of the flush stream. */
extern AsnStreamVtbl asn_stream_asn_flush_stream_vtable;
#define T_memset T_memset_ret

/* Sets up an input that reads from a given source, with no memory taken yet.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0 ASN_FlushStreamConstructor
void ASN_FlushStreamConstructor(AsnStream *ctx, AsnStreamSource *source)
{
    ctx->source = source;
    T_memset(&ctx->buffer, 0, 8);
    ctx->vtbl = &asn_stream_asn_flush_stream_vtable;
}
