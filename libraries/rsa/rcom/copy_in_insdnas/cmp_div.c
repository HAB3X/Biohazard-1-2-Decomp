// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > cmp_div.c */
/* INSDNAS.BIN, File 2's DNAS installer: RSA's RCOM 1.1.0 crypto library, its big-number code (CMP): multiplying,
   dividing, remainders, and the greatest common divisor (the largest number that divides two numbers exactly). The
   DNAS check (Sony's disc and network check, run before File 2 goes online) uses these inside the RSA sums; the
   player sees only the check's progress. Names are RSA's, from the RCOM 1.1.0 source in open-bn (the published
   source of Sony's BB Navigator). Words such as big number, piece and error code are explained in
   libraries/README.md. The CMP error numbers here: 0x100 (256) out of memory; 0x106 (262) division by 0; 0x107 (263)
   remainder of a division by 0; 0x109 (265) an answer below 0; 0x10A (266) both numbers are 0.

   Which of these the game builds, from the File 2 link (the game's INSDNAS function list and the skip list): built
   from this file: CMP_Multiply, CMP_AppendWord, CMP_UpdateCoefficients and CMP_AbsDifference. The game has
   CMP_ModularReduce and CMP_ComputeGCD too, but this copy's bytes differ (the skip list holds it back); its own
   CMP_ComputeGCD is in rcom_extra_plain_f2.c and its own CMP_EstimateMSWQuotient in rcom_extra_nsa_f2.c. The rest
   (CMP_Divide, CMP_DivideTwoWordsByWord, CMP_DivOneAndHalfWordsByWord, CMP_CMPWordModularReduce,
   CMP_FullCMPWordModReduce, CMP_ComputeExtendedGCD) have no function tied to their names in the game yet. Those
   division steps are open-bn's copy, written for 32-bit pieces (top bit 31, half pieces of 16 bits); the game's
   pieces are 64 bits, so its own versions differ. Each function's opening says which case it is.

   Games: File 2 only.
   Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/cmp_div.c

#include "rcom/cmp.h"
#include "rcom/bsafe.h"

/* Multiplies two big numbers the schoolbook way: for each piece of the first number, one pass over the second
   number, adding the products into the answer one place further along; then zero pieces are trimmed off the top.
   Out: 0, or 0x100 when memory runs out. Runs during the DNAS check, inside the RSA sums.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int CMP_Multiply(CMPInt *a, CMPInt *b, CMPInt *dst)
{
    int blen = b->length;
    int alen = a->length;
    int total = blen + alen;
    unsigned long *dv;
    int i;

    /* Make room for the answer (the two lengths added) and clear it to 0. */
    if (dst->allocated < total) {
        int rc = CMP_reallocNoCopy(total, dst);
        if (rc != 0)
            return rc;
    }
    dv = dst->value;
    T_memset(dv, 0, total * sizeof(unsigned long));

    /* One pass for each piece of the first number, added in at its place. */
    for (i = 0; i < alen; i++)
        CMP_VectorMultiply(a->value[i], b, 0, blen, dst, i);

    /* Trim zero pieces off the top, keeping at least one. */
    while (total > 0) {
        total--;
        if (dv[total] != 0)
            break;
    }
    total++;
    dst->length = total;
    return 0;
}

/* Divides one big number by another by long division, giving both the quotient (how many times it goes) and the
   remainder. Out: 0, 0x106 for a division by 0, or 0x100 when memory runs out.
   Not built into the game: INSDNAS has no function tied to this name yet; this is open-bn's 32-bit copy (see the top
   of the file).
   Name: RSA's, from the RCOM source in open-bn.

   Step map: 1 a number smaller than the divisor is its own remainder; 2 shift both up until the divisor's top bit is
   set (long division guesses better that way); 3 start the remainder with the top pieces; 4 for each piece below,
   bring it down and guess the next quotient piece, correcting the guess down while it is too large; 5 shift the
   remainder back down and make a last correction.

   Games: File 2 only.
   Versions: Japanese. */
