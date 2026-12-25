// cc: ee-gcc2.96 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > cmp_modular.c */
/* INSDNAS.BIN, File 2's DNAS installer: RSA's RCOM 1.1.0 crypto library, its big-number code (CMP): adding,
   subtracting and multiplying with the remainder by a modulus taken, and the inverse. The DNAS check (Sony's disc
   and network check, run before File 2 goes online) uses these inside the RSA sums; the player sees only the check's
   progress. Names are RSA's, from the RCOM 1.1.0 source in open-bn (the published source of Sony's BB Navigator).
   Words such as big number, modulus and error code are explained in libraries/README.md. The CMP error numbers here:
   0x107 (263) the modulus is 0; 0x108 (264) the number is not smaller than the modulus; 0x10B (267) there is no
   inverse.
   Games: File 2 only.
   Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/cmp_modular.c

#include "rcom/cmp.h"

/* Adds two big numbers and takes the remainder by the modulus; for inputs already below the modulus one subtraction
   is enough. Out: 0, or an error. Runs during the DNAS check, inside the RSA sums.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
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
   Runs during the DNAS check, inside the RSA sums.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int CMP_ModSubtract(CMPInt *a, CMPInt *b, CMPInt *m, CMPInt *dst)
{
    CMPInt t;
    int rc;

    CMP_Constructor(&t);
    do {
        /* a not smaller: subtract, then take the remainder if the answer is not below the modulus. */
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
        /* b larger: the answer is below 0, so work out b - a and give the modulus less that. */
        if ((rc = CMP_Subtract(b, a, &t)) != 0)
            break;
        if (CMP_Compare(&t, m) <= 0) {
            rc = CMP_Subtract(m, &t, dst);
            break;
        }
        /* b - a is more than the modulus: take its remainder first; a remainder of 0 gives 0. */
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

/* Multiplies two big numbers and takes the remainder by the modulus, the plain way. Out: 0, or an error. Runs during
   the DNAS check, inside the RSA sums.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Finds the inverse of a by the modulus m: the number that, multiplied by a, leaves a remainder of 1 on division by
   m. Out: 0, 0x108 when a is not smaller than m, 0x107 when m is 0, or 0x10B when a and m share a divisor (there is
   no inverse).
   Not built into the game: the skip list holds this copy back (its bytes differ from the game's).
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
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
