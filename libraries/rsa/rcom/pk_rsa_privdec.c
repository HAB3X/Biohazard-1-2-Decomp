// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > pk_rsa_privdec.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (pk_rsa_privdec.c).
   pk_rsa_private_decrypt_sslc: the private key operation by CRT and the removal of the padding.
   It runs when the game opens a secure connection (a scrambled link to its online servers).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/pk_rsa_impl.h"
#include "rcom/bn_me.h"

/* Unscrambles with the RSA private key: the power sum through the fast method, then the filling is taken off. This is
   how the secret sent by the other side is recovered. Out: 0, or an error.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/pk_rsa_privdec.c pk_rsa_private_decrypt_sslc
int pk_rsa_private_decrypt_sslc(PK_CTX *ctxArg, int op, void *outBuf, int *outLenPtr, int bufCap, void *in, int inLen,
                                int padFlags) {
    int ret;
    RsaImpl *rsa;
    int modLen;
    int tmp;
    BIGNUM bnIn;
    BIGNUM bnOut;

    ret = 1;

    if (op != 2) {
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
        ret = 3;
        goto done;
    }

    BN_bin2bn(in, inLen, &bnIn);

    if ((tmp = pk_rsa_crt_sslc(&bnOut, &bnIn, rsa)) != 0) {
        goto done;
    }

    tmp = BN_bn2bin(&bnOut, outBuf);

    tmp = rsa->padMeth->privUnpadFn(outBuf, &modLen, outBuf, tmp, modLen, padFlags);
    if (tmp != 0) {
        goto done;
    }
    *outLenPtr = modLen;
    ret = 0;

done:
    BN_free(&bnOut);
    BN_free(&bnIn);

    return ret;
}
