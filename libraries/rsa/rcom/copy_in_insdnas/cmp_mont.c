// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > cmp_mont.c */
/* INSDNAS.BIN, File 2's DNAS installer: RSA's RCOM 1.1.0 crypto library, its big-number code (CMP): Montgomery form,
   the way the power sum keeps its numbers so that each remainder needs no division (see libraries/README.md). Into
   and out of the form, its helper number, and the form's multiply and square. The DNAS check (Sony's disc and
   network check, run before File 2 goes online) uses these inside every RSA power sum; the player sees only the
   check's progress. Names are RSA's, from the RCOM 1.1.0 source in open-bn (the published source of Sony's BB
   Navigator). Words such as big number, piece, Montgomery form and error code are explained in libraries/README.md.
   The CMP error numbers here: 0x107 (263) an even modulus; 0x108 (264) the number is not smaller than the modulus.
   In Montgomery form a number a is kept as a times R, remainder by the modulus, where R is one piece's worth for
   every piece of the modulus (2 to the power 64 times the modulus's length, in the game). A product in the form is
   cut back by adding a multiple of the modulus that makes its low pieces 0, then dropping those pieces.
   Built into the game: CMP_ConvertFromMont, CMP_MontSquare and CMP_MontProduct. The others are not (each says why).
   Games: File 2 only.
   Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/cmp_mont.c
/* This overlay's C already defines these under their address names. */
#define CMP_RecomputeLength func_006C1C58
#define CMP_ShiftRightByCMPWords func_006C1B08


#include "rcom/cmp.h"
#include "rcom/bsafe.h"

/* Puts a big number into Montgomery form for a given modulus: moves it up by as many pieces as the modulus has
   (times R), then takes the remainder by the modulus. Out: 0, 0x108 when the number is not smaller than the modulus,
   or an error.
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int CMP_ConvertToMont(CMPInt *a, CMPInt *n, CMPInt *out)
{
    CMPInt t;
    int nlen = n->length;
    int alloc;
    int rc;
    int i;

    /* The number must be smaller than the modulus: compare lengths, then pieces from the top. */
    if (nlen < a->length)
        return 0x108;
    if (nlen == a->length) {
        i = nlen - 1;
        while (i >= 0 && n->value[i] == a->value[i])
            i--;
        if (i < 0)
            return 0x108;
        if (n->value[i] < a->value[i])
            return 0x108;
    }

    /* Times R (move up by the modulus's length in pieces), then the remainder by the modulus. */
    alloc = nlen * 2 + 1;
    CMP_Constructor(&t);
    do {
        if ((rc = CMP_reallocNoCopy(alloc, &t)) != 0)
            break;
        if ((rc = CMP_Move(a, &t)) != 0)
            break;
        if ((rc = CMP_ShiftLeftByCMPWords(nlen, &t)) != 0)
            break;
        rc = CMP_ModularReduce(&t, n, out);
    } while (0);
    CMP_Destructor(&t);
    return rc;
}

/* Takes a big number out of Montgomery form: a Montgomery multiply by 1 divides by R once, which leaves the plain
   number. Out: 0, or an error. Runs during the DNAS check, at the end of each power sum.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int CMP_ConvertFromMont(CMPInt *mont_in, CMPInt *n, unsigned long n0, CMPInt *out)
{
    CMPInt one;
    int rc;

    CMP_Constructor(&one);
    do {
        rc = CMP_reallocNoCopy(1, &one);
        if (rc != 0)
            break;
        one.value[0] = 1;
        one.length = 1;
        rc = CMP_MontProduct(mont_in, &one, n, n0, out);
    } while (0);
    CMP_Destructor(&one);
    return rc;
}

/* Works out the helper number the Montgomery form needs for a modulus: minus the inverse of the modulus's lowest
   piece, by a power of 2, built one bit at a time. The modulus must be odd. Out: 0, or 0x107 when it is even.
   Not built into the game: INSDNAS uses its own copy (func_006BF5F8; rcom_extra_plain_f2.c calls it by this name).
   This copy is open-bn's, written for 32-bit pieces: it builds a 32-bit helper (2 bits first, then 30 more, for i
   from 0x1D = 29 down to 0); the game's pieces are 64 bits.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int CMP_ComputeMontCoeff(CMPInt *n, int *out)
{
    unsigned long lsw = n->value[0];
    unsigned long bit, mask, inv, prod;
    int i;

    if ((lsw & 1) == 0)
        return 0x107;

    /* Start with the lowest bit (an odd number's inverse is odd) and fix the second. */
    inv = 1;
    bit = 2;
    mask = 3;
    prod = (lsw * inv) & mask;
    if (bit < prod)
        inv += bit;

    /* For each next bit up: add it when the product so far has that bit wrong. */
    for (i = 0x1d; i >= 0; i--) {
        bit <<= 1;
        mask |= bit;
        prod = (lsw * inv) & mask;
        inv += (bit < prod) ? bit : 0;
    }

    /* The helper is minus the inverse. */
    *out = ~inv + 1;
    return 0;
}

