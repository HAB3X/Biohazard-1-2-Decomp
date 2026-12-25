// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > cmp_modexp.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (cmp_modexp.c).
   It runs during the DNAS check (Sony's online disc check, which runs before the game goes online).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/cmp_modexp.c
/*
 * CMP_* modular exponentiation: the windowed ladder in Montgomery form, the CRT forms for RSA and the
 * shortcuts for the small exponents.
 */

#include "rcom/cmp.h"
#include "rcom/bsafe.h"


#include "rcom/checksurrender.h"


/* The power sum RSA is built on: `out` becomes `base` to the power `e`, remainder taken by `mod` (the modulus). Powers
   0 and 1 take a shortcut; otherwise the Montgomery speed-up is prepared (Montgomery form is a way of writing numbers
   for one fixed modulus (the number remainders are taken by) that lets the library multiply and take remainders without
   slow division.), the power is cut into groups of bits (windows), and the work is handed on. The table of groups is
   wiped and freed. Out: 0; 0x108 (too large) when the base is not smaller than the modulus; or another error.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int CMP_ModExp(CMPInt *base, CMPInt *e, CMPInt *mod, CMPInt *out, void *ctx)
{
    unsigned long n0;
    int wbits;
    void *table;
    int tableLen;
    int extra;
    int ebits;
    int rc;

    tableLen = 0;
    extra = 0;
    table = 0;

    do {
        if ((rc = CheckSurrender(ctx)) != 0)
            break;
        if (CMP_Compare(base, mod) >= 0) {
            rc = 0x108;
            break;
        }
        ebits = CMP_BitLengthOfCMPInt(e);
        if (ebits < 2)
            return CMP_ModExpSpecialExponent(base, e, mod, out, ebits, ctx);
        if ((rc = CMP_ComputeMontCoeff(mod, &n0)) != 0)
            break;
        if ((rc = CMP_ComputeWindowTable(e, &wbits, (unsigned int **)&table,
                                         &tableLen, &extra)) != 0)
            break;
        rc = CMP_ModExpPrecomp1(base, (unsigned int *)table, tableLen, wbits,
                                extra, mod, n0, out, ctx);
    } while (0);

    if (table != 0) {
        T_memset(table, 0, tableLen * 4);
        T_free(table);
    }
    return rc;
}

/* First half of the power sum: builds the table of odd powers of the base (base, base cubed, base to the fifth, and so
   on) that the windows will multiply by. Out: 0, or an error.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int CMP_ModExpPrecomp1(CMPInt *base, unsigned long *table, int tableLen,
                       int wbits, int maxWindow, CMPInt *mod, unsigned long n0,
                       CMPInt *out, void *ctx)
{
    CMPInt T;
    CMPInt *tbl;
    CMPInt *q;
    CMPInt *pp;
    int count;
    int i;
    int k;
    int rc;

    CMP_Constructor(&T);
    do {
        count = 1 << (wbits - 1);
        tbl = (CMPInt *)T_malloc(count * sizeof(CMPInt));
        if (tbl == 0) {
            rc = 0x100;
            count = 0;
            break;
        }
        for (i = 0; i < count; i++)
            CMP_Constructor(&tbl[i]);
        if ((rc = CMP_ConvertToMont(base, mod, &tbl[0])) != 0)
            break;
        if (maxWindow != 1) {
            if ((rc = CMP_MontSquare(&tbl[0], mod, n0, &T)) != 0)
                break;
            if ((rc = CheckSurrender(ctx)) != 0)
                break;
            q = tbl + 1;
            pp = tbl;
            for (i = 1, k = 3; i < count && k <= maxWindow; pp++, k += 2, i++) {
                if ((rc = CMP_MontProduct(pp, &T, mod, n0, q)) != 0)
                    break;
                q++;
            }
            if (rc != 0)
                break;
        }
        rc = CMP_ModExpPrecomp2(tbl, count, table, tableLen, n0, &T, mod, out,
                                ctx);
    } while (0);

    if (tbl != 0) {
        for (i = 0; i < count; i++)
            CMP_Destructor(&tbl[i]);
        T_free(tbl);
    }
    CMP_Destructor(&T);
    return rc;
}

/* Second half of the power sum: walks the windows of the power from the top, squaring once for each bit and multiplying
   by a table entry at each window, then takes the result out of Montgomery form. Montgomery form is a way of writing
   numbers for one fixed modulus (the number remainders are taken by) that lets the library multiply and take remainders
   without slow division. Out: 0, or an error.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int CMP_ModExpPrecomp2(CMPInt *tbl, int count, unsigned long *table,
                       int tableLen, unsigned long n0, CMPInt *t, CMPInt *mod,
                       CMPInt *out, void *ctx)
{
    unsigned long *p;
    int k;
    int used;
    int val;
    int cur;
    int rc;

    do {
        if ((rc = CheckSurrender(ctx)) != 0)
            break;
        if ((rc = CMP_Move(tbl, t)) != 0)
            break;
        cur = 0;
        k = 2;
        p = table + 2;
        used = table[0];
        val = table[1];
        do {
            if ((rc = CheckSurrender(ctx)) != 0)
                break;
            if (cur == 1) {
                if ((rc = CMP_MontSquare(out, mod, n0, t)) != 0)
                    break;
                used--;
                cur = 0;
            }
            while (used > 0) {
                if ((rc = CMP_MontSquare(t, mod, n0, out)) != 0)
                    break;
                used--;
                cur = 1;
                if (used <= 0)
                    break;
                if ((rc = CMP_MontSquare(out, mod, n0, t)) != 0)
                    break;
                used--;
                cur = 0;
            }
            if (rc != 0)
                break;
            if (val != 0) {
                val = (val - 1) >> 1;
                if (cur == 0) {
                    if ((rc = CMP_MontProduct(&tbl[val], t, mod, n0, out)) != 0)
                        break;
                    cur = 1;
                } else {
                    if ((rc = CMP_MontProduct(&tbl[val], out, mod, n0, t)) != 0)
                        break;
                    cur = 0;
                }
            }
            if (k >= tableLen)
                break;
            used = p[0];
            val = p[1];
            p += 2;
            k += 2;
        } while (used != 0);
        if (rc != 0)
            break;
        if (cur == 0) {
            rc = CMP_ConvertFromMont(t, mod, n0, out);
            break;
        }
        if ((rc = CMP_ConvertFromMont(out, mod, n0, t)) != 0)
            break;
        rc = CMP_Move(t, out);
    } while (0);
    return rc;
}

/* The fast power sum for a private key with its two secret primes: hands both primes and their powers to
   CMP_ModExpMultiPrimeCRT, which does the sum for each prime and joins the answers. Its parameter names are the wrong
   way round: the first, named out, is the number to raise, and the last, named base, gets the answer
   (CMP_ModExpMultiPrimeCRT calls them base and out). Out: 0, or an error.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int CMP_ModExpCRT(CMPInt *out, CMPInt *p, CMPInt *q, CMPInt *dp, CMPInt *dq,
                  CMPInt *coeff, CMPInt *base, void *ctx)
{
    CMPInt primes[2];
    CMPInt exps[2];

    primes[0] = *p;
    primes[1] = *q;
    exps[0] = *dp;
    exps[1] = *dq;
    return CMP_ModExpMultiPrimeCRT(out, 2, primes, exps, coeff, base, ctx);
}

/* The fast power sum for a private key with two or more secret primes: one smaller power sum for each prime, then the
   answers are joined step by step. Out: 0, or an error.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int CMP_ModExpMultiPrimeCRT(CMPInt *base, int nprimes, CMPInt *primes,
                            CMPInt *exps, CMPInt *coeff, CMPInt *out, void *ctx)
{
    CMPInt B;
    CMPInt A;
    int sign;
    CMPInt **r;
    int i;
    int rc;

    CMP_Constructor(&A);
    CMP_Constructor(&B);
    CMP_SwapContents(primes, primes + 1);
    r = 0;
    CMP_SwapContents(exps, exps + 1);

    do {
        if ((rc = CheckSurrender(ctx)) != 0)
            break;
        r = (CMPInt **)T_malloc(nprimes * 4);
        if (r == 0) {
            rc = 0x100;
            break;
        }
        T_memset(r, 0, nprimes * 4);
        for (i = 0; i < nprimes; i++) {
            if (i == 0) {
                r[0] = out;
            } else {
                r[i] = (CMPInt *)T_malloc(sizeof(CMPInt));
                if (r[i] == 0) {
                    rc = 0x100;
                    break;
                }
                CMP_Constructor(r[i]);
            }
            if ((rc = CMP_ModularReduce(base, &primes[i], &A)) != 0)
                break;
            if ((rc = CMP_ModExp(&A, &exps[i], &primes[i], r[i], ctx)) != 0)
                break;
        }
        if (rc != 0)
            break;
        if ((rc = CMP_Move(primes, &B)) != 0)
            break;
        i = 1;
        for (;;) {
            if ((rc = CMP_SubtractSigned(r[i], 1, r[0], 1, &A, &sign)) != 0)
                break;
            if (sign < 0) {
                if (CMP_Compare(&primes[i], &A) >= 0) {
                    if ((rc = CMP_Subtract(&primes[i], &A, r[i])) != 0)
                        break;
                } else {
                    if ((rc = CMP_ModularReduce(&A, &primes[i], r[i])) != 0)
                        break;
                    if ((rc = CMP_Subtract(&primes[i], r[i], &A)) != 0)
                        break;
                    CMP_SwapContents(&A, r[i]);
                }
            } else {
                CMP_SwapContents(&A, r[i]);
            }
            if ((rc = CMP_Multiply(r[i], &coeff[i - 1], &A)) != 0)
                break;
            if ((rc = CMP_ModularReduce(&A, &primes[i], r[i])) != 0)
                break;
            if (CMP_Multiply(&B, r[i], &A) != 0)
                break;
            if (CMP_AddInPlace(&A, r[0]) != 0)
                break;
            if (i >= nprimes - 1)
                break;
            if ((rc = CMP_Multiply(&B, &primes[i], &A)) != 0)
                break;
            if ((rc = CMP_SwapContents(&B, &A)) != 0)
                break;
            i++;
        }
    } while (0);

    if (r != 0) {
        for (i = 1; i < nprimes; i++) {
            if (r[i] != 0) {
                CMP_Destructor(r[i]);
                T_free(r[i]);
            }
        }
        T_free(r);
    }
    CMP_Destructor(&A);
    CMP_Destructor(&B);
    CMP_SwapContents(primes, primes + 1);
    CMP_SwapContents(exps, exps + 1);
    return rc;
}

/* The shortcut for the smallest powers: 0 gives 1, 1 gives the base, 3 a cube, any other a square. Out: 0, or an error.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int CMP_ModExpSpecialExponent(CMPInt *base, CMPInt *e, CMPInt *mod, CMPInt *out,
                              int ebits, void *ctx)
{
    if (ebits < 2) {
        if (e->value[0] == 0)
            return CMP_CMPWordToCMPInt(1, out);
        return CMP_Move(base, out);
    }
    if (e->value[0] == 3)
        return CMP_ModCube(base, mod, out, ctx);
    return CMP_ModMultiply(base, base, mod, out);
}

/* Works out a big number cubed, remainder taken by the modulus, with a "may I carry on" check between the two
   multiplications. Out: 0, or an error.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int CMP_ModCube(CMPInt *base, CMPInt *mod, CMPInt *out, void *ctx)
{
    CMPInt t;
    CMPInt u;
    int rc;

    CMP_Constructor(&t);
    CMP_Constructor(&u);
    do {
        if ((rc = CMP_Multiply(base, base, &t)) != 0)
            break;
        if ((rc = CMP_Divide(&t, mod, &u, out)) != 0)
            break;
        if ((rc = CheckSurrender(ctx)) != 0)
            break;
        if ((rc = CMP_Multiply(base, out, &t)) != 0)
            break;
        rc = CMP_Divide(&t, mod, &u, out);
    } while (0);
    CMP_Destructor(&t);
    CMP_Destructor(&u);
    return rc;
}

/* Cuts a power into windows (groups of up to 6 bits, see CMP_ModExp) from the top: for each, how many bits it used and
   its value. Out: 0 with a freshly taken table; 0x104 (bad input) when a table was already given; 0x100 (out of
   memory).
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

/* Chooses the window size (2 to 6 bits) for a power of a given length; longer powers take wider windows.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int CMP_GetWindowSize(int bits)
{
    if (bits >= 1020)
        return 6;
    if (bits >= 382)
        return 5;
    if (bits >= 80)
        return 4;
    if (bits > 18)
        return 3;
    return 2;
}

/* Takes one window from a power: skips 0 bits down to the first 1 bit, takes up to the window size from there, and
   drops 0 bits from the low end so the window's value is odd. This routine treats a piece as 32 bits: it steps 32 bits
   at a time and tests bit 31. Out: 0.
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int CMP_GetBitsAtIndex(CMPInt *x, int bitIndex, int maxBits, int *outUsed,
                       int *outValue)
{
    unsigned long word;
    int wordIdx;
    int bitInWord;
    int count;

    wordIdx = bitIndex / 32;
    bitInWord = bitIndex - wordIdx * 32;
    word = x->value[wordIdx];
    wordIdx--;
    count = 0;
    word <<= 31 - bitInWord;
    while ((word & 0x80000000) == 0) {
        count++;
        bitIndex--;
        bitInWord--;
        if (bitIndex < 0) {
            *outUsed = count;
            *outValue = word >> 31;
            return 0;
        }
        if (bitInWord < 0) {
            word = x->value[wordIdx];
            wordIdx--;
            bitInWord = 31;
        } else {
            word <<= 1;
        }
    }
    bitIndex = bitInWord + 1;
    if (bitIndex < maxBits) {
        if (wordIdx >= 0)
            word |= x->value[wordIdx] >> bitIndex;
        else
            maxBits = bitIndex;
    }
    word >>= 32 - maxBits;
    while ((word & 1) == 0) {
        word >>= 1;
        maxBits--;
    }
    *outUsed = count + maxBits;
    *outValue = word;
    return 0;
}
