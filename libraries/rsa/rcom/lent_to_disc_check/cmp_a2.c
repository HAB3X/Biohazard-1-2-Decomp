// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > cmp_a2.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (cmp_a2.c).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/cmp_a2.c
/*
 * The CMP_* big numbers of BSAFE: conversion from and to octet strings, word and power-of-two
 * setters, and the bit and parity tests. A CMPInt is {allocated, length, value}, the words least
 * significant first; the functions return a status and their result through out parameters.
 */

#include "rcom/cmp.h"
#include "rcom/bsafe.h"


/* Reads a number stored as bytes, highest byte first (the way keys are stored), into a big number. Out: 0; 0x102 for
   no bytes; an error when memory runs out.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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
    i = fullWords * 8;
    if (i < (int)len) {
        rem = (int)len - i;
        *v = p[0];
        for (j = 1; j < rem; j++)
            *v |= (unsigned long)p[-j] << (j * 8);
    }
    while (x->value[x->length - 1] == 0 && x->length >= 2)
        x->length--;
    return 0;
}

/* Writes a big number out as bytes, highest first, to an exact length: a shorter number gets zeros in front. Out: 0;
   0x10C when it does not fit.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

/* Writes a big number out as bytes, highest first, with no zero bytes in front. Out: 0; 0x105 when the memory is too
   small; 0x104 for a number that is not in proper form.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

    *outLen = nbytes;
    i = 3;
    p = (unsigned long *)((unsigned char *)x->value + (nbytes - 4));
    w = *p;
    p--;
    byte = (unsigned char)(w >> 24);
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

/* Sets a big number to one 64-bit value. Out: 0, or an error when memory runs out.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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

/* Sets a big number to 2 to a given power. Out: 0; 0x104 for a negative power; an error when memory runs out.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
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
