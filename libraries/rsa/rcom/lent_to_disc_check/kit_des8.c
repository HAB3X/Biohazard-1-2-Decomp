// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > kit_des8.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (kit_des8.c).
   It runs during the DNAS check (Sony's online disc check, which runs before the game goes online).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/kit_des8.c
/*
 * KIT_DES8: the key info type of an 8-byte DES key, checked for parity.
 */

#include "rcom/bsafe_kitype.h"
#include "rcom/bsafe.h"


extern B_KeyInfoType KIT_DES8;

/* Hands back the descriptor for a key given as an 8-byte DES key. (A key is put into a key record, or read back from
   it, by naming one of these forms.) Out: 1.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int KI_DES8(void **info)
{
    *info = &KIT_DES8;
    return 1;
}

/* Stores an 8-byte DES key in a key record and sets the check bit of each byte. Out: 0, or an error.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

/* Gives a key record's 8-byte key as a DES key, after checking each byte's check bit. Out: 0, or an error.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int KIT_DES8MakeInfo(void **out, void *key)
{
    int status = B_KeyGetInfo(key, out, &KIT_8Byte);
    if (status != 0)
        return status;
    return CheckDESParity(*out);
}
