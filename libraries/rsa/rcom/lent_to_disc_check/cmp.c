// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > cmp.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (cmp.c).
   It runs during the DNAS check (Sony's online disc check, which runs before the game goes online). CMP is the
   scrambler library's own big-number code: whole numbers of any length, held as pieces of 8 bytes (64 bits) each,
   lowest first. A few routines still treat a piece as 32 bits; their comments say so. The CMP routines answer 0 when
   they worked, else one of these errors: 0x100 out of memory; 0x102 no bytes given; 0x104 bad input; 0x105 no room for
   the answer; 0x106 bad divisor (its top piece is 0); 0x107 bad modulus (0, even, or a top piece of 0); 0x108 a number
   not smaller than the modulus; 0x109 the answer would be below zero; 0x10A both numbers are 0; 0x10B no inverse
   exists; 0x10C the answer does not fit.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/cmp.c
/*
 * The basic CMP_* operations: swap, move, compare, add and subtract (also of one word), bit length
 * and bit setters.
 */
#include "rcom/cmp.h"
#include "rcom/bsafe.h"


/* Swaps two big numbers by swapping their records; the digit memory changes owner and nothing is copied. Out: 0.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int CMP_SwapContents(CMPInt *a, CMPInt *b)
{
    CMPInt t;

    t.value = a->value;
    a->value = b->value;
    t.allocated = a->allocated;
    a->allocated = b->allocated;
    t.length = a->length;
    a->length = b->length;
    b->value = t.value;
    b->allocated = t.allocated;
    b->length = t.length;
    return 0;
}

/* Copies one big number into another, which grows if it must. Out: 0, or 0x100 (out of memory).
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int CMP_Move(CMPInt *src, CMPInt *dst)
{
    int len = src->length;
    if (dst->allocated < len) {
        int rc = CMP_reallocNoCopy(len, dst);
        if (rc != 0)
            return rc;
    }
    T_memcpy(dst->value, src->value, len * sizeof(unsigned long));
    dst->length = len;
    return 0;
}

/* Compares two big numbers. Out: 1 when the first is larger, -1 when smaller, 0 when equal.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int CMP_Compare(CMPInt *a, CMPInt *b)
{
    int len = a->length;
    int blen = b->length;
    unsigned long *av = a->value;
    unsigned long *bv = b->value;
    int i;

    if (len == blen) {
        i = len - 1;
        while (i >= 0 && av[i] == bv[i])
            i--;
        if (i < 0)
            return 0;
        if (av[i] > bv[i])
            return 1;
        return -1;
    }
    if (len > blen)
        return 1;
    return -1;
}

/* Adds two big numbers piece by piece, carrying as it goes; a carry out of the top makes the answer one piece longer.
   Out: 0, or 0x100 (out of memory).
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int CMP_Add(CMPInt *a, CMPInt *b, CMPInt *dst)
{
    int bigLen;
    unsigned long *bigV;
    int smallLen;
    unsigned long *smallV;
    unsigned long *out;
    unsigned long carry;
    int i;
    int rc;
    if (a->length >= b->length) {
        bigLen = a->length;
        smallLen = b->length;
        bigV = a->value;
        smallV = b->value;
    } else {
        bigLen = b->length;
        smallLen = a->length;
        bigV = b->value;
        smallV = a->value;
    }

    if (dst->allocated < bigLen) {
        rc = CMP_reallocNoCopy(bigLen + 1, dst);
        if (rc != 0)
            return rc;
    }

    out = dst->value;
    carry = 0;
    i = 0;
    while (i < smallLen) {
        unsigned long t = *smallV + *bigV;
        unsigned long s = t + carry;
        *out = s;
        if (t < *smallV || s < t)
            carry = 1;
        else
            carry = 0;
        i++;
        bigV++;
        smallV++;
        out++;
    }

    for (; i < bigLen; i++) {
        unsigned long v = *bigV + carry;
        *out = v;
        out++;
        carry = (v < *bigV);
        bigV++;
    }
    dst->length = i;

    if (carry == 0)
        return 0;

    i = i + 1;
    if (dst->allocated < i) {
        rc = CMP_realloc(i, dst);
        if (rc != 0)
            return rc;
    }
    dst->length = i;
    dst->value[bigLen] = 1;
    return 0;
}

/* Adds one 64-bit number to a big number in place, carrying upwards. Out: 0, or 0x100 (out of memory).
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int CMP_AddCMPWord(unsigned long word, CMPInt *x)
{
    unsigned long *v = x->value;
    int i, len;

    v[0] += word;
    if (v[0] >= word)
        return 0;

    len = x->length;
    for (i = 1; i < len; i++) {
        if (++v[i] != 0)
            return 0;
    }

    len = len + 1;
    if (x->allocated < len) {
        int rc = CMP_realloc(len + 1, x);
        if (rc != 0)
            return rc;
    }
    x->value[i] = 1;
    x->length = len;
    return 0;
}

/* Subtracts the second big number from the first, which must not be the smaller. Out: 0; 0x109 (below zero) when the
   answer would be negative.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int CMP_Subtract(CMPInt *a, CMPInt *b, CMPInt *dst)
{
    int alen = a->length;
    int blen = b->length;
    unsigned long *bv = b->value;
    unsigned long *av = a->value;
    unsigned long *out;
    unsigned long borrow;
    int i;
    int rc;

    if (alen < blen)
        return 0x109;

    if (dst->allocated < alen) {
        rc = CMP_reallocNoCopy(alen + 1, dst);
        if (rc != 0)
            return rc;
    }

    out = dst->value;
    out[0] = av[0] - bv[0];
    borrow = (av[0] < out[0]);

    for (i = 1; i < blen; i++) {
        out[i] = av[i] - bv[i];
        if (!borrow)
            borrow = (av[i] < out[i]);
        else {
            out[i]--;
            borrow = (av[i] <= out[i]);
        }
    }

    if (i == alen) {
        if (borrow)
            return 0x109;
        return CMP_RecomputeLength(alen - 1, dst);
    }

    if (!borrow) {
        T_memcpy(&out[i], &av[i], (alen - i) * sizeof(unsigned long));
        dst->length = alen;
    } else {
        int j;
        for (j = i; j < alen; j++) {
            out[j] = av[j] - borrow;
            borrow = (av[j] < out[j]);
        }
        if (borrow)
            return 0x109;
        for (;;) {
            if (dst->value[alen - 1] != 0)
                break;
            if (alen < 2)
                break;
            alen--;
        }
        dst->length = alen;
    }
    return 0;
}

/* Subtracts one 64-bit number from a big number in place, borrowing upwards. Out: 0; 0x109 (below zero) when the answer
   would be negative.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int CMP_SubtractCMPWord(unsigned long word, CMPInt *x)
{
    unsigned long *v = x->value;
    unsigned long w0 = v[0];

    if (w0 >= word) {
        v[0] = w0 - word;
        return 0;
    }

    {
        int top;
        int i;

        v[0] = w0 - word;

        top = x->length - 1;
        i = 1;

        if (top > 0) {
            unsigned long w1 = v[1] - 1;
            v[1] = w1;
            if (w1 == (unsigned long)-1) {
                unsigned long w;
                do {
                    i++;
                    if (top < i)
                        break;
                    w = v[i] - 1;
                    v[i] = w;
                } while (w == (unsigned long)-1);
            }
        }

        if (i < top)
            return 0;
        if (top < i)
            return 0x109;
        if (v[i] == 0)
            x->length--;
        return 0;
    }
}

/* Gives a big number's length in binary digits (bits); 1 for the value 0, and 0 for a number with no pieces at all.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int CMP_BitLengthOfCMPInt(CMPInt *x)
{
    unsigned long *w = x->value;
    int len;
    int idx;
    unsigned long msw;
    int bits;

    if (w != 0) {
        len = x->length;
        idx = len - 1;
        msw = w[idx] >> 1;
        bits = 1;
        while (msw != 0) {
            bits++;
            msw >>= 1;
        }
        return (idx << 6) + bits;
    }
    return 0;
}

/* Reads one binary digit (bit) of a big number; bits past its top read as 0. Out: 0.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int CMP_GetBit(int bitIndex, CMPInt *x, int *out)
{
    int wordIndex = bitIndex / 64;
    int bitOffset = bitIndex % 64;
    if (wordIndex < x->length) {
        *out = (x->value[wordIndex] >> bitOffset) & 1;
        return 0;
    }
    *out = 0;
    return 0;
}

/* Sets one binary digit (bit) of a big number to 0 and trims its length. Out: 0.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int CMP_ClearBit(int bitIndex, CMPInt *x)
{
    int bitOffset = bitIndex % 64;
    int wordIndex = bitIndex / 64;

    if (wordIndex >= x->length)
        return 0;
    x->value[wordIndex] &= ~(1UL << bitOffset);
    CMP_RecomputeLength(x->length - 1, x);
    return 0;
}

/* Sets one binary digit (bit) of a big number to 1, making it longer when the bit lies past its top. Out: 0, or 0x100
   (out of memory).
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int CMP_SetBit(int bitIndex, CMPInt *x)
{
    int wordIndex = bitIndex / 64;
    int bitOffset = bitIndex % 64;

    if (wordIndex < x->length) {
        x->value[wordIndex] |= (1UL << bitOffset);
        return 0;
    }

    if (x->allocated < wordIndex + 1) {
        int rc = CMP_realloc(wordIndex + 2, x);
        if (rc != 0)
            return rc;
    }

    T_memset(x->value + x->length, 0, (x->allocated - x->length) * sizeof(unsigned long));
    x->value[wordIndex] = 1UL << bitOffset;
    CMP_RecomputeLength(wordIndex, x);
    return 0;
}
