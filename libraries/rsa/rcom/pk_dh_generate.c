// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing -Iinclude/nethttp/posix -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > pk_dh_generate.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (pk_dh_generate.c).
   pk_dh_sslc_generate_key: picks a private value and computes the public one.
   It runs when the game opens a secure connection (a scrambled link to its online servers).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/rcom-1.1.0/pk_dh_impl.h"

/* Makes this side's Diffie-Hellman values: a random secret, and the base raised to it (remainder taken by the prime) as
   the public value. Out: 0, or an error.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/pk_dh_generate.c pk_dh_sslc_generate_key
int pk_dh_sslc_generate_key(PK_CTX *ctxArg, int op, void *unusedA, int flags) {
    int ret;
    DhImpl *dh;
    BN_CTX *ctx;

    ret = 1;
    ctx = 0;

    if (op != 5) {
        return 2;
    }

    if ((ctx = BN_CTX_new()) == 0) {
        return 1;
    }

    dh = ctxArg->impl;

    if (!(dh->flags & 0x1)) {
        ret = 3;
        goto done;
    }

    if (dh->rng == 0) {
        ret = 4;
        goto done;
    }

    if (!(flags & 1) || !(dh->flags & 0x4)) {
        BN_rand(&dh->privKey, dh->rng, dh->privBits, 1, 0);
    }

    ret = BN_ME_CTX_mod_exp(dh->modExpCtx, &dh->pubKey, &dh->g, &dh->privKey, 0, ctx);
    if (ret != 0) {
    } else {
        dh->flags = dh->flags | 0x6;
        ret = 0;
    }

done:
    if (ctx != 0) {
        BN_CTX_free(ctx);
    }

    return ret;
}
