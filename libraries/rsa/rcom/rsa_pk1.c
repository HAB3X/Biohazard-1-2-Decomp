// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > rsa_pk1.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (rsa_pk1.c). rsa_padding_add_pkcs1_type_1: PKCS #1
   block type 1 (00 01 FF..FF 00 message), for signatures. The first argument is not used.
   It runs when the game opens a secure connection (a scrambled link to its online servers).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include <string.h>

/* Fills data out to a full RSA block the way signatures do: a 0 byte and a 1 byte, then bytes of 255 (0xFF, all bits
   1), then a 0 byte, then the data. Out: 0, or 1 when the data is too long.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/rsa_pk1.c rsa_padding_add_pkcs1_type_1
int rsa_padding_add_pkcs1_type_1(void *rsa, unsigned char *to, int tlen, unsigned char *from, int flen) {
    unsigned char *p;
    int padlen;
    int j;

    if (tlen < flen + 11) {
        return 1;
    }

    p = to + tlen - flen;
    for (j = flen - 1; j >= 0; j--) {
        p[j] = from[j];
    }

    p = to;
    *(p++) = 0;
    *(p++) = 1;
    padlen = tlen - 3 - flen;
    memset(p, 0xff, padlen);
    p[padlen] = 0;
    return 0;
}
