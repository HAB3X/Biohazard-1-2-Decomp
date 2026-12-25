// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > ki.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (ki.c).
   It runs during the DNAS check (Sony's online disc check, which runs before the game goes online).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/ki.c
/*
 * KITItem: the key info type of a generic {data, len} item (KI_Item, KITItemAddInfo).
 */
#include "rcom/bsafe_kitype.h"
#include "rcom/bsafe.h"


extern B_KeyInfoType KITItem;

/* Hands back the descriptor for a key given as plain bytes and a length. (A key is put into a key record, or read back
   from it, by naming one of these forms.) Out: 1.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int KI_Item(void **info)
{
    *info = &KITItem;
    return 1;
}

/* Stores a key given as plain bytes: copies the bytes into the key record and notes their length. Unlike the other
   forms, it does not also file the key under its descriptor. Out: 0, or an error.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int KITItemAddInfo(void *ctx, unsigned int *header)
{
    void *entry;
    int status;

    status = B_MemoryPoolAllocAndCopy(ctx, &entry, (void *)header[0], header[1]);
    if (status != 0)
        return status;
    return B_KeyAddItemInfo(ctx, entry, header[1]);
}
