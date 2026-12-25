// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > cmp_modexp.c */
/* INSDNAS.BIN, File 2's DNAS installer: RSA's RCOM 1.1.0 crypto library, its big-number code (CMP): the power sum
   RSA is built on (a number raised to a power, keeping the remainder after dividing by the modulus), in Montgomery
   form with windows, the faster private-key forms that join the answers (CRT), and shortcuts for small powers. The
   DNAS check (Sony's disc and network check, run before File 2 goes online) uses it to check RSA signatures and
   scramble with RSA keys; the player sees only the check's progress. Names are RSA's, from the RCOM 1.1.0 source in
   open-bn (the published source of Sony's BB Navigator). Words such as power sum, Montgomery form, window, joining
   the answers (CRT), piece and error code are explained in libraries/README.md. The CMP error numbers here: 0x100
   (256) out of memory; 0x104 (260) a window table was already given; 0x108 (264) the base is not smaller than the
   modulus. The cancel check (CheckSurrender) lets the caller stop a long sum.
   Built into the game: CMP_GetWindowSize only. The game has its own CMP_ModExp, CMP_ModExpCRT,
   CMP_ModExpMultiPrimeCRT (in rcom_extra_plain_f2.c) and CMP_ComputeWindowTable (in rcom_extra_nsa_f2.c); the others
   have no function tied to their names yet, and CMP_GetBitsAtIndex is open-bn's 32-bit copy.
   Games: File 2 only.
   Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/cmp_modexp.c

#include "rcom/cmp.h"
#include "rcom/bsafe.h"

#include "rcom/checksurrender.h"

/* The power sum: out becomes base to the power e, remainder taken by mod. Powers of 0 or 1 (under 2 bits) take a
   shortcut; otherwise it works out the Montgomery helper number, cuts the power into windows, and hands on to
   CMP_ModExpPrecomp1. The table of windows is wiped and freed at the end. Out: 0, 0x108 when the base is not smaller
   than the modulus, the cancel check's answer, or another error.
   Not built into the game: INSDNAS uses its own copy in rcom_extra_plain_f2.c (this one's bytes differ).
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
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
        /* The base must already be below the modulus. */
        if (CMP_Compare(base, mod) >= 0) {
            rc = 0x108;
            break;
        }
        /* A power of 0 or 1: the shortcut. */
        ebits = CMP_BitLengthOfCMPInt(e);
        if (ebits < 2)
            return CMP_ModExpSpecialExponent(base, e, mod, out, ebits, ctx);
        /* The Montgomery helper number for this modulus, then the windows of the power, then the sum. */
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

/* First half of the power sum: builds the table of odd powers of the base (base, base cubed, base to the fifth, and
   so on, up to the largest window value), all in Montgomery form, that the windows will multiply by. In: the base,
   the window table and its length, the window size in bits, the largest window value, the modulus, the Montgomery
   helper number, the answer, and the cancel check. Out: 0, 0x100 when memory runs out, or an error.
   Not built into the game: INSDNAS uses its own copy (func_006BE030; rcom_extra_plain_f2.c calls it by this name).
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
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
        /* Room for every odd power a window can need: 2 to the power (window size less 1). */
        count = 1 << (wbits - 1);
        tbl = (CMPInt *)T_malloc(count * sizeof(CMPInt));
        if (tbl == 0) {
            rc = 0x100;
            count = 0;
            break;
        }
        for (i = 0; i < count; i++)
            CMP_Constructor(&tbl[i]);
        /* The first entry is the base itself, in Montgomery form. */
        if ((rc = CMP_ConvertToMont(base, mod, &tbl[0])) != 0)
            break;
        /* T = the base squared; each next entry is the one before times T (two powers higher). */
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
        /* Hand on to the second half, then free the table. */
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

/* Second half of the power sum: walks the windows of the power from the top. For each window it squares once for
   each bit the window used, then multiplies by the table entry for the window's value. Last it takes the answer out
   of Montgomery form. Out: 0, or an error.
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.

   The window table is pairs of numbers: bits used, window value. The sum switches between two working numbers, t and
   out: each step reads one and writes the other, so nothing is copied; cur says which holds the latest value (0 t, 1
   out).

   Games: File 2 only.
   Versions: Japanese. */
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
        /* Start from the base (the table's first entry) and the first window. */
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
            /* Square once for each bit the window used, switching between the two working numbers. */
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
            /* Multiply by the odd power the window names (entry (value - 1) / 2), into the other working number. */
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
            /* Move on to the next window, until the table ends or a window used no bits. */
            if (k >= tableLen)
                break;
            used = p[0];
            val = p[1];
            p += 2;
            k += 2;
        } while (used != 0);
        if (rc != 0)
            break;
        /* Take the latest value out of Montgomery form into out. */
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

