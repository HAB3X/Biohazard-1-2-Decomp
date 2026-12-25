// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > kit_misc.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (kit_misc.c).
   It runs during the DNAS check (Sony's online disc check, which runs before the game goes online).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/kit_misc.c
/*
 * The DES key helpers: parity and the weak keys.
 */

#include "rcom/bsafe.h"

/* The 16 weak and semi-weak DES keys of the standard, 8 bytes each. */
extern unsigned char kit_misc_DES_WEAK_KEYS[16][8];

/* Says whether a DES key is one of the 16 known weak keys, which scramble badly. Out: 0, or the "weak key" error.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

/* Sets the check bit of each byte of a DES key: the lowest bit is set so that every byte has an odd number of 1 bits.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void SetDESParity(void *key)
{
    unsigned char *p = (unsigned char *)key;
    unsigned int i;

    for (i = 0; i < 8; i++) {
        unsigned int mask;
        int count = 0;

        for (mask = 128; mask >= 2; mask >>= 1) {
            if (p[i] & mask)
                count++;
        }
        if (count & 1)
            p[i] &= 0xfe;
        else
            p[i] |= 1;
    }
}

/* Checks that every byte of a DES key has its check bit right. Out: 0, or an error.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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
