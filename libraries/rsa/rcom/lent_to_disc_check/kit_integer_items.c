// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > kit_integer_items.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (kit_integer_items.c).
   It runs during the DNAS check (Sony's online disc check, which runs before the game goes online).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/kit_integer_items.c
/*
 * AllocAndCopyIntegerItems: copies the integer items of a key into the pool of the key object.
 */

#include "rcom/aglobal.h"
#include "rcom/bsafe.h"


/* Copies a set of big numbers that make up a key (each stored highest byte first) from the caller's record into a key
   record's own memory, without leading zero bytes. Out: 0, or an error.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int AllocAndCopyIntegerItems(void *outBuf, void *header, ITEM *layoutBase,
                             ITEM **items, unsigned int count, void *ctx)
{
    unsigned int i;

    for (i = 0; i < count; i++) {
        unsigned int off = (unsigned int)((char *)items[i] - (char *)layoutBase);
        ITEM *dst = (ITEM *)((char *)outBuf + off);
        ITEM item = *(ITEM *)((char *)header + off);
        int status;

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
