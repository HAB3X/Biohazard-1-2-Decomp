// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > rcom_extra_plain_r8a_f2.c */
/* INSDNAS.BIN, File 2's DNAS installer: one function of RSA's RCOM library that the library list does not link here:
   the game's own copy (the body is the library's own; the #defines below stand for this program's address names).
   The DNAS check (Sony's disc and network check, run before File 2 goes online) reads packed data through it; the
   player sees only the check's progress. Words such as packed item and function table are explained in
   libraries/README.md. The lines above the function declare T_memset (the library's memory fill) a second time,
   under a name that gives back a value: the same function, declared the way the game's code calls it here, so the
   call rebuilds its exact bytes.
   Games: File 2 only.
   Versions: Japanese. */

#define ASN_FlushStreamConstructor func_006BC1F0
#define asn_stream_asn_flush_stream_vtable D_006D9448

#include "rcom/asn.h"
#include "rcom/bsafe.h"

void *T_memset_ret(void *s, int c, unsigned int n) __asm__("T_memset");
/* The method table of the flush stream. */
extern AsnStreamVtbl asn_stream_asn_flush_stream_vtable;
#define T_memset T_memset_ret

/* Sets up an input stream for unpacking: a record that reads packed bytes from a given source (a reader function
   that hands them out a piece at a time). It notes the source, clears its 8 bytes of holding memory (where and how
   long; none taken yet), and gives it the stream's function table. Runs during the DNAS check, when it unpacks data
   that arrives in pieces (ASN_DecodeFromStream).
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0 ASN_FlushStreamConstructor
void ASN_FlushStreamConstructor(AsnStream *ctx, AsnStreamSource *source)
{
    ctx->source = source;
    T_memset(&ctx->buffer, 0, 8);
    ctx->vtbl = &asn_stream_asn_flush_stream_vtable;
}
