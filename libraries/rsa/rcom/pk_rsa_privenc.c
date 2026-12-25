// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > pk_rsa_privenc.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (pk_rsa_privenc.c).
   It runs when the game opens a secure connection (a scrambled link to its online servers).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/pk_rsa_impl.h"
#include "rcom/bn_me.h"

/* Signs with the RSA private key: builds the filled-out block, does the private power sum through the fast method, and
   writes the answer with zeros in front to the key's length. Out: 0, or an error.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/pk_rsa_privenc.c pk_rsa_private_encrypt_sslc
int pk_rsa_private_encrypt_sslc(PK_CTX *ctxArg, int op, void *outBuf, int *outLenPtr, int bufCap, void *in, int inLen,
                                int padFlags) {
    int ret;
    RsaImpl *rsa;
    int modLen;
    int tmp;
    int n;
    BIGNUM bnIn;
    BIGNUM bnOut;

    ret = 1;

    if (op != 1 && op != 10) {
        return 2;
    }

    BN_init(&bnIn);
    BN_init(&bnOut);

    rsa = ctxArg->impl;

    modLen = (BN_num_bits(&rsa->n) + 7) / 8;

    if ((unsigned int)bufCap < (unsigned int)modLen) {
        ret = 1;
        goto done;
    }

    if ((tmp = rsa->padMeth->signFn(rsa->rng, outBuf, modLen, in, inLen, padFlags)) != 0) {
        goto done;
    }

    BN_bin2bn(outBuf, modLen, &bnIn);

    if ((tmp = pk_rsa_crt_sslc(&bnOut, &bnIn, rsa)) != 0) {
        goto done;
    }

    n = (BN_num_bits(&bnOut) + 7) / 8;
    if (n > modLen) {
        goto done;
    }

    tmp = BN_bn2bin(&bnOut, (char *)outBuf + (modLen - n));

    n = 0;
    while (n < modLen - tmp) {
        ((unsigned char *)outBuf)[n] = 0;
        n = n + 1;
    }

    *outLenPtr = modLen;
    ret = 0;

done:
    BN_free(&bnOut);
    BN_free(&bnIn);

    return ret;
}