/* The fast power sum for a private key with two secret primes (p and q): passes them, their two powers (dp, dq) and
   the joining number to CMP_ModExpMultiPrimeCRT. In: the base (the message), p, q, dp, dq, the joining number, the
   answer and the cancel check. Out: 0, or an error.
   Not built into the game: INSDNAS uses its own copy in rcom_extra_plain_f2.c (this one's bytes differ).
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int CMP_ModExpCRT(CMPInt *base, CMPInt *p, CMPInt *q, CMPInt *dp, CMPInt *dq,
                  CMPInt *coeff, CMPInt *out, void *ctx)
{
    CMPInt primes[2];
    CMPInt exps[2];

    primes[0] = *p;
    primes[1] = *q;
    exps[0] = *dp;
    exps[1] = *dq;
    return CMP_ModExpMultiPrimeCRT(base, 2, primes, exps, coeff, out, ctx);
}

/* The fast power sum for a private key with two or more secret primes: one smaller power sum for each prime, then
   the answers are joined one prime at a time (each joining number is the inverse of a prime, there is one fewer than
   the primes). Out: 0, 0x100 when memory runs out, or an error.
   Not built into the game: INSDNAS uses its own copy in rcom_extra_plain_f2.c (this one's bytes differ).
   Name: RSA's, from the RCOM source in open-bn.

   Step map: 1 swap the first two primes and their powers (the key's first joining number is the inverse of the
   second prime, so the joining must start from it); 2 one power sum for each prime, of the message's remainder by
   that prime; 3 join: for each further prime, take the answers' difference into range, multiply by the joining
   number, and add that many times the product of the primes so far; 4 swap the first two back, so the caller's lists
   are as they were.

   Games: File 2 only.
   Versions: Japanese. */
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
    /* Step 1: swap the first two primes and their powers. */
    CMP_SwapContents(primes, primes + 1);
    r = 0;
    CMP_SwapContents(exps, exps + 1);

    do {
        if ((rc = CheckSurrender(ctx)) != 0)
            break;
        /* Step 2: one answer per prime (the first in out), each the power sum of the message's remainder by that
           prime. */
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
        /* Step 3: B is the product of the primes joined so far. */
        if ((rc = CMP_Move(primes, &B)) != 0)
            break;
        i = 1;
        for (;;) {
            /* The difference of this answer and the joined one, brought into the range 0 to this prime. */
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
            /* Times the joining number, remainder by this prime; then the joined answer grows by that times B. */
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
            /* B takes in this prime, and on to the next. */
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
    /* Step 4: swap the first two primes and their powers back. */
    CMP_SwapContents(primes, primes + 1);
    CMP_SwapContents(exps, exps + 1);
    return rc;
}

/* The shortcut for the smallest powers: 0 gives 1, 1 gives the base, 3 a cube, any other a square. Its only caller
   here (CMP_ModExp) sends it only powers 0 and 1. Out: 0, or an error.
   Not built into the game: INSDNAS uses its own copy (func_006BE910; rcom_extra_plain_f2.c calls it by this name).
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Works out a big number cubed, remainder taken by the modulus, with the cancel check between the two
   multiplications. Out: 0, or an error.
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Cuts a power into windows from the top: for each, how many bits it used and its (odd) value. The table is taken
   here and the caller frees it. Out: 0, 0x104 when a table was already given, or 0x100 when memory runs out; the
   window size and the largest window value come back too.
   Not built into the game: INSDNAS uses its own copy in rcom_extra_nsa_f2.c.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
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
        /* Table room: two numbers per window, at most one window per window size of bits (the top bit is the start,
           so not counted), plus one pair spare. */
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
        /* Walk down from just below the top bit, one window at a time, keeping the largest value. */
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

/* Chooses the window size, 2 to 6 bits, for a power of a given length in bits: longer powers take wider windows,
   which need fewer multiplications overall. The limits (1,020, 382, 80 and 18 bits) are RSA's tuned values. Out: the
   size.
   Runs during the DNAS check, at the start of each power sum.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Takes one window from a power at a given bit: skips zero bits, takes up to the window size from the first one bit,
   and drops trailing zero bits so the window's value is odd. Out: 0, with the bits used and the value.
   Not built into the game: INSDNAS has no function tied to this name yet. This copy is open-bn's, written for 32-bit
   pieces (it reads 32 bits a piece, top bit 0x80000000); the game's pieces are 64 bits.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int CMP_GetBitsAtIndex(CMPInt *x, int bitIndex, int maxBits, int *outUsed,
                       int *outValue)
{
    unsigned long word;
    int wordIdx;
    int bitInWord;
    int count;

    /* Find the bit's piece and place, and move it up to the piece's top bit. */
    wordIdx = bitIndex / 32;
    bitInWord = bitIndex - wordIdx * 32;
    word = x->value[wordIdx];
    wordIdx--;
    count = 0;
    word <<= 31 - bitInWord;
    /* Skip zero bits, moving to the next piece down when one runs out; reaching bit 0 ends the window there. */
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
    /* Fill the window from the next piece down if this one runs out, then keep only the window's bits. */
    bitIndex = bitInWord + 1;
    if (bitIndex < maxBits) {
        if (wordIdx >= 0)
            word |= x->value[wordIdx] >> bitIndex;
        else
            maxBits = bitIndex;
    }
    word >>= 32 - maxBits;
    /* Drop zero bits at the bottom so the value is odd. */
    while ((word & 1) == 0) {
        word >>= 1;
        maxBits--;
    }
    *outUsed = count + maxBits;
    *outValue = word;
    return 0;
}
