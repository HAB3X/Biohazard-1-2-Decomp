// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 2 ONLY | libraries > rsa > rcom > copy in insdnas > cmp_addinplace.c */
/* INSDNAS.BIN, File 2's DNAS installer: RSA's RCOM 1.1.0 crypto library, its big-number code (CMP): adding one big
   number into another. The DNAS check (Sony's disc and network check, run before File 2 goes online) uses it inside
   the RSA sums; the player sees only the check's progress. Names are RSA's, from the RCOM 1.1.0 source in open-bn
   (the published source of Sony's BB Navigator). Words such as big number and piece are explained in
   libraries/README.md.
   Games: File 2 only.
   Versions: Japanese. */

// src: OPENBN ref/rcom-1.1.0/cmp_addinplace.c

#include "rcom/cmp.h"
#include "rcom/bsafe.h"

/* Adds the first big number into the second, carrying as it goes and making the second longer when needed. Out: 0,
   or 0x100 when memory runs out. Runs during the DNAS check, inside the RSA sums.
   Name: RSA's, from the RCOM source in open-bn.
   Games: File 2 only.
   Versions: Japanese. */
int CMP_AddInPlace(CMPInt *a, CMPInt *b)
{
    int alen;
    int i;
    unsigned long carry;
    unsigned long sum;
    unsigned long *bv;
    unsigned long *av;

    /* A shorter second number: make room and fill its new top pieces with 0. */
    if (b->length < a->length) {
        int oldlen;

        alen = a->length;
        i = alen;
        if (b->allocated < i) {
            int rc = CMP_realloc(i + 1, b);
            if (rc != 0)
                return rc;
        }
        oldlen = b->length;
        T_memset(b->value + oldlen, 0, (alen - oldlen) * sizeof(unsigned long));
        b->length = alen;
    }

    bv = b->value;
    av = a->value;
    carry = 0;
    i = 0;
    /* Add the first number's pieces in, noting each carry. */
    if (a->length > 0) {
        do {
            sum = bv[0] + av[0];
            bv[0] = sum + carry;
            if (sum < av[0] || bv[0] < sum)
                carry = 1;
            else
                carry = 0;
            i++;
            bv++;
            av++;
        } while (i < a->length);
    }
    if (carry == 0)
        return 0;

    /* Carry 1 up the rest of the second number until a piece does not wrap round to 0. */
    while (i < b->length) {
        bv[0] = bv[0] + carry;
        carry = (bv[0] == 0);
        if (carry == 0)
            break;
        i++;
        bv++;
    }
    if (carry == 0)
        return 0;

    /* Carried past the top: add a piece worth 1. */
    i = b->length + 1;
    if (b->allocated < i) {
        int rc = CMP_realloc(i, b);
        if (rc != 0)
            return rc;
    }
    b->value[i - 1] = 1;
    b->length = i;
    return 0;
}
