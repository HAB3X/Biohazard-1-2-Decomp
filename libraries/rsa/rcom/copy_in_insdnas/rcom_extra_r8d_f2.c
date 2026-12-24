// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > rcom_extra_r8d_f2.c */
/* insdnas: functions of the RSA RCOM library that the library list does not link. The bodies are the library's own.
   The words these comments use are explained in libraries/README.md.
   Games: File 2 only. Versions: Japanese. */

#include "rcom/bsafe.h"
#include "rcom/cmp.h"

// src: OPENBN ref/rcom-1.1.0 CMP_Add
/* Adds two big numbers piece by piece, carrying as it goes; a carry out of the top makes the answer one piece
   longer. Out: 0, or an error when memory runs out.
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

    if (dst->allocated < bigLen) {
        rc = CMP_reallocNoCopy(bigLen + 1, dst);
        if (rc != 0)
            return rc;
    }

    out = dst->value;
    carry = 0;
    i = 0;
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
