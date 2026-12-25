// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > pk_dh_compute.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (pk_dh_compute.c). pk_dh_sslc_compute_key,
   pk_dh_sslc_final and pk_dh_sslc_get.
   It runs when the game opens a secure connection (a scrambled link to its online servers).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/pk_dh_impl_2.h"

/* Gives this side's Diffie-Hellman public value as bytes, with zeros in front to make it as long as the prime.
   (Diffie-Hellman lets two sides agree on a shared secret over an open line: each sends a public value made from a
   secret of its own.) With no place to write to, it gives only the length. It does not check that the place given is
   big enough. Out: 0; 2 when asked for any operation but 8; 3 when there is no public value yet.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/pk_dh_compute.c pk_dh_sslc_final
int pk_dh_sslc_final(PK_CTX *ctxArg, int op, void *outBuf, int *outLenPtr) {
    DhImpl *dh;
    int pubLen;
    int padLen;
    int pLen;

    if (op != 8) {
        return 2;
    }

    dh = ctxArg->impl;
    if (!(dh->flags & 0x2)) {
        return 3;
    }

    pLen = (BN_num_bits(&dh->p) + 7) / 8;
    pubLen = (BN_num_bits(&dh->pubKey) + 7) / 8;
    padLen = pLen - pubLen;

    if (outBuf != 0) {
        if (padLen != 0) {
            memset(outBuf, 0, padLen);
        }
        *outLenPtr = BN_bn2bin(&dh->pubKey, (char *)outBuf + padLen) + padLen;
    } else {
        *outLenPtr = pubLen + padLen;
    }

    return 0;
}
