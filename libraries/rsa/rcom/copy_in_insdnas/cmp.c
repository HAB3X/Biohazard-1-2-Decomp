// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > cmp.c */
/* INSDNAS.BIN, File 2's DNAS installer: RSA's RCOM 1.1.0 crypto library, its big-number code (CMP), the basic sums:
   swap, copy, compare, add and subtract (also of one piece), length in bits, and reading or changing one bit. A big
   number is kept as a row of pieces, lowest first, with its length (pieces in use) and its room (pieces of memory);
   in the game each piece is 64 bits (8 bytes). The DNAS check (Sony's disc and network check, run before File 2 goes
   online) uses these sums for RSA keys and signatures; the player sees only the check's progress. Names are RSA's,
   from the RCOM 1.1.0 source in open-bn (the published source of Sony's BB Navigator). Words such as big number,
   piece and error code are explained in libraries/README.md. The CMP error numbers here: 0x109 (265) the answer
   would be below 0.
   Built into the game: CMP_SwapContents, CMP_Move, CMP_Compare, CMP_AddCMPWord, CMP_BitLengthOfCMPInt and
   CMP_SetBit. The others are not (each says why).
   Games: File 2 only.
   Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/cmp.c
/* This overlay's C already defines these under their address names. */
#define CMP_RecomputeLength func_006C1C58

#include "rcom/cmp.h"
#include "rcom/bsafe.h"

/* Swaps two big numbers by swapping their three values (room, length, and where the pieces are kept); the pieces'
   memory changes hands and nothing is copied. Out: 0. Runs during the DNAS check, inside the RSA sums.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Copies one big number into another, which grows if it must. Out: 0, or 0x100 when memory runs out. Runs during the
   DNAS check, inside the RSA sums.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Compares two big numbers. Out: 1 when the first is larger, -1 when smaller, 0 when equal. Runs during the DNAS
   check, inside the RSA sums. It expects trimmed numbers (no zero pieces at the top), as every sum here leaves them.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int CMP_Compare(CMPInt *a, CMPInt *b)
{
    int len = a->length;
    int blen = b->length;
    unsigned long *av = a->value;
    unsigned long *bv = b->value;
    int i;

    /* Same length: compare from the top piece down; the first piece that differs decides. */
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
    /* Different lengths: the longer number is the larger. */
    if (len > blen)
        return 1;
    return -1;
}

/* Adds two big numbers piece by piece, carrying as it goes; a carry out of the top makes the answer one piece
   longer. Out: 0, or 0x100 when memory runs out.
   Not built into the game: INSDNAS uses its own copy in rcom_extra_r8d_f2.c (this one's bytes differ).
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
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
    /* Take the longer number as the big one and the other as the small one. */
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

    /* Make room for the answer: the longer length plus one piece for a carry. */
    if (dst->allocated < bigLen) {
        rc = CMP_reallocNoCopy(bigLen + 1, dst);
        if (rc != 0)
            return rc;
    }

    out = dst->value;
    carry = 0;
    i = 0;
    /* Add the pieces the two share; a sum smaller than what went in shows a carry into the next piece. */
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

    /* Carry on through the rest of the longer number. */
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

    /* A carry out of the top: the answer gets one more piece, worth 1. */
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

/* Adds one 64-bit number to a big number in place, carrying upwards. Out: 0, or 0x100 when memory runs out. Runs
   during the DNAS check, inside the RSA sums.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int CMP_AddCMPWord(unsigned long word, CMPInt *x)
{
    unsigned long *v = x->value;
    int i, len;

    /* Add to the lowest piece; no wrap-around: done. */
    v[0] += word;
    if (v[0] >= word)
        return 0;

    len = x->length;
    /* Carry 1 up the pieces until one does not wrap round to 0. */
    for (i = 1; i < len; i++) {
        if (++v[i] != 0)
            return 0;
    }

    /* Carried past the top: add a piece worth 1. */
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

/* Subtracts the second big number from the first, which must not be the smaller. Out: 0, 0x109 when the answer would
   be below 0, or 0x100 when memory runs out.
   Not built into the game: the skip list holds this copy back (its bytes differ from the game's).
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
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

    /* A shorter first number is the smaller: the answer would be below 0. */
    if (alen < blen)
        return 0x109;

    if (dst->allocated < alen) {
        rc = CMP_reallocNoCopy(alen + 1, dst);
        if (rc != 0)
            return rc;
    }

    /* Subtract the pieces the two share, borrowing 1 from the next piece when a piece goes below 0. */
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

    /* Same length: a borrow left over is an answer below 0; otherwise trim zero pieces off the top. */
    if (i == alen) {
        if (borrow)
            return 0x109;
        return CMP_RecomputeLength(alen - 1, dst);
    }

    /* Copy the rest of the first number across, taking a borrow out of it where one is left. */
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

/* Subtracts one 64-bit number from a big number in place, borrowing upwards. Out: 0; 0x109 when the answer would be
   below 0.
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int CMP_SubtractCMPWord(unsigned long word, CMPInt *x)
{
    unsigned long *v = x->value;
    unsigned long w0 = v[0];

    /* The lowest piece is large enough: no borrow. */
    if (w0 >= word) {
        v[0] = w0 - word;
        return 0;
    }

    {
        int top;
        int i;

        v[0] = w0 - word;

        /* Otherwise take 1 from each piece above, until one does not wrap round from 0 to all ones. */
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

        /* The borrow stopped below the top piece: done. Past the top, the answer is below 0. At the top piece, a top
           piece now 0 makes the number one piece shorter. */
        if (i < top)
            return 0;
        if (top < i)
            return 0x109;
        if (v[i] == 0)
            x->length--;
        return 0;
    }
}

/* Gives a big number's length in bits: 64 for each piece below the top one, plus the bits the top piece uses. The
   value 0 counts as 1 bit; a number with no memory for its pieces gives 0. Runs during the DNAS check, when it sizes
   a key or a power.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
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
        /* idx << 6 is idx times 64: the bits of the pieces below the top one. */
        return (idx << 6) + bits;
    }
    return 0;
}

/* Reads one bit of a big number (bit 0 is the lowest); bits past its top read as 0. Out: 0, the bit in *out.
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Clears one bit of a big number and trims any zero pieces off its top. Out: 0.
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Sets one bit of a big number, making it longer when the bit lies past its top. Out: 0, or 0x100 when memory runs
   out.
   Runs during the DNAS check, inside the RSA sums.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int CMP_SetBit(int bitIndex, CMPInt *x)
{
    int wordIndex = bitIndex / 64;
    int bitOffset = bitIndex % 64;

    /* The bit is inside the number: just set it. */
    if (wordIndex < x->length) {
        x->value[wordIndex] |= (1UL << bitOffset);
        return 0;
    }

    if (x->allocated < wordIndex + 1) {
        int rc = CMP_realloc(wordIndex + 2, x);
        if (rc != 0)
            return rc;
    }

    /* Past the top: clear the new pieces to 0, set the bit, and make the number long enough to hold it. */
    T_memset(x->value + x->length, 0, (x->allocated - x->length) * sizeof(unsigned long));
    x->value[wordIndex] = 1UL << bitOffset;
    CMP_RecomputeLength(wordIndex, x);
    return 0;
}
