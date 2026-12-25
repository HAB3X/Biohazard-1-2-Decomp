// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > ki.c */
/* INSDNAS.BIN, File 2's DNAS installer: RSA's RCOM 1.1.0 crypto library, the key descriptor for a key given as plain
   bytes and a length. The DNAS check (Sony's disc and network check, run before File 2 goes online) uses the library
   to scramble, unscramble and check its data; the player sees only the check's progress. Names are RSA's, from the
   RCOM 1.1.0 source in open-bn (the published source of Sony's BB Navigator). Words such as descriptor and key
   record are explained in libraries/README.md.
   Games: File 2 only.
   Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/ki.c
/* This overlay's C already defines these under their address names. */
#define B_MemoryPoolAllocAndCopy func_006BCD80

#include "rcom/bsafe_kitype.h"
#include "rcom/bsafe.h"

extern B_KeyInfoType KITItem;

/* Hands back the key descriptor for a key given as plain bytes and a length. A key is put into a key record, or read
   back from it, by naming one of these forms. Out: 1 (key descriptor functions answer 1 when they hand one back; the
   algorithm ones answer 0).
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int KI_Item(void **info)
{
    *info = &KITItem;
    return 1;
}

/* Stores a key given as plain bytes: copies the bytes into the key record's own memory and notes them with their
   length. Out: 0, or BE_ALLOC when memory runs out. Runs during the DNAS check, when it gives a key record a key as
   bytes.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int KITItemAddInfo(void *ctx, unsigned int *header)
{
    void *entry;
    int status;

    status = B_MemoryPoolAllocAndCopy(ctx, &entry, (void *)header[0], header[1]);
    if (status != 0)
        return status;
    return B_KeyAddItemInfo(ctx, entry, header[1]);
}
