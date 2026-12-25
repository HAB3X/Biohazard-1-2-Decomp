// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > copy in netdnas > rcom_extra_nsa.c */
/* netdnas: helpers of the big-number power sum in RSA's scrambling library (the code is the library's own, as open-bn
   has it). A big number is one too long for the processor, kept as a row of 8-byte pieces (64 bits each; a bit is one
   on-off digit), lowest piece first. The power sum raises a number to a power (the exponent) and keeps only the
   remainder after dividing by the modulus, the sum RSA scrambling is built on. The words these comments use are
   explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#define CMP_BitLengthOfCMPInt func_0071CD90
#define CMP_ComputeWindowTable func_0071E0D0
#define CMP_Constructor func_0071E398
#define CMP_Destructor func_0071E3A8
#define CMP_DivideTwoWordsByWord func_0071FAB0
#define CMP_EstimateMSWQuotient func_0071F8F0
#define CMP_GetBitsAtIndex func_0071E268
#define CMP_GetWindowSize func_0071E228
#define CMP_Move func_0071C740
#define CMP_Multiply func_0071F0B0
#define CMP_ShiftRightByBits func_00721188
#define CMP_reallocNoCopy func_0071E4F0

#ifdef VERSION_F2
/* File 2's lists name these routines after File 2's addresses. */
#define T_malloc func_00714330
#define CMP_ShiftRightByCMPWords func_00710638
#define func_0071C740 func_0070BC48
#define func_0071CD90 func_0070C298
#define func_0071E228 func_0070D730
#define func_0071E268 func_0070D770
#define func_0071E398 func_0070D8A0
#define func_0071E3A8 func_0070D8B0
#define func_0071F0B0 func_0070E5B8
#define func_0071FAB0 f2_func_0070EFB8
#endif

#include "rcom/bsafe.h"
#include "rcom/checksurrender.h"
#include "rcom/cmp.h"


// src: OPENBN ref/rcom-1.1.0 CMP_ComputeWindowTable
/* Cuts a power (the exponent) into windows: groups of up to a few bits each, read from the top bit down, so the power
   sum can handle several bits in one step. The window size in bits depends on how long the power is. For each window
   the table gets two 4-byte entries: how many bits it used and the value of those bits; the largest value is given too.
   Out: 0 with the table in newly taken memory; 260 (0x104) when the caller already gave a table; 256 (0x100) when
   memory runs out.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0 CMP_ComputeWindowTable
int CMP_ComputeWindowTable(CMPInt *e, int *wbits, unsigned int **table,
                           int *tableLen, int *maxWindow)
{
    int bits;
    int wsize;
    int n;
    int i;
    int idx;
    int best;
    int rc;
    int used;
    int val;
    int u;

    best = 0;
    do {
        if (*table != 0) {
            rc = 0x104;
            break;
        }
        bits = CMP_BitLengthOfCMPInt(e);
        wsize = CMP_GetWindowSize(bits);
        *wbits = wsize;
        n = ((bits + wsize - 2) / wsize) * 2 + 2;
        *tableLen = n;
        *table = (unsigned int *)T_malloc(n * 4);
        if (*table == 0) {
            *tableLen = 0;
            rc = 0x100;
            break;
        }
        T_memset(*table, 0, *tableLen * 4);
        i = 0;
        idx = bits - 2;
        do {
            if ((rc = CMP_GetBitsAtIndex(e, idx, *wbits, &used, &val)) != 0)
                break;
            u = used;
            (*table)[i] = u;
            (*table)[i + 1] = val;
            i += 2;
            idx -= u;
            if (best < val)
                best = val;
        } while (idx >= 0);
    } while (0);
    *maxWindow = best;
    return rc;
}

// src: OPENBN ref/rcom-1.1.0 CMP_EstimateMSWQuotient
/* One step of long division of big numbers: guesses the next piece of the quotient (how many times the divisor goes
   into the remainder) from the top pieces of each, and gives the guess times the divisor, for the caller to check and
   take away. When the divisor has as many pieces as the remainder or more, the guess is 0. Out: 0, or an error number
   (when memory runs out).
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0 CMP_EstimateMSWQuotient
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
        /* A divisor at least as long as the remainder: the guess and its product are both 0. */
        mlen = modulus->length;
        rlen = rem->length;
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
        /* Keep only the top three pieces of the remainder and the top two of the divisor. */
        if ((rc = CMP_Move(rem, &topRem)) != 0)
            break;
        if ((rc = CMP_Move(modulus, &topMod)) != 0)
            break;
        n = rlen - 3;
        if (n < 0)
            n = 0;
        CMP_ShiftRightByCMPWords(n, &topRem);
        m = mlen - 2;
        if (m < 0)
            m = 0;
        CMP_ShiftRightByCMPWords(m, &topMod);
        /* Divide the remainder's top two pieces by the divisor's top piece: that is the guess. Then work out the guess
           times the whole divisor. */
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

#ifdef VERSION_F1
/* Divides a big number by a power of two, where it lies: moves it down by the given number of bits. Whole pieces of 64
   bits are dropped first (by CMP_ShiftRightByCMPWords, which moves the number down by whole pieces); then each piece
   takes the bits left over, 0 to 63, from the piece above it. When the top piece becomes 0 the number is one piece
   shorter. Out: 0. File 1 only: File 2's DNAS program does not have it.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Runs during the DNAS check.
   Games: File 1 only.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0 CMP_ShiftRightByBits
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

    /* Move each piece down by the bits left over, taking the low bits of the piece above. */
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
#endif /* VERSION_F1 */
