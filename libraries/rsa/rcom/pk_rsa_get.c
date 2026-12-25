// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > pk_rsa_get.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (pk_rsa_get.c).
   pk_rsa_get: the RSA method's properties: the exponentiation method's name and the modulus length.
   It runs when the game opens a secure connection (a scrambled link to its online servers).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "rcom/pk_rsa_impl.h"
#include "rcom/bn_me.h"

/* The text "-", given when there is no power-sum method; the address name is all the tree has. */
extern char D_0071D408[];

/* Gives a detail of an RSA record, by number: 258 the name of a power-sum method (of the whole key, or of one secret
   prime; "-" for none); 259 the key's size in bytes. Out: 0, or 2 for an unknown detail.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/pk_rsa_get.c pk_rsa_get
int pk_rsa_get(PK_CTX *ctxArg, int type, int which, void *out) {
    RsaImpl *rsa;
    void *ptr;
    void *outPtr;

    rsa = ctxArg->impl;

    if (type == 258) {
        if (which == 0) {
            ptr = rsa->modExpCtx;
        } else {
            if (which > rsa->primeCount) {
                which = rsa->primeCount;
            }
            if (rsa->primeCtxs == 0) {
                ptr = 0;
            } else {
                ptr = rsa->primeCtxs[which - 1];
            }
        }

        if (ptr == 0 || ((BN_ME_CTX *)ptr)->meth == 0) {
            *(void **)out = D_0071D408 /* "-" */;
        } else {
            *(void **)out = ((BN_ME_CTX *)ptr)->meth->name;
        }
        return 0;
    } else {
        if (type == 259) {
            outPtr = out;
            *(int *)outPtr = (BN_num_bits(&rsa->n) + 7) / 8;
            return 0;
        }
    }
    return 2;
}
