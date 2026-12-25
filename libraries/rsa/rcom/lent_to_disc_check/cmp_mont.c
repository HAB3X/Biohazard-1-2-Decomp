// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > cmp_mont.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (cmp_mont.c).
   It runs during the DNAS check (Sony's online disc check, which runs before the game goes online).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/cmp_mont.c
/*
 * The Montgomery kernel of the CMP_* numbers: conversions, the coefficient, product and square.
 */

#include "rcom/cmp.h"
#include "rcom/bsafe.h"


/* Puts a big number into Montgomery form for a given modulus. Montgomery form is a way of writing numbers for one fixed
   modulus (the number remainders are taken by) that lets the library multiply and take remainders without slow
   division. Out: 0; 0x108 (too large) when the number is not smaller than the modulus.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int CMP_ConvertToMont(CMPInt *a, CMPInt *n, CMPInt *out)
{
    CMPInt t;
    int nlen = n->length;
    int alloc;
    int rc;
    int i;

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

/* Takes a big number out of Montgomery form (see CMP_ConvertToMont) back to ordinary form. Out: 0, or an error.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

/* Works out, bit by bit, the one helper number the Montgomery speed-up needs for a modulus: multiplying by it cancels
   the modulus's lowest piece, so remainders can be taken by moving pieces instead of dividing. The modulus must be odd.
   Out: 0; 0x107 (bad modulus) when it is even.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int CMP_ComputeMontCoeff(CMPInt *n, int *out)
{
    unsigned long lsw = n->value[0];
    unsigned long bit, mask, inv, prod;
    int i;

    if ((lsw & 1) == 0)
        return 0x107;

    inv = 1;
    bit = 2;
    mask = 3;
    prod = (lsw * inv) & mask;
    if (bit < prod)
        inv += bit;

    for (i = 0x1d; i >= 0; i--) {
        bit <<= 1;
        mask |= bit;
        prod = (lsw * inv) & mask;
        inv += (bit < prod) ? bit : 0;
    }

    *out = ~inv + 1;
    return 0;
}

/* Squares a big number in Montgomery form. Each product of two different pieces appears twice in a square, so it is
   worked out once and doubled; the squares of single pieces are added; then the remainder is taken the Montgomery way.
   Out: 0, or an error.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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
    if (out->allocated < len2 + 3) {
        rc = CMP_reallocNoCopy(len2 + 3, out);
        if (rc != 0)
            return rc;
    }
    ov = out->value;
    T_memset(ov, 0, (len2 + 3) * sizeof(unsigned long));
    out->length = 1;

    for (i = 0; i < alen - 1; i++)
        CMP_VectorMultiply(a->value[i], a, i + 1, a->length - 1 - i, out, 2 * i + 1);

    if ((rc = CMP_RecomputeLength(len2, out)) != 0)
        return rc;
    if ((rc = CMP_ShiftLeftByBits(1, out)) != 0)
        return rc;
    CMP_AddInTrace(a, out);

    for (i = 0; i < nlen; i++)
        CMP_VectorMultiply(ov[i] * n0, n, 0, nlen, out, i);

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

/* Multiplies two big numbers in Montgomery form and takes the remainder by the modulus, piece by piece, without any
   division. The power sum spends most of its time here. Out: 0, or an error.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int CMP_MontProduct(CMPInt *a, CMPInt *b, CMPInt *n, unsigned long n0, CMPInt *out)
{
    int nlen = n->length;
    int len2 = nlen * 2;
    unsigned long *ov;
    unsigned long *av;
    int alen;
    int i;
    int rc;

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
    for (i = 0; i < alen; i++) {
        CMP_VectorMultiply(av[i], b, 0, b->length, out, i);
        CMP_VectorMultiply(ov[i] * n0, n, 0, nlen, out, i);
    }
    for (; i < nlen; i++)
        CMP_VectorMultiply(ov[i] * n0, n, 0, nlen, out, i);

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
