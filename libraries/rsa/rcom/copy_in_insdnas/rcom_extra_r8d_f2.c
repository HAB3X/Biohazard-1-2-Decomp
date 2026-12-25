// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > rcom_extra_r8d_f2.c */
/* INSDNAS.BIN, File 2's DNAS installer: the game's own copy of RSA's CMP_Add (the body is the library's own), a step
   of the big-number code. The DNAS check (Sony's disc and network check, run before File 2 goes online) uses it
   inside the RSA sums; the player sees only the check's progress. Words such as big number and piece are explained
   in libraries/README.md.
   Games: File 2 only.
   Versions: Japanese. */

#include "rcom/bsafe.h"
#include "rcom/cmp.h"

/* Adds two big numbers piece by piece, carrying as it goes; a carry out of the top makes the answer one piece
   longer. Out: 0, or 0x100 (256) when memory runs out. Runs during the DNAS check, inside the RSA sums.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
// src: OPENBN ref/rcom-1.1.0 CMP_Add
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
        bigV = a->value;
        bigLen = a->length;
        smallV = b->value;
        smallLen = b->length;
    } else {
        bigV = b->value;
        bigLen = b->length;
        smallV = a->value;
        smallLen = a->length;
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
