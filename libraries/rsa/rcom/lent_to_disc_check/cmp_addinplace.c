// cc: ee-gcc2.96 -O2 -G0 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > lent to disc check > cmp_addinplace.c */
/* NETDNAS.BIN: RSA RCOM 1.1.0 (BSAFE), the crypto component (cmp_addinplace.c).
   It runs during the DNAS check (Sony's online disc check, which runs before the game goes online).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

// src: OPENBN ref/rcom-1.1.0/cmp_addinplace.c
/*
 * CMP_AddInPlace.
 */

#include "rcom/cmp.h"
#include "rcom/bsafe.h"


/* Adds the first big number into the second, carrying as it goes and making the second longer when needed. Out: 0, or
   0x100 (out of memory).
   Name: RSA's, from open-bn (Sony's published BB Navigator source). Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
int CMP_AddInPlace(CMPInt *a, CMPInt *b)
{
    int alen;
    int i;
    unsigned long carry;
    unsigned long sum;
    unsigned long *bv;
    unsigned long *av;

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
