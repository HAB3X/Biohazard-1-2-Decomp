// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* netdnas: functions of the RSA RCOM library that the library list can't link (they call a function of their own object that is still asm). */

#define ASN_FlushStreamConstructor func_0071B818
#define asn_stream_asn_flush_stream_vtable D_00759948

#ifdef VERSION_F2
/* File 2's lists name these routines after File 2's addresses. */
#define D_00759948 f2_D_007456E8
#endif

#include "openbn/rcom-1.1.0/asn.h"
#include "openbn/rcom-1.1.0/bsafe.h"

void *T_memset_ret(void *s, int c, unsigned int n) __asm__("T_memset");
/* The method table of the flush stream. */
extern AsnStreamVtbl asn_stream_asn_flush_stream_vtable;
#define T_memset T_memset_ret

// src: OPENBN ref/rcom-1.1.0 ASN_FlushStreamConstructor
void ASN_FlushStreamConstructor(AsnStream *ctx, AsnStreamSource *source)
{
    ctx->source = source;
    T_memset(&ctx->buffer, 0, 8);
    ctx->vtbl = &asn_stream_asn_flush_stream_vtable;
}
