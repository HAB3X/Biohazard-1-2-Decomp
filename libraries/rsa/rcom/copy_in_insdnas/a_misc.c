// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > a_misc.c */
/* INSDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (a_misc.c).
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/a_misc.c
/*
 * A_IntegerBits: a helper of the BSAFE algae layer (A_*).
 */

#include "rcom/alg.h"

/* Counts the bits a number really uses, for a number stored highest byte first: leading zero bytes and leading zero
   bits are left out. Out: the count; 0 for a number that is all zeros.
   Name: RCOM's own name, from its published source (a_misc.c of RCOM 1.1.0), whose code has the same bytes. File 2's
   disc check installer (INSDNAS.BIN) uses it when it checks the game disc with Sony's online disc check (DNAS),
   before you can play online.
   Games: File 2 only.
   Versions: Japanese. */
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
