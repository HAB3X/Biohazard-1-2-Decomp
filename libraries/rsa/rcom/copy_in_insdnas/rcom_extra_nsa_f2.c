// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > rcom_extra_nsa_f2.c */
/* INSDNAS.BIN, File 2's DNAS installer: functions of RSA's RCOM library that the library list does not link here:
   the game's own copies (the bodies are the library's own; the #defines below stand for this program's address
   names). They finish RSA unscrambling and signature checks, and do steps of the big-number code. The DNAS check
   (Sony's disc and network check, run before File 2 goes online) uses them to check RSA signatures and unscramble;
   the player sees only the check's progress. Names are RSA's, from the RCOM 1.1.0 source in open-bn (the published
   source of Sony's BB Navigator). Words such as RSA, power sum, window, piece and error code are explained in
   libraries/README.md. The standard filling (PKCS #1) puts at least 11 bytes before the message in an RSA block (two
   set bytes, at least 8 random ones, a closing 0), so a message can be at most the block's size less 11 bytes.
   Games: File 2 only.
   Versions: Japanese. */

#define AHChooseEncryptDecryptFinal AHChooseEncryptEncryptFinal
#define AHChooseEncryptDecryptUpdate func_006B39F0
#define AH_RSAEncryptionDecryptFinal func_006B47F0
#define AH_RSASignatureDecryptFinal func_006B48F0
#define CMP_ComputeWindowTable func_006BEAA8
#define CMP_DivideTwoWordsByWord func_006C0488
#define CMP_EstimateMSWQuotient func_006C02C8
#define CMP_GetBitsAtIndex func_006BEC40
#define CMP_ShiftRightByBits func_006C1B60
#define CMP_ShiftRightByCMPWords func_006C1B08
#define T_free func_006C8E58

#include "rcom/ah.h"
#include "rcom/bsafe.h"
#include "rcom/checksurrender.h"
#include "rcom/cmp.h"

/* Finishes RSA unscrambling: unscrambles the block collected so far, finishes the RSA version picked when it
   started, takes the standard filling off, and copies the message out. Out: 0, BE_INPUT_DATA when the filling is
   wrong or the message is longer than the block less 11 bytes, or BE_OUTPUT_LEN when the output room is too small.
   Runs during the DNAS check, when it unscrambles a message scrambled with its RSA key.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0 AH_RSAEncryptionDecryptFinal
int AH_RSAEncryptionDecryptFinal(AH_RSAEncryption *this_, void *output, unsigned int *outLen, unsigned int maxOutLen,
                                    void *randomAlg, void *surrender)
{
    unsigned int decryptedLen;
    ITEM unpadded;
    int status;
    (void)randomAlg;

    /* Unscramble the collected block in place, then finish the RSA version. */
    status = AHChooseEncryptDecryptUpdate(&this_->base, this_->accumBuffer, &decryptedLen, this_->accumAllocSize,
                                            this_->accumBuffer, this_->accumUsed, 0, surrender);
    if (status != 0)
        return status;
    {
        unsigned int scratch2;
        status = AHChooseEncryptDecryptFinal(&this_->base, 0, &scratch2, 0, 0, surrender);
    }
    if (status != 0)
        return status;
    /* Empty the collected block, then take the filling off with the record's own function. */
    this_->accumUsed = 0;
    {
        AHRsaCryptFn decryptFn;
        decryptFn = this_->rsaMethods->unpad;
        status = decryptFn(this_, &unpadded, decryptedLen);
    }
    if (status != 0)
        return status;
    /* The message can be at most the block less the 11 bytes of least filling; then it must fit the output room. */
    if (this_->accumAllocSize - 11 < unpadded.len)
        return BE_INPUT_DATA;
    *outLen = unpadded.len;
    if (maxOutLen < unpadded.len)
        return BE_OUTPUT_LEN;
    T_memcpy(output, unpadded.data, unpadded.len);
    return 0;
}