int CMP_Divide(CMPInt *x, CMPInt *modulus, CMPInt *quot, CMPInt *rem)
{
    CMPInt A;
    CMPInt B;
    int shift;
    int xlen;
    int mlen;
    int i;
    int rc;

    CMP_Constructor(&A);
    CMP_Constructor(&B);

    do {
        if (quot->allocated <= 0) {
            if ((rc = CMP_reallocNoCopy(2, quot)) != 0)
                break;
        }
        /* Step 1: the quotient starts at 0; a number smaller than the divisor is its own remainder. */
        quot->value[0] = 0;
        quot->length = 1;
        if (CMP_Compare(x, modulus) < 0) {
            rc = CMP_Move(x, rem);
            break;
        }
        /* Step 2: count the zero bits above the divisor's top bit. 32 (the whole 32-bit top piece is zero) is a
           divisor of 0. */
        if ((rc = CMP_GetOffsetOfMSB(modulus, &shift)) != 0)
            break;
        if (shift == 32) {
            rc = 0x106;
            break;
        }
        if (shift > 0) {
            if ((rc = CMP_ShiftLeftByBits(shift, modulus)) != 0)
                break;
            if ((rc = CMP_ShiftLeftByBits(shift, x)) != 0)
                break;
        }
        /* Step 3: the remainder starts as the number's top pieces, as many as the divisor has. */
        xlen = x->length;
        mlen = modulus->length;
        if ((rc = CMP_Move(x, rem)) != 0)
            break;
        if (mlen < xlen) {
            rc = CMP_ShiftRightByCMPWords(xlen - mlen, rem);
        } else {
            quot->value[0] = 1;
            quot->length = 1;
            rc = CMP_SubtractInPlace(modulus, rem);
        }
        if (rc != 0)
            break;
        if ((rc = CMP_reallocNoCopy(xlen, &B)) != 0)
            break;
        if ((rc = CMP_reallocNoCopy(2, &A)) != 0)
            break;
        /* Step 4: one round for each piece below those. */
        i = xlen - mlen - 1;
        while (i >= 0) {
            if (CMP_Compare(rem, modulus) >= 0) {
                if ((rc = CMP_SubtractInPlace(modulus, rem)) != 0)
                    break;
                if ((rc = CMP_AddCMPWord(1, quot)) != 0)
                    break;
            }
            /* Bring the next piece down into the remainder and move the quotient up one piece. */
            if ((rc = CMP_AppendWord(x->value[i], rem)) != 0)
                break;
            if ((rc = CMP_ShiftLeftByCMPWords(1, quot)) != 0)
                break;
            if (mlen < rem->length) {
                /* Guess the next quotient piece (A) and A times the divisor (B); while B is too large, take 1 off
                   the guess. */
                if ((rc = CMP_EstimateMSWQuotient(rem, modulus, &A, &B)) != 0)
                    break;
                while (CMP_Compare(&B, rem) > 0) {
                    if ((rc = CMP_SubtractCMPWord(1, &A)) != 0)
                        break;
                    if ((rc = CMP_SubtractInPlace(modulus, &B)) != 0)
                        break;
                }
                if (rc != 0)
                    break;
                if ((rc = CMP_AddCMPWord(A.value[0], quot)) != 0)
                    break;
                if ((rc = CMP_SubtractInPlace(&B, rem)) != 0)
                    break;
            }
            i--;
        }
        if (rc != 0)
            break;
        /* Step 5: shift the remainder, the number and the divisor back down, then take the divisor off once more if
           the remainder still holds it. */
        if (shift > 0) {
            CMP_ShiftRightByBits(shift, rem);
            CMP_ShiftRightByBits(shift, x);
            CMP_ShiftRightByBits(shift, modulus);
        }
        if (CMP_Compare(rem, modulus) < 0)
            break;
        if ((rc = CMP_SubtractInPlace(modulus, rem)) != 0)
            break;
        rc = CMP_AddCMPWord(1, quot);
    } while (0);

    CMP_Destructor(&A);
    CMP_Destructor(&B);
    return rc;
}

