// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > rsa_pk1_type2.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (rsa_pk1_type2.c).
   It runs when the game opens a secure connection (a scrambled link to its online servers).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/r_rand.h"

/* Fills data out to a full RSA block the way scrambling does: a 0 byte and a 2 byte, then random bytes that are never
   0, then a 0 byte, then the data. Out: 0, or an error.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/rsa_pk1_type2.c rsa_padding_add_pkcs1_type_2
int rsa_padding_add_pkcs1_type_2(void *rng, unsigned char *to, int tlen, unsigned char *from, int flen, int flags) {
    unsigned char *p;
    int padlen;
    int i;

    if (rng == 0) {
        return 2;
    }
    if (tlen < flen + 11) {
        return 1;
    }

    p = to + tlen - flen;
    for (i = flen - 1; i >= 0; i--) {
        p[i] = from[i];
    }

    p = to;
    *(p++) = 0;
    *(p++) = 2;
    padlen = tlen - 3 - flen;

    R_rand_bytes(rng, p, padlen);
    for (i = 0; i < padlen; i++) {
        if (p[i] == 0) {
            R_rand_bytes(rng, p + i, 1);
            i--;
        }
    }
    p[padlen] = 0;
    return 0;
}

/* Checks and removes scrambling-style filling from an RSA block; there must be at least 8 filling bytes before the 0
   byte that ends them. Out: 0, or 2 when the filling is wrong.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/rsa_pk1_type2.c rsa_padding_check_pkcs1_type_2
int rsa_padding_check_pkcs1_type_2(unsigned char *to, int *outlen, unsigned char *from, int flen, int num, int flags) {
    unsigned char *p;
    unsigned char *end;
    int i;

    if (flen >= num) {
        goto err;
    }
    if (flen < 10) {
        goto err;
    }

    p = from;
    end = from + flen;

    if (*p != 2) {
        goto err;
    }

    for (i = 1; i < flen; i++) {
        if (p[i] == 0) {
            break;
        }
    }

    if (i < 9) {
        goto err;
    }
    if (i == flen) {
        goto err;
    }

    p = p + (i + 1);

    *outlen = end - p;

    while (p != end) {
        *to++ = *p++;
    }

    return 0;

err:
    return 2;
}