/* Finishes the RSA step of checking a signature (a block scrambled with the sender's private key, which the public
   key unscrambles to show who signed it): unscrambles the collected block into the output memory, takes the standard
   filling off, and leaves the signed value there. Out: 0, BE_INPUT_DATA when the filling is wrong or too short, or
   BE_OUTPUT_LEN when the output room is too small. Runs during the DNAS check, when it checks a signature.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0 AH_RSASignatureDecryptFinal
int AH_RSASignatureDecryptFinal(AH_RSAEncryption *this_, void *output, unsigned int *outLen, unsigned int maxOutLen,
                                   void *randomAlg, void *surrender)
{
    unsigned int decryptedLen;
    ITEM unpadded;
    int status;
    (void)randomAlg;

    decryptedLen = *outLen;
    /* Unscramble the collected block into the output, copy it back into the block, then finish the RSA version. */
    status = AHChooseEncryptDecryptUpdate(&this_->base, output, &decryptedLen, this_->accumAllocSize,
                                            this_->accumBuffer, this_->accumUsed, 0, surrender);
    if (status != 0)
        return status;
    T_memcpy(this_->accumBuffer, output, decryptedLen);
    {
        unsigned int scratch2;
        status = AHChooseEncryptDecryptFinal(&this_->base, 0, &scratch2, 0, 0, surrender);
    }
    if (status != 0)
        return status;
    /* Empty the collected block, then take the filling off with the record's own function. */
    this_->accumUsed = 0;
    {
        AHRsaCryptFn decryptFn;
        decryptFn = this_->rsaMethods->unpad;
        status = decryptFn(this_, &unpadded, decryptedLen);
    }
    if (status != 0)
        return status;
    /* The signed value can be at most the block less the 11 bytes of least filling; then it must fit the output
       room. */
    if (this_->accumAllocSize - 11 < unpadded.len)
        return BE_INPUT_DATA;
    *outLen = unpadded.len;
    if (maxOutLen < unpadded.len)
        return BE_OUTPUT_LEN;
    T_memcpy(output, unpadded.data, unpadded.len);
    return 0;
}

/* Cuts a power into windows from the top: for each, how many bits it used and its (odd) value. The table is taken
   here and the caller frees it. Out: 0, 0x104 (260) when a table was already given, or 0x100 (256) when memory runs
   out; the window size and the largest window value come back too. Runs during the DNAS check, at the start of each
   power sum.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Makes one guess at the next piece of a long division's quotient, from the top pieces of the remainder and the
   divisor, and gives the guess times the divisor for the caller to check and subtract. The guess may be too large by
   a little; never too small. Out: 0, or 0x100 (256) when memory runs out. Runs during the DNAS check, inside long
   division.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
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

/* Moves a big number down by a number of bits, in place (dividing it by 2 to that power; the remainder is lost). It
   cannot fail: the answer is always 0. Runs during the DNAS check, inside long division.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0 CMP_ShiftRightByBits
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

/* Notes a block of memory, with its size and clean-up function, in a pool's list. The list grows ten places at a
   time: a full list is copied into a new one with ten more places and the old one freed. The same code as RSA's
   B_MemoryPoolAdoptHelper, but this copy takes the size before the block. Out: 0, or 600 when the list cannot grow
   (600 is this copy's own "out of memory"). Runs during the DNAS check: func_006C4A08 and func_006C4D50
   (bsafe_misc_f2.c) call it.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0 B_MemoryPoolAdoptHelper (the same code; this copy takes the size before the block)
int func_006C4A20(BsafeMemoryPool *pool, unsigned int size, void *data, BsafeDestructorFn destructor)
{
    /* The list is full: make one with ten more places, copy the old entries across and free the old list. */
    if (pool->capacity < pool->count + 1) {
        unsigned int newCapacity = pool->count + 10;
        void *newBuf = T_malloc(newCapacity * sizeof(BsafePoolEntry));
        if (newBuf == 0)
            return 600;
        T_memcpy(newBuf, pool->entries, pool->count * sizeof(BsafePoolEntry));
        T_free(pool->entries);
        pool->entries = newBuf;
        pool->capacity = newCapacity;
    }
    pool->entries[pool->count].dataPtr = data;
    pool->entries[pool->count].size = size;
    {
        unsigned int cnt = pool->count;
        pool->entries[cnt].destructor = destructor;
        cnt++;
        pool->count = cnt;
    }
    return 0;
}