/* Works out the remainder of one big number divided by another, by long division with the quotient thrown away. The
   power sum needs this after every multiplication. Out: 0, 0x107 for a divisor of 0, or 0x100 when memory runs out.
   Not built into the game: the game has its own CMP_ModularReduce, and this copy's bytes differ (the skip list holds
   it back); this is open-bn's 32-bit copy (see the top of the file).
   Name: RSA's, from the RCOM source in open-bn.

   Its steps are those of CMP_Divide (above) without the quotient.

   Games: File 2 only.
   Versions: Japanese. */
int CMP_ModularReduce(CMPInt *x, CMPInt *modulus, CMPInt *out)
{
    CMPInt q;
    CMPInt prod;
    int shift;
    int xlen;
    int mlen;
    int i;
    int rc;

    CMP_Constructor(&q);
    CMP_Constructor(&prod);

    do {
        if (CMP_Compare(x, modulus) < 0) {
            rc = CMP_Move(x, out);
            break;
        }
        /* Count the zero bits above the divisor's top bit; 32 (the whole 32-bit top piece is zero) is a divisor of
           0. */
        if ((rc = CMP_GetOffsetOfMSB(modulus, &shift)) != 0)
            break;
        if (shift == 32) {
            rc = 0x107;
            break;
        }
        if (shift > 0) {
            if ((rc = CMP_ShiftLeftByBits(shift, modulus)) != 0)
                break;
            if ((rc = CMP_ShiftLeftByBits(shift, x)) != 0)
                break;
        }
        xlen = x->length;
        mlen = modulus->length;
        if ((rc = CMP_Move(x, out)) != 0)
            break;
        if (mlen < xlen)
            rc = CMP_ShiftRightByCMPWords(xlen - mlen, out);
        else
            rc = CMP_SubtractInPlace(modulus, out);
        if (rc != 0)
            break;
        if ((rc = CMP_reallocNoCopy(xlen, &prod)) != 0)
            break;
        if ((rc = CMP_reallocNoCopy(2, &q)) != 0)
            break;
        /* One round for each piece below the top ones: bring the next piece down, guess how many divisors to take
           off, take them off. */
        i = xlen - mlen - 1;
        while (i >= 0) {
            if (CMP_Compare(out, modulus) >= 0) {
                if ((rc = CMP_SubtractInPlace(modulus, out)) != 0)
                    break;
            }
            if ((rc = CMP_AppendWord(x->value[i], out)) != 0)
                break;
            if (mlen < out->length) {
                if ((rc = CMP_EstimateMSWQuotient(out, modulus, &q, &prod)) != 0)
                    break;
                while (CMP_Compare(&prod, out) > 0) {
                    if ((rc = CMP_SubtractInPlace(modulus, &prod)) != 0)
                        break;
                }
                if (rc != 0)
                    break;
                if ((rc = CMP_SubtractInPlace(&prod, out)) != 0)
                    break;
            }
            i--;
        }
        if (rc != 0)
            break;
        if (shift > 0) {
            CMP_ShiftRightByBits(shift, out);
            CMP_ShiftRightByBits(shift, x);
            CMP_ShiftRightByBits(shift, modulus);
        }
        if (CMP_Compare(out, modulus) < 0)
            break;
        rc = CMP_SubtractInPlace(modulus, out);
    } while (0);

    CMP_Destructor(&q);
    CMP_Destructor(&prod);
    return rc;
}

