// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > a_misc.c */
/* NETDNAS.BIN and NETHTTP.BIN: counting the bits of a number, from RSA's scrambling library (BSAFE). A bit is one
   on-off digit; a byte has 8.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/a_misc.c

#include "rcom/alg.h"

/* Counts the bits a number really uses, for a number stored highest byte first (the way keys are stored): 0 bytes and 0
   bits at its front are left out, so 0x01 0x00 uses 9 bits. The library uses it to check key sizes. Out: the count; 0
   for a number that is all zeros.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by the DNAS check (NETDNAS.BIN) and by the online lobby browser's secure connections (NETHTTP.BIN); each program
   carries its own copy.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
unsigned int A_IntegerBits(unsigned char *value, unsigned int len)
{
    unsigned int i;
    unsigned int bits;
    unsigned int mask;
    unsigned char b;

    for (i = 0; i < len; i++)
        if (value[i] != 0)
            break;
    if (i == len)
        return 0;

    b = value[i];
    i++;
    bits = 8;
    for (mask = 128; (b & mask) == 0; mask >>= 1)
        bits--;

    return (len - i) * 8 + bits;
}
