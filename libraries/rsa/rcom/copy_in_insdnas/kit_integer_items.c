// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > kit_integer_items.c */
/* INSDNAS.BIN, File 2's DNAS installer: RSA's RCOM 1.1.0 crypto library, copying the big numbers that make up a key
   into a key record's own memory. The DNAS check (Sony's disc and network check, run before File 2 goes online) uses
   it when it stores RSA keys; the player sees only the check's progress. Names are RSA's, from the RCOM 1.1.0 source
   in open-bn (the published source of Sony's BB Navigator). Words such as big number and key record are explained in
   libraries/README.md.
   Games: File 2 only.
   Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/kit_integer_items.c
/* This overlay's C already defines these under their address names. */
#define B_MemoryPoolAllocAndCopy func_006BCD80


#include "rcom/aglobal.h"
#include "rcom/bsafe.h"

/* Copies some of the big numbers of a key (each stored highest byte first, as an 8-byte entry: where its bytes are
   and how many) from the caller's record into the key record's own memory, without zero bytes in front. In: outBuf,
   the record to fill; header, the caller's record of the same layout; layoutBase and items, a sample record and the
   entries in it to copy; count, how many; ctx, the key record whose pool takes the memory. Out: 0, or BE_ALLOC when
   memory runs out. Runs during the DNAS check, when it stores an RSA key.
   Name: RSA's, from the RCOM source in open-bn.

   The layout trick: the sample record is only there to give places. Each entry is found by its distance in bytes
   from the sample record's start, and that same distance finds it in both the caller's record and the one being
   filled, so one function copies any choice of entries from any key layout.

   Games: File 2 only.
   Versions: Japanese. */
int AllocAndCopyIntegerItems(void *outBuf, void *header, ITEM *layoutBase,
                             ITEM **items, unsigned int count, void *ctx)
{
    unsigned int i;

    for (i = 0; i < count; i++) {
        /* The entry's distance from the sample record's start finds it in both records. */
        unsigned int off = (unsigned int)((char *)items[i] - (char *)layoutBase);
        ITEM *dst = (ITEM *)((char *)outBuf + off);
        ITEM item = *(ITEM *)((char *)header + off);
        int status;

        /* Skip zero bytes in front, then copy the rest into the key record's pool. */
        while (item.len != 0 && *(unsigned char *)item.data == 0) {
            item.len--;
            item.data = (unsigned char *)item.data + 1;
        }
        dst->len = item.len;
        status = B_MemoryPoolAllocAndCopy(ctx, (void **)&dst->data, item.data, item.len);
        if (status != 0)
            return status;
    }
    return 0;
}
