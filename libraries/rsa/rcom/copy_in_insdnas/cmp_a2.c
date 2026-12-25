// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > cmp_a2.c */
/* INSDNAS.BIN, File 2's DNAS installer: RSA's RCOM 1.1.0 crypto library, its big-number code (CMP): turning a row of
   bytes into a big number and back, setting a big number to one piece or to a power of 2. Keys and signatures arrive
   as bytes, highest byte first; the sums need them as big numbers. The DNAS check (Sony's disc and network check,
   run before File 2 goes online) uses this for RSA keys and signatures; the player sees only the check's progress.
   Names are RSA's, from the RCOM 1.1.0 source in open-bn (the published source of Sony's BB Navigator). Words such
   as big number, piece and error code are explained in libraries/README.md. The CMP error numbers here: 0x102 (258)
   no bytes; 0x104 (260) a bad value; 0x105 (261) the room given is too small; 0x10C (268) the number does not fit
   the length asked for.
   Built into the game: CMP_OctetStringToCMPInt and CMP_CMPWordToCMPInt. The others are not (each says why).
   Games: File 2 only.
   Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/cmp_a2.c

#include "rcom/cmp.h"
#include "rcom/bsafe.h"

/* Reads a number stored as bytes, highest byte first (the way keys are stored), into a big number, 8 bytes to each
   64-bit piece. Out: 0, 0x102 for no bytes, or 0x100 when memory runs out. Runs during the DNAS check, when it reads
   a key or a signature.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int CMP_OctetStringToCMPInt(const unsigned char *buf, unsigned int len, CMPInt *x)
{
    int words;
    int fullWords;
    const unsigned char *p;
    unsigned long *v;
    int i, j;
    int rem;

    if (len == 0)
        return 0x102;

    /* Pieces needed: one per 8 bytes, rounded up. */
    i = (len + 7) / 8;
    words = i;
    if (words == 0)
        words = 1;
    fullWords = len / 8;
    if (x->allocated < words) {
        int rc2 = CMP_reallocNoCopy(words + 1, x);
        if (rc2 != 0)
            return rc2;
    }
    /* Fill whole pieces from the last byte backwards: the last byte is the lowest. */
    p = buf + len - 1;
    x->length = words;
    v = x->value;
    for (i = 0; i < fullWords; i++) {
        *v = p[0];
        for (j = 1; j < 8; j++)
            *v |= (unsigned long)p[-j] << (j * 8);
        p -= 8;
        v++;
    }
    /* The bytes left at the front (fewer than 8) make the top piece. */
    i = fullWords * 8;
    if (i < (int)len) {
        rem = (int)len - i;
        *v = p[0];
        for (j = 1; j < rem; j++)
            *v |= (unsigned long)p[-j] << (j * 8);
    }
    /* Trim zero pieces off the top, keeping at least one. */
    while (x->value[x->length - 1] == 0 && x->length >= 2)
        x->length--;
    return 0;
}

/* Writes a big number out as bytes, highest first, to an exact length: a shorter number gets zero bytes in front.
   In: the number, the length wanted, the room in the output (cap, in bytes), where to put the length written, and
   the output. Out: 0, or 0x10C when the room or the length wanted is too small for the number.
   Not built into the game: INSDNAS uses its own copy (func_006BDB38; rcom_extra_plain_f2.c calls it by this name).
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int CMP_CMPIntToFixedLenOctetStr(CMPInt *x, unsigned int fixedLen,
                                 unsigned int cap, int *outLen,
                                 unsigned char *buf)
{
    int nbytes;
    int i;

    if (cap < fixedLen)
        return 0x10c;

    nbytes = (CMP_BitLengthOfCMPInt(x) + 7) / 8;
    if (fixedLen < nbytes)
        return 0x10c;

    i = 0;
    if (nbytes < fixedLen) {
        for (i = 0; i < (int)(fixedLen - nbytes); i++)
            buf[i] = 0;
        *outLen = fixedLen;
        return CMP_CMPIntToOctetString(x, cap, &nbytes, buf + i);
    }
    return CMP_CMPIntToOctetString(x, cap, outLen, buf);
}

/* Writes a big number out as bytes, highest first, with no zero bytes in front. Out: 0, 0x105 when the room is too
   small, or 0x104 for a number with a zero top piece (not trimmed).
   Not built into the game: INSDNAS has no function tied to this name yet. This copy is open-bn's, written for 32-bit
   pieces (it reads each piece as 4 bytes); the game's pieces are 64 bits.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int CMP_CMPIntToOctetString(CMPInt *x, unsigned int cap, int *outLen,
                            unsigned char *buf)
{
    int len = x->length;
    int nbytes = len * 4;
    unsigned long *p;
    unsigned long w;
    unsigned char byte;
    int i;
    int j;

    /* Start from 4 bytes a piece, then drop the zero bytes at the top of the top piece. */
    *outLen = nbytes;
    i = 3;
    p = (unsigned long *)((unsigned char *)x->value + (nbytes - 4));
    w = *p;
    p--;
    byte = (unsigned char)(w >> 24);
    /* A top piece that is all zeros: the number 0 writes one zero byte; anything else is not trimmed. */
    if (byte == 0) {
        do {
            i--;
            byte = (unsigned char)(w >> (i * 8));
            (*outLen)--;
        } while (i > 0 && byte == 0);
        if (byte == 0) {
            if (*outLen == 1) {
                if (cap == 0)
                    return 0x105;
                *buf = 0;
                return 0;
            }
            return 0x104;
        }
    }
    /* Check the room, then write the top piece's bytes in use, then 4 bytes for each piece below. */
    if (cap < *outLen)
        return 0x105;
    *buf++ = byte;
    for (j = i - 1; j >= 0; j--)
        *buf++ = (unsigned char)(w >> (j * 8));
    for (i = 1; i < len; i++) {
        w = *p--;
        *buf++ = (unsigned char)(w >> 24);
        *buf++ = (unsigned char)(w >> 16);
        *buf++ = (unsigned char)(w >> 8);
        *buf++ = (unsigned char)w;
    }
    return 0;
}

/* Sets a big number to one 64-bit value. Out: 0, or 0x100 when memory runs out. Runs during the DNAS check, inside
   the RSA sums.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int CMP_CMPWordToCMPInt(unsigned long word, CMPInt *x)
{
    if (x->allocated <= 0) {
        int rc = CMP_reallocNoCopy(2, x);
        if (rc != 0)
            return rc;
    }
    x->value[0] = word;
    x->length = 1;
    return 0;
}

/* Sets a big number to 2 to a given power (bits). Out: 0, 0x104 for a power below 0, or 0x100 when memory runs out.
   Not built into the game: INSDNAS has no function tied to this name yet.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int CMP_PowerOfTwo(int bits, CMPInt *out)
{
    int wordIndex, bitOffset;

    if (bits < 0)
        return 0x104;

    wordIndex = bits / 64;
    bitOffset = bits % 64;

    if (out->allocated < wordIndex + 1) {
        int rc = CMP_reallocNoCopy(wordIndex + 2, out);
        if (rc != 0)
            return rc;
    }

    out->length = wordIndex + 1;
    T_memset(out->value, 0, wordIndex * sizeof(unsigned long));
    out->value[wordIndex] = 1UL << bitOffset;
    return 0;
}
