// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > pk_rsa_pubdec.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (pk_rsa_pubdec.c).
   pk_rsa_public_decrypt_sslc: the public key operation and the removal of the PKCS#1 padding.
   It runs when the game opens a secure connection (a scrambled link to its online servers).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/pk_rsa_impl.h"
#include "rcom/bn_me.h"

/* Unscrambles with the RSA public key: checks the lengths, does the power sum, and takes the signature filling off.
   This is how a certificate's signature is opened. Out: 0, or an error.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/pk_rsa_pubdec.c pk_rsa_public_decrypt_sslc
int pk_rsa_public_decrypt_sslc(PK_CTX *ctxArg, int op, void *outBuf, int *outLenPtr, int bufCap, void *in, int inLen,
                               int padFlags) {
    int ret;
    RsaImpl *rsa;
    int modLen;
    int decodedLen;
    BIGNUM bnIn;
    BIGNUM bnOut;
    BN_CTX *ctx;

    ret = 1;
    ctx = 0;

    if (op != 4 && op != 9) {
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
    if ((unsigned int)inLen > (unsigned int)modLen) {
        ret = 1;
        goto done;
    }

    if ((ctx = BN_CTX_new()) == 0) {
        goto done;
    }

    ctx->surrender = rsa->surrender;

    if (BN_bin2bn(in, inLen, &bnIn) == 0) {
        goto done;
    }

    ret = BN_ME_CTX_mod_exp(rsa->modExpCtx, &bnOut, &bnIn, 0, 0, ctx);
    if (ret != 0) {
        goto done;
    }

    decodedLen = BN_bn2bin(&bnOut, outBuf);
    if (decodedLen > modLen) {
        goto done;
    }

    if ((ret = rsa->padMeth->unpadFn(outBuf, outLenPtr, outBuf, decodedLen, modLen, padFlags)) != 0) {
        goto done;
    }
    ret = 0;

done:
    if (ctx != 0) {
        BN_CTX_free(ctx);
    }
    BN_free(&bnOut);
    BN_free(&bnIn);

    return ret;
}