/* Puts a new lowest piece under a big number: the other pieces move up one place (the number is multiplied by 2 to
   the power 64, one piece's worth) and the new piece is added. When the top piece is 0 (the number is 0), the number
   becomes the new piece alone. Out: 0, or 0x100 when memory runs out. Runs during the DNAS check, inside long
   division.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int CMP_AppendWord(unsigned long word, CMPInt *x)
{
    int len = x->length;
    unsigned int bytes = len * sizeof(unsigned long);

    unsigned long *top = x->value + len;

    if (top[-1] != 0) {
        if (x->allocated < len + 1) {
            int rc = CMP_realloc(len + 2, x);
            if (rc != 0)
                return rc;
        }
        T_memmove(x->value + 1, x->value, bytes);
        x->value[0] = word;
        x->length++;
        return 0;
    }
    x->value[0] = word;
    x->length = 1;
    return 0;
}

/* Makes one guess at the next piece of a long division's quotient, from the top pieces of the remainder and the
   divisor, and gives the guess times the divisor for the caller to check and subtract. The guess may be too large by
   a little; never too small. Out: 0, or 0x100 when memory runs out.
   Not built into the game: INSDNAS uses its own copy in rcom_extra_nsa_f2.c; this is open-bn's 32-bit copy.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int CMP_EstimateMSWQuotient(CMPInt *rem, CMPInt *modulus, CMPInt *q, CMPInt *prod)
{
    CMPInt topRem;
    CMPInt topMod;
    unsigned long quotWord;
    unsigned long remWord;
    int mlen;
    int rlen;
    int n;
    int m;
    unsigned long dv;
    unsigned long hi;
    unsigned long lo;
    int rc;

    CMP_Constructor(&topRem);
    CMP_Constructor(&topMod);

    do {
        mlen = modulus->length;
        rlen = rem->length;
        /* A remainder no longer than the divisor: the guess is 0. */
        if (mlen >= rlen) {
            if (prod->allocated <= 0) {
                if ((rc = CMP_reallocNoCopy(2, prod)) != 0)
                    break;
            }
            prod->value[0] = 0;
            prod->length = 1;
            if (q->allocated <= 0) {
                if ((rc = CMP_reallocNoCopy(2, q)) != 0)
                    break;
            }
            q->value[0] = 0;
            q->length = 1;
            rc = 0;
            break;
        }
        if ((rc = CMP_Move(rem, &topRem)) != 0)
            break;
        if ((rc = CMP_Move(modulus, &topMod)) != 0)
            break;
        /* Keep only the remainder's top three pieces (all of them when it has fewer) and the divisor's top two. */
        n = rlen - 3;
        if (n < 0)
            n = 0;
        CMP_ShiftRightByCMPWords(n, &topRem);
        m = mlen - 2;
        if (m < 0)
            m = 0;
        CMP_ShiftRightByCMPWords(m, &topMod);
        /* Guess: the remainder's top two pieces divided by the divisor's top piece; then multiply the divisor by the
           guess. */
        dv = topMod.value[topMod.length - 1];
        hi = topRem.value[topRem.length - 1];
        lo = topRem.value[topRem.length - 2];
        CMP_DivideTwoWordsByWord(dv, hi, lo, &quotWord, &remWord);
        q->value[0] = quotWord;
        q->length = 1;
        CMP_Multiply(q, modulus, prod);
    } while (0);

    CMP_Destructor(&topRem);
    CMP_Destructor(&topMod);
    return rc;
}

/* Divides a two-piece number (hi, lo) by one piece, in two half-piece steps, giving quotient and remainder. When the
   top piece is not smaller than the divisor the quotient would not fit in one piece, so it gives 0xFFFFFFFF (all
   ones in a 32-bit piece) and remainder 0.
   Not built into the game: INSDNAS has no function tied to this name yet; this is open-bn's 32-bit copy (see the top
   of the file).
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
void CMP_DivideTwoWordsByWord(unsigned long divisor, unsigned long hi,
                              unsigned long lo, unsigned long *quot,
                              unsigned long *rem)
{
    unsigned long q1, r1;
    unsigned long q0, r0;

    /* The top 16-bit half of the quotient first, then the bottom half from what is left. */
    if (hi < divisor) {
        CMP_DivOneAndHalfWordsByWord(divisor, hi, lo, &q1, &r1);
        CMP_DivOneAndHalfWordsByWord(divisor, r1, lo << 16, &q0, &r0);
        *quot = (q1 << 16) + q0;
        *rem = r0;
    } else {
        *quot = 0xffffffff;
        *rem = 0;
    }
}

