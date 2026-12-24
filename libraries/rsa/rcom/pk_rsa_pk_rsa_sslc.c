// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > pk_rsa_pk_rsa_sslc.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (pk_rsa.c).
   pk_rsa_sslc: dispatches the RSA method's operations: encryption, decryption, signing and verification.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/bn_me.h"
#include "rcom/pk_rsa_impl.h"

/* The RSA record's one entry for all its operations, by number: sign or private scramble, private unscramble, public
   scramble, public unscramble, check a signature. Out: the operation's answer, or 2 for an unknown number.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/pk_rsa.c pk_rsa_sslc
int pk_rsa_sslc(PK_CTX *ctxArg, int op, void *outBuf, int *outLenPtr, int bufCap, void *in, int inLen, int padFlags) {
    switch (op) {
    case 1:
    case 10:
        return pk_rsa_private_encrypt_sslc(ctxArg, op, outBuf, outLenPtr, bufCap, in, inLen, padFlags);
    case 4:
        return pk_rsa_public_decrypt_sslc(ctxArg, op, outBuf, outLenPtr, bufCap, in, inLen, padFlags);
    case 2:
        return pk_rsa_private_decrypt_sslc(ctxArg, op, outBuf, outLenPtr, bufCap, in, inLen, padFlags);
    case 3:
        return pk_rsa_public_encrypt_sslc(ctxArg, op, outBuf, outLenPtr, bufCap, in, inLen, padFlags);
    case 9:
        return pk_rsa_verify(ctxArg, op, outBuf, outLenPtr, bufCap, (unsigned char *)in, inLen, padFlags);
    default:
        return 2;
    }
}
