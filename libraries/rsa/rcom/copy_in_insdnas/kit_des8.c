// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > kit_des8.c */
/* INSDNAS.BIN, File 2's DNAS installer: RSA's RCOM 1.1.0 crypto library, the key descriptor for an 8-byte DES key
   with its check bits (DES uses 7 bits of each key byte; the lowest bit of each byte is a check bit, set so the byte
   has an odd number of one bits; kit_misc.c sets and checks them). The DNAS check (Sony's disc and network check,
   run before File 2 goes online) uses the library to scramble, unscramble and check its data; the player sees only
   the check's progress. Names are RSA's, from the RCOM 1.1.0 source in open-bn (the published source of Sony's BB
   Navigator). Words such as descriptor and key record are explained in libraries/README.md.
   Games: File 2 only.
   Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/kit_des8.c
/* This overlay's C already defines these under their address names. */
#define B_InfoCacheAddInfo func_006BC940
#define B_KeyGetInfo func_006BCA88
#define B_MemoryPoolAllocAndCopy func_006BCD80


#include "rcom/bsafe_kitype.h"
#include "rcom/bsafe.h"

extern B_KeyInfoType KIT_DES8;

/* Hands back the key descriptor for a key given as an 8-byte DES key. A key is put into a key record, or read back
   from it, by naming one of these forms. Out: 1 (key descriptor functions answer 1 when they hand one back).
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int KI_DES8(void **info)
{
    *info = &KIT_DES8;
    return 1;
}

/* Stores an 8-byte DES key in a key record, after setting the check bit of each byte. The copy is stored twice over:
   as plain bytes, and as the DES-key form itself. Out: 0, or BE_ALLOC when memory runs out. Runs during the DNAS
   check, when a DES scrambler gets its key.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int KIT_DES8AddInfo(void *ctx, void *header)
{
    void *entry;
    int status;

    status = B_MemoryPoolAllocAndCopy(ctx, &entry, header, 8);
    if (status != 0)
        return status;
    SetDESParity(entry);
    status = B_KeyAddItemInfo(ctx, entry, 8);
    if (status != 0)
        return status;
    return B_InfoCacheAddInfo(ctx, &KIT_DES8, entry);
}

/* Gives a key record's key as a DES key: its 8-byte form, after checking every byte's check bit. Out: 0, or
   BE_WRONG_KEY_INFO when a check bit is wrong. Runs during the DNAS check, when a DES scrambler starts with a key
   given in another form.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int KIT_DES8MakeInfo(void **out, void *key)
{
    int status = B_KeyGetInfo(key, out, &KIT_8Byte);
    if (status != 0)
        return status;
    return CheckDESParity(*out);
}