/* One half-piece step of the two-piece division, with 16-bit halves of 32-bit pieces: it guesses the quotient from
   the top halves, works out guess times divisor in halves, and takes 1 off the guess while that is too large. Out
   (through the last two values): the quotient and the remainder.
   Not built into the game: INSDNAS has no function tied to this name yet; this is open-bn's 32-bit copy (see the top
   of the file).
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
void CMP_DivOneAndHalfWordsByWord(unsigned long divisor, unsigned long hi,
                                  unsigned long lo, unsigned long *quot,
                                  unsigned long *rem)
{
    /* Split the numbers into 16-bit halves; target is the 32 bits being divided. */
    unsigned long dhi = divisor >> 16;
    unsigned long hh = hi >> 16;
    unsigned long target = (hi << 16) | (lo >> 16);
    unsigned long q = hi / dhi;
    unsigned long qlo = q & 0xffff;
    unsigned long qhi = q >> 16;
    unsigned long dlo = divisor & 0xffff;
    unsigned long p_lohi = qlo * dhi;
    unsigned long p_hihi = qhi * dhi;
    unsigned long p_hilo = dlo * qhi;
    unsigned long mid = p_hilo + p_lohi;
    unsigned long prodHi, prodLo, midLow, r;

    /* Add the four half-products into a two-piece product (prodHi, prodLo), carrying between them. */
    prodHi = p_hihi;
    if (mid < p_lohi)
        prodHi += 0x10000;
    prodHi += mid >> 16;
    midLow = mid << 16;
    prodLo = qlo * dlo + midLow;
    if (prodLo < midLow)
        prodHi++;

    /* The guess is too large while the product passes the target: take 1 off the guess and the divisor off the
       product. */
    while (prodHi > hh || (prodHi == hh && prodLo > target)) {
        q--;
        if (prodLo >= divisor) {
            prodLo -= divisor;
        } else {
            prodLo = ~(divisor - prodLo) + 1;
            prodHi--;
        }
    }

    /* The remainder is the target less the product. */
    if (prodLo <= target)
        r = target - prodLo;
    else
        r = ~(prodLo - target) + 1;
    *rem = r;
    *quot = q;
}

/* Works out the remainder of a big number divided by one small number (16 bits or less), working down from the top
   piece in 16-bit halves so nothing overflows. Larger divisors go to CMP_FullCMPWordModReduce. Out: 0, or 0x107 for
   a divisor of 0. The "16 bits or less" test looks only at bits 16 to 31, right for 32-bit pieces.
   Not built into the game: INSDNAS has no function tied to this name yet; this is open-bn's 32-bit copy (see the top
   of the file).
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int CMP_CMPWordModularReduce(CMPInt *x, unsigned long word, unsigned long *out)
{
    unsigned long R;
    unsigned long w;
    unsigned long hi;
    unsigned long lo;
    int i;

    if (word == 0)
        return 0x107;

    if ((word & 0xffff0000) != 0)
        return CMP_FullCMPWordModReduce(x, word, out);

    /* R is 65,536 (one 16-bit half's worth) less whole divisors: moving up one half multiplies the remainder by R. */
    R = 0x10000 % word;

    /* Start with the top piece's two halves. */
    w = x->value[x->length - 1];
    hi = (w & 0xffff0000) >> 16;
    lo = w & 0xffff;
    *out = hi % word;
    *out = *out * R + lo;
    *out = *out % word;

    /* Then for each lower piece: move up a half and add the top half, take the remainder; the same for the bottom
       half. */
    for (i = x->length - 2; i >= 0; i--) {
        w = x->value[i];
        hi = (w & 0xffff0000) >> 16;
        lo = w & 0xffff;
        *out = *out * R + hi;
        *out = *out % word;
        *out = *out * R + lo;
        *out = *out % word;
    }
    return 0;
}

