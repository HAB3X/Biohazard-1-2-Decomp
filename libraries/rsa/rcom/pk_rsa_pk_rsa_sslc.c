// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > pk_rsa_pk_rsa_sslc.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (pk_rsa.c).
   pk_rsa_sslc: dispatches the RSA method's operations: encryption, decryption, signing and verification.
   It runs when the game opens a secure connection (a scrambled link to its online servers).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/bn_me.h"
#include "rcom/pk_rsa_impl.h"

/* The RSA record's one entry for all its operations, by number: 1 or 10 sign or private scramble, 2 private unscramble,
   3 public scramble, 4 public unscramble, 9 check a signature. Out: the operation's answer, or 2 for an unknown number.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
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
