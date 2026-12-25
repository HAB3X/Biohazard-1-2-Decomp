// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > cmp_shl.c */
/* INSDNAS.BIN, File 2's DNAS installer: RSA's RCOM 1.1.0 crypto library, its big-number code (CMP): subtracting in
   place, subtracting with signs, moving a number up or down by pieces or bits (multiplying or dividing by a power of
   2), length and odd or even tests. The DNAS check (Sony's disc and network check, run before File 2 goes online)
   uses these inside the RSA sums; the player sees only the check's progress. Names are RSA's, from the RCOM 1.1.0
   source in open-bn (the published source of Sony's BB Navigator). Words such as big number, piece and error code
   are explained in libraries/README.md. The CMP error numbers here: 0x100 (256) out of memory; 0x109 (265) an answer
   below 0.
   Built into the game: CMP_SubtractSigned, CMP_ShiftLeftByCMPWords, CMP_ShiftLeftByBits and
   CMP_ShiftRight1BitNotInPlace. The others are not (each says why).
   Games: File 2 only.
   Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/cmp_shl.c

#include "rcom/cmp.h"
#include "rcom/bsafe.h"

/* Subtracts the first big number from the second, in place. Out: 0, or 0x109 when the answer would be below 0.
   Not built into the game: the skip list holds this copy back (its bytes differ from the game's).
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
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

    /* Subtract piece by piece; a piece that goes below 0 borrows 1 from the pieces above, until one does not wrap
       round. */
    for (i = 0; i < alen; i++) {
        borrow = bv[i];
        bv[i] = borrow - av[i];
        borrow = (borrow < bv[i]);
        /* A borrow left over: the answer is below 0. Otherwise trim zero pieces off the top. */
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

/* Subtracts two big numbers that each come with a separate sign (1 or -1), giving the size of the answer and its
   sign. Out: 0, or an error. Runs during the DNAS check, inside the private-key power sum.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int CMP_SubtractSigned(CMPInt *a, int signA, CMPInt *b, int signB, CMPInt *dst, int *sign_out)
{
    int cmp = CMP_Compare(a, b);

    /* a at least as large: the sign is a's; same signs subtract the sizes, different signs add them. */
    if (cmp >= 0) {
        *sign_out = signA;
        if (signA == signB)
            return CMP_Subtract(a, b, dst);
        return CMP_Add(a, b, dst);
    }

    /* b larger: the sign is the opposite of b's; same signs subtract a from b, different signs add. */
    *sign_out = -signB;
    if (signA == signB)
        return CMP_Subtract(b, a, dst);
    return CMP_Add(a, b, dst);
}

/* Moves a big number up by whole pieces (multiplying it by 2 to the power 64 for each piece), in place. Out: 0, or
   0x100 when memory runs out. Runs during the DNAS check, inside long division and Montgomery form.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int CMP_ShiftLeftByCMPWords(int n, CMPInt *x)
{
    int oldlen;
    int newlen;

    if (n <= 0)
        return 0;

    oldlen = x->length;
    newlen = oldlen + n;
    /* Not enough room: copy the number aside, take larger memory, put zeros in the low pieces and the number above
       them. */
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
    /* Enough room: move the pieces up in place and fill the low pieces with zeros. */
    T_memmove((unsigned char *)x->value + n * sizeof(unsigned long), x->value, oldlen * sizeof(unsigned long));
    T_memset(x->value, 0, n * sizeof(unsigned long));
    while (x->value[newlen - 1] == 0 && newlen >= 2)
        newlen--;
    x->length = newlen;
    return 0;
}

/* Moves a big number up by a number of bits (multiplying it by 2 to that power), in place, growing by a piece when
   the top carries out. Out: 0, or 0x100 when memory runs out. Runs during the DNAS check, inside long division.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int CMP_ShiftLeftByBits(int bits, CMPInt *x)
{
    int invShift;
    int i;
    unsigned long carry;
    unsigned long *v;

    if (bits <= 0)
        return 0;

    /* Whole pieces first. */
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
    /* The bits that leave the top piece go into a new top piece. */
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
    /* Move each piece up, from the top down, taking in the bits that leave the piece below. */
    v[i] = v[i] << bits;
    while (i-- > 0) {
        v[i + 1] |= v[i] >> invShift;
        v[i] = v[i] << bits;
    }
    return 0;
}

/* Moves a big number down by whole pieces, in place (the lowest pieces are lost); nothing left becomes the value 0.
   Out: 0.
   Not built into the game: INSDNAS uses its own copy, func_006C1B08, in func_00BF2048_f2.c (this one's bytes
   differ).
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Moves a big number down by a number of bits, in place (dividing by 2 to that power, the remainder lost). It cannot
   fail: the answer is always 0.
   Not built into the game: INSDNAS uses its own copy in rcom_extra_nsa_f2.c.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int CMP_ShiftRightByBits(int bits, CMPInt *x)
{
    int remBits;
    int invShift;
    int top;
    unsigned long *p;

    if (bits <= 0)
        return 0;

    /* Whole pieces first. */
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

    /* Move each piece down, from the bottom up, taking in the bits that leave the piece above. */
    if (top > 0) {
        unsigned long *q = p;
        int n = top;
        do {
            n--;
            q[0] = (q[0] >> remBits) | (q[1] << invShift);
            q++;
        } while (n != 0);
    }

    /* The top piece last; a top piece now 0 makes the number one piece shorter. */
    p[top] >>= remBits;
    if (p[top] == 0) {
        if (top != 0)
            x->length--;
    }
    return 0;
}

/* Sets a big number's length by trimming zero pieces from a given place downwards, keeping at least one. Out: 0.
   Not built into the game: INSDNAS uses its own copy, func_006C1C58, in func_00BF2198_f2.c (this one's bytes
   differ).
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int CMP_RecomputeLength(int hi, CMPInt *x)
{
    unsigned long *value = x->value;

    while (value[hi] == 0 && hi > 0)
        hi--;
    x->length = hi + 1;
    return 0;
}

/* Counts the zero bits above the highest one bit of a big number's top piece; long division uses it to line the
   divisor up. A top piece of 0 gives 32 (0x20). Out: 0.
   Not built into the game: INSDNAS has no function tied to this name yet. This copy is open-bn's, written for 32-bit
   pieces (it counts down from bit 31, 0x80000000); the game's pieces are 64 bits.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Halves a big number in place (the remainder is lost). Out: 0.
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Halves a big number into another (the remainder is lost). Out: 0, or 0x100 when memory runs out. Runs during the
   DNAS check, inside the RSA sums.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Says whether a big number is even, from its lowest bit. Out: 1 when it is.
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int CMP_IsCMPEven(CMPInt *x)
{
    return (x->value[0] ^ 1) & 1;
}

/* Says whether a big number is odd, from its lowest bit. Out: 1 when it is.
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int CMP_IsCMPOdd(CMPInt *x)
{
    return x->value[0] & 1;
}