/* Works out the remainder of a big number divided by one piece, using big-number sums so nothing overflows. Out: 0,
   or 0x100 when memory runs out.
   Not built into the game: INSDNAS has no function tied to this name yet; this is open-bn's 32-bit copy (see the top
   of the file).
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int CMP_FullCMPWordModReduce(CMPInt *x, unsigned long word, unsigned long *out)
{
    CMPInt A;
    CMPInt B;
    CMPInt C;
    CMPInt D;
    unsigned long R;
    int i;
    int rc;

    CMP_Constructor(&A);
    CMP_Constructor(&B);
    CMP_Constructor(&C);
    CMP_Constructor(&D);

    /* R is one piece's worth (2 to the power of the piece's bits) less whole divisors: moving up one piece
       multiplies the remainder by R. */
    R = -word;
    if (R >= word)
        R = R % word;

    do {
        if ((rc = CMP_reallocNoCopy(1, &A)) != 0)
            break;
        A.value[0] = word;
        A.length = 1;
        if ((rc = CMP_reallocNoCopy(1, &B)) != 0)
            break;
        B.value[0] = R;
        B.length = 1;
        if ((rc = CMP_reallocNoCopy(2, &D)) != 0)
            break;
        /* Start with the remainder of the top piece. */
        D.value[0] = x->value[x->length - 1];
        D.length = 1;
        if ((rc = CMP_ModularReduce(&D, &A, &C)) != 0)
            break;
        /* For each lower piece: remainder times R, plus the piece, and take the remainder again. */
        i = x->length - 2;
        while (i >= 0
               && (rc = CMP_Multiply(&B, &C, &D)) == 0
               && (rc = CMP_AddCMPWord(x->value[i], &D)) == 0) {
            if ((rc = CMP_ModularReduce(&D, &A, &C)) != 0)
                break;
            i--;
        }
    } while (0);

    if (rc == 0)
        *out = C.value[0];
    CMP_Destructor(&A);
    CMP_Destructor(&B);
    CMP_Destructor(&C);
    CMP_Destructor(&D);
    return rc;
}

/* Finds the greatest common divisor of two big numbers (the largest number that divides both exactly), by Euclid's
   method: keep replacing the larger by its remainder on division by the smaller, until a remainder is 0. Out: 0,
   0x10A when both numbers are 0, or 0x100 when memory runs out.
   Not built into the game: INSDNAS uses its own copy in rcom_extra_plain_f2.c (this one's bytes differ).
   Name: RSA's, from the RCOM source in open-bn.

   The three working numbers (A, B and the answer) take turns; state says which holds the last remainder that was not
   0 when the loop stops: 0 the answer already; 1 A; 2 B; 3 the loop never ran (the smaller number was 0: the answer
   is the larger one, unless it is 0 too).

   Games: File 2 only.
   Versions: Japanese. */
int CMP_ComputeGCD(CMPInt *a, CMPInt *b, CMPInt *out)
{
    CMPInt A;
    CMPInt B;
    int state;
    int rc;

    CMP_Constructor(&A);
    CMP_Constructor(&B);

    do {
        if (CMP_Compare(a, b) >= 0) {
            if ((rc = CMP_Move(a, &A)) != 0)
                break;
            if ((rc = CMP_Move(b, out)) != 0)
                break;
        } else {
            if ((rc = CMP_Move(b, &A)) != 0)
                break;
            if ((rc = CMP_Move(a, out)) != 0)
                break;
        }
        /* Euclid's rounds, three remainders a round, so the numbers need not be copied around. */
        state = 3;
        while (out->value[out->length - 1] != 0) {
            if ((rc = CMP_ModularReduce(&A, out, &B)) != 0)
                break;
            state = 0;
            if (B.value[B.length - 1] == 0)
                break;
            if ((rc = CMP_ModularReduce(out, &B, &A)) != 0)
                break;
            state = 2;
            if (A.value[A.length - 1] == 0)
                break;
            if ((rc = CMP_ModularReduce(&B, &A, out)) != 0)
                break;
            state = 1;
        }
        if (rc != 0)
            break;
        /* Move the last remainder that was not 0 into the answer. */
        switch (state) {
        case 1:
            rc = CMP_Move(&A, out);
            break;
        case 2:
            rc = CMP_Move(&B, out);
            break;
        case 3:
            if (A.value[A.length - 1] != 0)
                rc = CMP_Move(&A, out);
            else
                rc = 0x10A;
            break;
        }
    } while (0);

    CMP_Destructor(&A);
    CMP_Destructor(&B);
    return rc;
}

