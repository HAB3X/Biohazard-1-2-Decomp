// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > cmp_shl.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (cmp_shl.c).
   It runs during the DNAS check (Sony's online disc check, which runs before the game goes online).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/cmp_shl.c
/*
 * CMP_* subtract in place, signed subtract, shifts by words and by bits, length and bit tests.
 */

#include "rcom/cmp.h"
#include "rcom/bsafe.h"


/* Subtracts the first big number from the second, in place. Out: 0; 0x109 (below zero) when the answer would be
   negative.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int CMP_SubtractInPlace(CMPInt *a, CMPInt *b)
{
    int blen = b->length;
    int alen = a->length;
    unsigned long *bv = b->value;
    unsigned long *av = a->value;
    int borrow = 0;
    int i, j;

    if (blen < alen)
        return 0x109;

    for (i = 0; i < alen; i++) {
        borrow = bv[i];
        bv[i] = borrow - av[i];
        borrow = (borrow < bv[i]);
        if (borrow) {
            for (j = i + 1; j < blen; j++) {
                borrow = bv[j];
                bv[j]--;
                borrow = (borrow < bv[j]);
                if (!borrow)
                    break;
            }
        }
    }

    if (borrow)
        return 0x109;

    while (b->value[b->length - 1] == 0 && b->length >= 2)
        b->length--;
    return 0;
}

/* Subtracts two big numbers that each come with a separate sign, giving the size of the answer and its sign. Out: 0, or
   an error.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int CMP_SubtractSigned(CMPInt *a, int signA, CMPInt *b, int signB, CMPInt *dst, int *sign_out)
{
    int cmp = CMP_Compare(a, b);

    if (cmp >= 0) {
        *sign_out = signA;
        if (signA == signB)
            return CMP_Subtract(a, b, dst);
        return CMP_Add(a, b, dst);
    }

    *sign_out = -signB;
    if (signA == signB)
        return CMP_Subtract(b, a, dst);
    return CMP_Add(a, b, dst);
}

/* Moves a big number up by whole 64-bit pieces (multiplying by a power of 2 to the 64), in place. Out: 0, or an error.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int CMP_ShiftLeftByCMPWords(int n, CMPInt *x)
{
    int oldlen;
    int newlen;

    if (n <= 0)
        return 0;

    oldlen = x->length;
    newlen = oldlen + n;
    if (x->allocated < newlen) {
        CMPInt tmp;
        int rc;

        do {
            CMP_Constructor(&tmp);
            if ((rc = CMP_Move(x, &tmp)) != 0)
                break;
            if ((rc = CMP_reallocNoCopy(newlen + 1, x)) != 0)
                break;
            T_memset(x->value, 0, n * sizeof(unsigned long));
            T_memcpy((unsigned char *)x->value + n * sizeof(unsigned long), tmp.value, oldlen * sizeof(unsigned long));
            while (x->value[newlen - 1] == 0 && newlen >= 2)
                newlen--;
            x->length = newlen;
        } while (0);
        CMP_Destructor(&tmp);
        return rc;
    }
    T_memmove((unsigned char *)x->value + n * sizeof(unsigned long), x->value, oldlen * sizeof(unsigned long));
    T_memset(x->value, 0, n * sizeof(unsigned long));
    while (x->value[newlen - 1] == 0 && newlen >= 2)
        newlen--;
    x->length = newlen;
    return 0;
}

/* Moves a big number up by a number of bits, in place, growing by a piece when the top carries out. Out: 0, or an
   error.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int CMP_ShiftLeftByBits(int bits, CMPInt *x)
{
    int invShift;
    int i;
    unsigned long carry;
    unsigned long *v;

    if (bits <= 0)
        return 0;

    if (bits >= 64) {
        int wordShift = bits / 64;
        int rc = CMP_ShiftLeftByCMPWords(wordShift, x);
        if (rc != 0)
            return rc;
        bits -= wordShift * 64;
        if (bits == 0)
            return 0;
    }

    i = x->length;
    invShift = 64 - bits;
    carry = x->value[i - 1] >> invShift;
    if (carry != 0) {
        if (x->allocated < i + 1) {
            int rc = CMP_realloc(i + 2, x);
            if (rc != 0)
                return rc;
        }
        x->value[i] = carry;
        x->length = x->length + 1;
    }

    i--;
    v = x->value;
    if (i == 0) {
        v[0] = v[0] << bits;
        return 0;
    }
    v[i] = v[i] << bits;
    while (i-- > 0) {
        v[i + 1] |= v[i] >> invShift;
        v[i] = v[i] << bits;
    }
    return 0;
}

/* Moves a big number down by whole 64-bit pieces, in place; nothing left becomes the value 0. Out: 0.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int CMP_ShiftRightByCMPWords(int n, CMPInt *x)
{
    int newlen = x->length - n;
    x->length = newlen;
    if (newlen > 0) {
        unsigned long *v = x->value;
        T_memmove(v, v + n, newlen * sizeof(unsigned long));
        return 0;
    }
    x->length = 1;
    x->value[0] = 0;
    return 0;
}

/* Moves a big number down by a number of bits, in place. Out: 0, or an error.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int CMP_ShiftRightByBits(int bits, CMPInt *x)
{
    int remBits;
    int invShift;
    int top;
    unsigned long *p;

    if (bits <= 0)
        return 0;

    if (bits >= 64) {
        int wordShift = bits / 64;
        int rc = CMP_ShiftRightByCMPWords(wordShift, x);
        if (rc != 0)
            return rc;
        bits -= wordShift * 64;
        if (bits == 0)
            return 0;
    }

    remBits = bits;
    invShift = 64 - remBits;
    top = x->length - 1;
    p = x->value;

    if (top > 0) {
        unsigned long *q = p;
        int n = top;
        do {
            n--;
            q[0] = (q[0] >> remBits) | (q[1] << invShift);
            q++;
        } while (n != 0);
    }

    p[top] >>= remBits;
    if (p[top] == 0) {
        if (top != 0)
            x->length--;
    }
    return 0;
}

/* Sets a big number's length by trimming zero pieces from a given place downwards. Out: 0.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int CMP_RecomputeLength(int hi, CMPInt *x)
{
    unsigned long *value = x->value;

    while (value[hi] == 0 && hi > 0)
        hi--;
    x->length = hi + 1;
    return 0;
}

/* Counts the 0 bits above the highest 1 bit of a big number's top piece; long division uses it to line the divisor up.
   This routine treats a piece as 32 bits: it tests bit 31. When the top piece is 0 it gives 32, which CMP_Divide and
   CMP_ModularReduce treat as an error. Out: 0.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int CMP_GetOffsetOfMSB(CMPInt *x, int *out)
{
    unsigned long msw = x->value[x->length - 1];
    int n = 0;
    if (msw != 0) {
        while ((msw & 0x80000000UL) == 0) {
            msw <<= 1;
            n++;
        }
        *out = n;
        return 0;
    }
    *out = 0x20;
    return 0;
}

/* Halves a big number in place. Out: 0.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int CMP_ShiftRight1Bit(CMPInt *x)
{
    unsigned long *v = x->value;
    int top = x->length - 1;

    if (top > 0) {
        unsigned long *p = v;
        int n = top;
        do {
            p[0] = (p[0] >> 1) | (p[1] << 63);
            p++;
        } while (--n != 0);
    }

    v[top] >>= 1;
    if (v[top] == 0) {
        if (top != 0)
            x->length--;
    }
    return 0;
}

/* Halves a big number into another. Out: 0, or an error.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int CMP_ShiftRight1BitNotInPlace(CMPInt *src, CMPInt *dst)
{
    int len = src->length;
    unsigned long *sv;
    unsigned long *dv;
    int n;
    int i;

    if (dst->allocated < len) {
        int rc = CMP_reallocNoCopy(len, dst);
        if (rc != 0)
            return rc;
    }

    sv = src->value;
    dv = dst->value;
    n = src->length - 1;
    dst->length = len;

    for (i = 0; i < n; i++) {
        dv[i] = (sv[i] >> 1) | (sv[i + 1] << 63);
    }

    dv[n] = sv[n] >> 1;
    if (dv[n] == 0 && n != 0)
        dst->length--;
    return 0;
}

/* Says whether a big number is even. Out: 1 when it is, else 0.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int CMP_IsCMPEven(CMPInt *x)
{
    return (x->value[0] ^ 1) & 1;
}

/* Says whether a big number is odd. Out: 1 when it is, else 0.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int CMP_IsCMPOdd(CMPInt *x)
{
    return x->value[0] & 1;
}
