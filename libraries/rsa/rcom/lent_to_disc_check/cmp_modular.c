// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > cmp_modular.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (cmp_modular.c).
   It runs during the DNAS check (Sony's online disc check, which runs before the game goes online).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/cmp_modular.c
/*
 * CMP_* modular add, subtract, multiply and inverse.
 */

#include "rcom/cmp.h"


/* Adds two big numbers and takes the remainder by the modulus; for inputs already below the modulus one subtraction is
   enough. Out: 0, or an error.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int CMP_ModAdd(CMPInt *a, CMPInt *b, CMPInt *m, CMPInt *dst)
{
    CMPInt t;
    int rc;

    CMP_Constructor(&t);
    do {
        if ((rc = CMP_Add(a, b, dst)) != 0)
            break;
        if (CMP_Compare(dst, m) < 0)
            break;
        if ((rc = CMP_SubtractInPlace(m, dst)) != 0)
            break;
        if (CMP_Compare(dst, m) < 0)
            break;
        if ((rc = CMP_ModularReduce(dst, m, &t)) != 0)
            break;
        rc = CMP_Move(&t, dst);
    } while (0);
    CMP_Destructor(&t);
    return rc;
}

/* Subtracts one big number from another and brings the answer into the range 0 to the modulus. Out: 0, or an error.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int CMP_ModSubtract(CMPInt *a, CMPInt *b, CMPInt *m, CMPInt *dst)
{
    CMPInt t;
    int rc;

    CMP_Constructor(&t);
    do {
        if (CMP_Compare(a, b) >= 0) {
            if ((rc = CMP_Subtract(a, b, dst)) != 0)
                break;
            if (CMP_Compare(dst, m) < 0)
                break;
            if ((rc = CMP_ModularReduce(dst, m, &t)) != 0)
                break;
            rc = CMP_Move(&t, dst);
            break;
        }
        if ((rc = CMP_Subtract(b, a, &t)) != 0)
            break;
        if (CMP_Compare(&t, m) <= 0) {
            rc = CMP_Subtract(m, &t, dst);
            break;
        }
        if ((rc = CMP_Move(&t, dst)) != 0)
            break;
        if ((rc = CMP_ModularReduce(dst, m, &t)) != 0)
            break;
        if (t.length == 1 && t.value[0] == 0) {
            dst->length = 1;
            dst->value[0] = 0;
            break;
        }
        rc = CMP_Subtract(m, &t, dst);
    } while (0);
    CMP_Destructor(&t);
    return rc;
}

/* Multiplies two big numbers and takes the remainder by the modulus, the plain way. Out: 0, or an error.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int CMP_ModMultiply(CMPInt *a, CMPInt *b, CMPInt *m, CMPInt *dst)
{
    CMPInt temp;
    int rc;

    CMP_Constructor(&temp);
    do {
        rc = CMP_Multiply(a, b, &temp);
        if (rc != 0)
            break;
        rc = CMP_ModularReduce(&temp, m, dst);
    } while (0);
    CMP_Destructor(&temp);
    return rc;
}

/* Finds the inverse of `a`: the number that, multiplied by `a`, leaves a remainder of 1 on division by `m`. RSA needs
   this to make a private key from its primes. Out: 0; 0x108 (too large) when `a` is not smaller than `m`; 0x107 (bad
   modulus) when `m`'s top piece is 0; 0x10B (no inverse) when no such number exists.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int CMP_ModInvert(CMPInt *a, CMPInt *m, CMPInt *out)
{
    CMPInt g;
    CMPInt u;
    int rc;

    CMP_Constructor(&g);
    CMP_Constructor(&u);
    do {
        if (CMP_Compare(a, m) >= 0) {
            rc = 0x108;
            if (m->value[m->length - 1] == 0)
                rc = 0x107;
            break;
        }
        if ((rc = CMP_ComputeExtendedGCD(a, m, out, &g, &u)) != 0)
            break;
        if (u.length != 1 || u.value[0] != 1)
            rc = 0x10b;
    } while (0);
    CMP_Destructor(&g);
    CMP_Destructor(&u);
    return rc;
}