/* Euclid's method with two extra numbers (u and v, the coefficients) that say how to build the common divisor from
   the two inputs: the divisor is u times one input less v times the other. Finding an inverse needs them (the number
   that, multiplied by a, leaves 1 after dividing by the modulus). Out: 0, 0x10A when both are 0, or 0x100 when
   memory runs out.
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.

   Step map: 1 put the larger number first (noswap notes whether they were already so); 2 a second number of 0: the
   divisor is the first, v = 1; 3 one division; a remainder of 0: the divisor is the smaller number; 4 Euclid's
   rounds, three a round, updating the coefficients after each division (the signs are kept apart, as big numbers
   have none); state says which working number holds the divisor; 5 work out the other coefficient from the first and
   make both positive; 6 swap u and v back when the inputs were swapped.

   Games: File 2 only.
   Versions: Japanese. */
int CMP_ComputeExtendedGCD(CMPInt *a, CMPInt *b, CMPInt *u, CMPInt *v,
                           CMPInt *gcd)
{
    CMPInt A;
    CMPInt B;
    CMPInt C;
    CMPInt D;
    CMPInt E;
    int signA;
    int signB;
    int noswap = 0;
    CMPInt *big;
    CMPInt *small;
    int state;
    int rc;

    signB = 1;
    signA = 1;
    CMP_Constructor(&A);
    CMP_Constructor(&B);
    CMP_Constructor(&C);
    CMP_Constructor(&D);
    CMP_Constructor(&E);

    do {
        /* Step 1: the larger number goes in A, the smaller in B. */
        if (CMP_Compare(a, b) >= 0) {
            big = a;
            small = b;
            if ((rc = CMP_Move(big, &A)) != 0)
                break;
            if ((rc = CMP_Move(b, &B)) != 0)
                break;
            noswap = 1;
        } else {
            small = a;
            big = b;
            if ((rc = CMP_Move(big, &A)) != 0)
                break;
            if ((rc = CMP_Move(a, &B)) != 0)
                break;
            noswap = 0;
        }
        /* The coefficients start at C = 1 and u = 0. */
        if ((rc = CMP_reallocNoCopy(1, &C)) != 0)
            break;
        C.length = 1;
        C.value[0] = 1;
        if (u->allocated <= 0) {
            if ((rc = CMP_reallocNoCopy(1, u)) != 0)
                break;
        }
        u->length = 1;
        u->value[0] = 0;
        /* Step 2: the smaller number is 0 (both 0 is an error). */
        if (small->value[small->length - 1] == 0) {
            if (big->value[big->length - 1] == 0) {
                rc = 0x10A;
                break;
            }
            if ((rc = CMP_Move(big, gcd)) != 0)
                break;
            if (v->allocated <= 0) {
                if ((rc = CMP_reallocNoCopy(1, v)) != 0)
                    break;
            }
            v->length = 1;
            v->value[0] = 1;
            break;
        }
        /* Step 3: first division; v holds the quotient. No remainder: the smaller number is the divisor. */
        if ((rc = CMP_Divide(&A, &B, v, gcd)) != 0)
            break;
        if (gcd->value[gcd->length - 1] == 0) {
            v->length = 1;
            v->value[0] = 1;
            rc = CMP_Move(small, gcd);
            break;
        }
        /* Step 4: Euclid's rounds, with the coefficients updated from each quotient. */
        do {
            if ((rc = CMP_UpdateCoefficients(&D, &E, v, &signA, &signB, &C, u)) != 0)
                break;
            if ((rc = CMP_Divide(&B, gcd, v, &A)) != 0)
                break;
            state = 1;
            if (A.value[A.length - 1] == 0)
                break;
            if ((rc = CMP_UpdateCoefficients(&D, &E, v, &signA, &signB, &C, u)) != 0)
                break;
            if ((rc = CMP_Divide(gcd, &A, v, &B)) != 0)
                break;
            state = 2;
            if (B.value[B.length - 1] == 0)
                break;
            if ((rc = CMP_UpdateCoefficients(&D, &E, v, &signA, &signB, &C, u)) != 0)
                break;
            if ((rc = CMP_Divide(&A, &B, v, gcd)) != 0)
                break;
            state = 0;
        } while (gcd->value[gcd->length - 1] != 0);
        if (rc != 0)
            break;
        /* Put the divisor in gcd from whichever working number holds it. */
        switch (state) {
        case 0:
            CMP_Move(&B, gcd);
            break;
        case 2:
            CMP_Move(&A, gcd);
            break;
        }
        /* Step 5: v = (u times the larger, less or plus the divisor, by the sign) divided by the smaller; then make
           the negative one positive by taking it from its number. */
        if ((rc = CMP_Multiply(u, big, &D)) != 0)
            break;
        if (signB > 0)
            rc = CMP_Subtract(&D, gcd, &E);
        else
            rc = CMP_Add(&D, gcd, &E);
        if (rc != 0)
            break;
        if ((rc = CMP_Divide(&E, small, v, &D)) != 0)
            break;
        if (signB > 0) {
            if ((rc = CMP_Subtract(big, v, &E)) != 0)
                break;
            rc = CMP_Move(&E, v);
        } else {
            if ((rc = CMP_Subtract(small, u, &E)) != 0)
                break;
            rc = CMP_Move(&E, u);
        }
    } while (0);

    /* Step 6: the inputs were swapped in step 1, so swap u and v back. */
    if (noswap == 0 && rc == 0) {
        do {
            if ((rc = CMP_Move(u, &D)) != 0)
                break;
            if ((rc = CMP_Move(v, u)) != 0)
                break;
            rc = CMP_Move(&D, v);
        } while (0);
    }

    CMP_Destructor(&A);
    CMP_Destructor(&B);
    CMP_Destructor(&C);
    CMP_Destructor(&D);
    CMP_Destructor(&E);
    return rc;
}

