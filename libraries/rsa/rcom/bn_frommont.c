// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > bn_frommont.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (bn_frommont.c). bn_from_montgomery_words: the
   Montgomery reduction of RCOM on word arrays. r (2 * nl words, a * b) is reduced in place with the modulus np and n0,
   carrying one word across the steps; the result goes to rp, minus np when it is not smaller.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <stdio.h>
#include "ssl/crypto/cryptlib.h"
#include "ssl/crypto/bn/bn_lcl_2.h"

/* Takes a number out of "Montgomery form", working on the raw pieces. (Montgomery form is a way of holding numbers
   that makes repeated multiply-and-take-remainder sums much faster.) In: `rp`, where the answer goes; `r`, the number
   (twice the modulus's pieces long), changed in place; `np`, the modulus; `nl`, how many 64-bit pieces it has; `n0`,
   the helper value BN_MONT_CTX_set_word worked out.
   Name: from Monster Hunter's symbol table (the same code), which is RCOM's own name. The power sums and
   BN_mod_mul_montgomery call it at each step, while the game sets up a secure connection to the online servers.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/bn_frommont.c bn_from_montgomery_words
void bn_from_montgomery_words(rp, r, np, nl, n0) BN_ULONG *rp, *r, *np;
int nl;
BN_ULONG n0;
{
    BN_ULONG v;
    BN_ULONG c;
    BN_ULONG *ap, *bp;
    int i;

    c = 0;
    ap = r;
    bp = &(r[nl]);
    i = 0;
    while (i < nl) {
        v = bn_mul_add_words(ap, np, nl, (*ap * n0));
        v += c;
        c = (v < c);
        if ((*bp += v) < v) {
            c++;
        }
        ap++;
        bp++;
        i++;
    }

    i = nl - 1;
    if (!c) {
        if (ap[i] == np[i]) {
            while (i > 0) {
                if (ap[i] != np[i]) {
                    break;
                }
                i--;
            }
        }
        c = (ap[i] >= np[i]);
    }

    if (c) {
        bn_sub_words(rp, ap, np, nl);
    } else {
        for (i = 0; i < nl; i++) {
            rp[i] = ap[i];
        }
    }
}
