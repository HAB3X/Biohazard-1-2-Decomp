// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > kit_misc.c */
/* INSDNAS.BIN, File 2's DNAS installer: RSA's RCOM 1.1.0 crypto library, DES key checks: the check bits (DES uses 7
   bits of each key byte; the lowest bit of each byte is a check bit, set so the byte has an odd number of one bits)
   and the weak keys. The DNAS check (Sony's disc and network check, run before File 2 goes online) uses the library
   to scramble, unscramble and check its data; the player sees only the check's progress. Names are RSA's, from the
   RCOM 1.1.0 source in open-bn (the published source of Sony's BB Navigator).
   Games: File 2 only.
   Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/kit_misc.c

#include "rcom/bsafe.h"

/* The 16 weak and semi-weak DES keys of the standard, 8 bytes each. */
extern unsigned char kit_misc_DES_WEAK_KEYS[16][8];

/* Says whether a DES key is one of the 16 weak or half-weak keys the DES standard lists, which scramble badly (with
   the 4 weak ones, scrambling twice gives the data back). Out: 0, or BE_KEY_WEAK when it is one. Runs during the
   DNAS check, when a DES key is checked.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int DESIsWeakKey(void *key)
{
    int i;
    unsigned char *p;

    for (i = 0, p = kit_misc_DES_WEAK_KEYS[0]; i < 16; i++) {
        if (T_memcmp(p, key, 8) == 0)
            return BE_KEY_WEAK;
        p += 8;
    }
    return 0;
}

/* Sets the check bit of each byte of a DES key: the lowest bit is set or cleared so that every byte has an odd
   number of one bits. Runs during the DNAS check, when a DES key is stored.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
void SetDESParity(void *key)
{
    unsigned char *p = (unsigned char *)key;
    unsigned int i;

    for (i = 0; i < 8; i++) {
        unsigned int mask;
        int count = 0;

        /* Count the one bits in the byte's top 7 bits. */
        for (mask = 128; mask >= 2; mask >>= 1) {
            if (p[i] & mask)
                count++;
        }
        /* Already odd: clear the check bit; even: set it. */
        if (count & 1)
            p[i] &= 0xfe;
        else
            p[i] |= 1;
    }
}

/* Checks that every byte of a DES key has its check bit right, by setting the bits on a copy and comparing; the copy
   is wiped after. Out: 0, or BE_WRONG_KEY_INFO when one is wrong. Runs during the DNAS check, when a DES key is read
   from a key record.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int CheckDESParity(void *key)
{
    unsigned char tmp[8];
    int status;

    T_memcpy(tmp, key, 8);
    SetDESParity(tmp);
    status = T_memcmp(tmp, key, 8) ? BE_WRONG_KEY_INFO : 0;
    T_memset(tmp, 0, 8);
    return status;
}