/* One step of keeping the coefficients up to date in the extended Euclid method: the new one is the one before last,
   less the quotient times the last. Big numbers here have no sign, so the signs are carried alongside. In: A and B,
   spare working numbers; q, the latest quotient; signA and signB, the signs of the two coefficients; C and T, the
   coefficient before last and the last one. Out: 0, or 0x100 when memory runs out. Runs during the DNAS check,
   inside the extended Euclid method.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int CMP_UpdateCoefficients(CMPInt *A, CMPInt *B, CMPInt *q, int *signA,
                           int *signB, CMPInt *C, CMPInt *T)
{
    int sign;
    int oldSignA;
    int rc;

    oldSignA = *signA;
    *signA = *signB;
    do {
        /* B = quotient times the last coefficient. */
        if ((rc = CMP_Multiply(q, T, B)) != 0)
            break;
        /* Different signs: the subtraction is an addition, and the sign flips. */
        if (*signB != oldSignA) {
            if ((rc = CMP_Add(C, B, A)) != 0)
                break;
            *signB = -*signB;
        } else {
            /* Same signs: subtract the smaller from the larger; the sign follows which was larger. match: the answer
               is compared with rc, which is still 0 here, not with a written 0: only that spelling rebuilds the
               game's code. */
            if (CMP_AbsDifference(C, B, &sign, A) != rc)
                break;
            *signB = *signB * sign;
        }
        /* Move along: the last becomes the one before last, the new one the last. */
        if ((rc = CMP_Move(T, C)) != 0)
            break;
        rc = CMP_Move(A, T);
    } while (0);
    return rc;
}

/* Subtracts the smaller of two big numbers from the larger; sign says which was larger (1 the first, -1 the second).
   Out: 0, or 0x100 when memory runs out. Runs during the DNAS check, inside the extended Euclid method.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int CMP_AbsDifference(CMPInt *a, CMPInt *b, int *sign, CMPInt *dst)
{
    int cmp = CMP_Compare(a, b);
    if (cmp >= 0) {
        *sign = 1;
        return CMP_Subtract(a, b, dst);
    }
    *sign = -1;
    return CMP_Subtract(b, a, dst);
}