/* Squares a big number in Montgomery form: each cross product (piece i times piece j) is worked out once and
   doubled, the squares of the pieces are added, and the answer is cut back by the modulus. Out: 0, or 0x100 when
   memory runs out.
   Runs during the DNAS check, inside every power sum.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int CMP_MontSquare(CMPInt *a, CMPInt *n, unsigned long n0, CMPInt *out)
{
    int nlen = n->length;
    int len2 = nlen * 2;
    unsigned long *ov;
    int alen;
    int cmp;
    int i;
    int rc;

    alen = a->length;
    /* Room for the full square: twice the modulus's length, plus 3 spare pieces for carries; cleared to 0. */
    if (out->allocated < len2 + 3) {
        rc = CMP_reallocNoCopy(len2 + 3, out);
        if (rc != 0)
            return rc;
    }
    ov = out->value;
    T_memset(ov, 0, (len2 + 3) * sizeof(unsigned long));
    out->length = 1;

    /* Every cross product once, then doubled (shift up 1 bit), then the pieces' own squares added (CMP_AddInTrace). */
    for (i = 0; i < alen - 1; i++)
        CMP_VectorMultiply(a->value[i], a, i + 1, a->length - 1 - i, out, 2 * i + 1);

    if ((rc = CMP_RecomputeLength(len2, out)) != 0)
        return rc;
    if ((rc = CMP_ShiftLeftByBits(1, out)) != 0)
        return rc;
    CMP_AddInTrace(a, out);

    /* Cut back: for each low piece, add the modulus times (that piece times the helper), which makes the piece 0. */
    for (i = 0; i < nlen; i++)
        CMP_VectorMultiply(ov[i] * n0, n, 0, nlen, out, i);

    /* Drop the zero low pieces (divide by R), trim, and take the modulus off once if the answer is not below it. */
    out->length = len2 + 1;
    CMP_ShiftRightByCMPWords(nlen, out);
    CMP_RecomputeLength(nlen, out);
    cmp = CMP_Compare(n, out);
    if (cmp < 0) {
        if ((rc = CMP_SubtractInPlace(n, out)) != 0)
            return rc;
    } else if (cmp == 0) {
        out->value[0] = 0;
        out->length = 1;
    }
    return 0;
}

/* Multiplies two big numbers in Montgomery form and cuts the answer back, piece by piece, without any division. This
   is the innermost step of the power sum. Out: 0, or 0x100 when memory runs out. Runs during the DNAS check, many
   times in every power sum.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int CMP_MontProduct(CMPInt *a, CMPInt *b, CMPInt *n, unsigned long n0, CMPInt *out)
{
    int nlen = n->length;
    int len2 = nlen * 2;
    unsigned long *ov;
    unsigned long *av;
    int alen;
    int i;
    int rc;

    /* Room for the full product: twice the modulus's length, plus 3 spare pieces for carries; cleared to 0. */
    if (out->allocated < len2 + 3) {
        rc = CMP_reallocNoCopy(len2 + 3, out);
        if (rc != 0)
            return rc;
    }
    ov = out->value;
    T_memset(ov, 0, (len2 + 3) * sizeof(unsigned long));
    out->length = 1;

    alen = a->length;
    av = a->value;
    /* For each piece of a: add that piece times b, then cut back the low piece by adding the modulus times (that
       piece times the helper). */
    for (i = 0; i < alen; i++) {
        CMP_VectorMultiply(av[i], b, 0, b->length, out, i);
        CMP_VectorMultiply(ov[i] * n0, n, 0, nlen, out, i);
    }
    /* Cut back the rest of the low pieces the same way. */
    for (; i < nlen; i++)
        CMP_VectorMultiply(ov[i] * n0, n, 0, nlen, out, i);

    /* Drop the zero low pieces (divide by R), trim, and take the modulus off once if the answer is not below it. */
    out->length = len2 + 1;
    CMP_ShiftRightByCMPWords(nlen, out);
    CMP_RecomputeLength(nlen, out);
    if (CMP_Compare(out, n) >= 0) {
        rc = CMP_SubtractInPlace(n, out);
        if (rc != 0)
            return rc;
    }
    return 0;
}
