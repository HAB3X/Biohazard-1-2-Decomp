// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > rcom_extra_r8a.c */
/* netdnas: setting up an input source for unpacking, from RSA's scrambling library (the code is the library's own, as
   open-bn has it). Unpacking reads packed values (each a kind number, a length and its bytes) back; an input source
   hands the bytes over a piece at a time, so a message need not be in memory all at once. The words these comments use
   are explained in libraries/README.md. */

#define ASN_FlushStreamConstructor func_0071B818
#define asn_stream_asn_flush_stream_vtable D_00759948

#ifdef VERSION_F2
/* File 2's lists name these routines after File 2's addresses. */
#define D_00759948 f2_D_007456E8
#endif

#include "rcom/asn.h"
#include "rcom/bsafe.h"

/* match: T_memset with an answer declared, which keeps register v0 busy, so the table's address goes to v1 as in the
   game; with bsafe.h's own T_memset (no answer) it goes to v0. */
void *T_memset_ret(void *s, int c, unsigned int n) __asm__("T_memset");
/* The method table of the flush stream. */
extern AsnStreamVtbl asn_stream_asn_flush_stream_vtable;
#define T_memset T_memset_ret

/* Sets up an input record that reads from the given source: notes the source, clears its holding memory (none taken
   yet) and gives it the routines of this kind of input.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check. */
// src: OPENBN ref/rcom-1.1.0 ASN_FlushStreamConstructor
void ASN_FlushStreamConstructor(AsnStream *ctx, AsnStreamSource *source)
{
    ctx->source = source;
    T_memset(&ctx->buffer, 0, 8);
    ctx->vtbl = &asn_stream_asn_flush_stream_vtable;
}
