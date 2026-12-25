// cc: ee-gcc2.9-991111 -O2 -G0 -mlong32 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > pk_rsa_init.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (pk_rsa_init.c).
   pk_rsa_sslc_init: builds the RSA implementation record from the value list: the factors and their exponentiation
   contexts for the private key, and the modulus and public exponent.
   It runs when the game opens a secure connection (a scrambled link to its online servers).
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the donor headers' and sources' names for these */
#define g_rsa_full_types D_007185C8
#define g_rsa_min_types D_007185E8
#include "rcom/pk_rsa_impl.h"
#include "rcom/bn_me.h"
#include "rcom/r_eitems.h"
#include "rcom/r_eitem.h"

extern int g_rsa_full_types[8];

extern int g_rsa_min_types[3];

// src: OPENBN ref/rcom-1.1.0/pk_rsa_init.c pk_rsa_sslc_init
#line 25

/* Sets a PK record up for RSA from a list of named values: the modulus, the exponents and, for a private key, each
   secret prime with its helpers; a power-sum working record is prepared for each. Out: 0, or an error.
   @bug: when there is no memory for the list of working records, the memory already taken for the primes is never
   freed; and several values are used without checking that they were found.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/pk_rsa_init.c pk_rsa_sslc_init
int pk_rsa_sslc_init(PK_CTX *ctxArg, void *eitems, int unused3, int unused4) {
    R_EITEM *item;
    RsaImpl *rsa;
    int count;
    int i;
    int n;
    int ret;
    BIGNUM *primes;
    void **primeCtxs;
    BN_CTX *ctx;

    n = 0;
    ret = 1;
    primes = 0;
    primeCtxs = 0;
    ctx = 0;

    rsa = ctxArg->impl;
    if (rsa != 0) {
        pk_rsa_sslc_cleanup(ctxArg);
    }

    rsa = (RsaImpl *)R_malloc(92);
    if (rsa == 0) {
        return 1;
    }

    memset(rsa, 0, 92);
    ctxArg->impl = rsa;

    i = 0;
    ctxArg->flags = ctxArg->flags & ~5;

    if (R_EITEMS_check_list(eitems, 16, g_rsa_full_types) == 0) {
        ctxArg->flags = ctxArg->flags | 4;
        i = 1;
    }
    if (R_EITEMS_check_list(eitems, 16, g_rsa_min_types) == 0) {
        ctxArg->flags = ctxArg->flags | 1;
        i = 1;
    }
    if (i == 0) {
        return 4;
    }

    rsa->padMeth = ctxArg->methods->padding;

    i = 0;
    R_EITEMS_find_item(eitems, 1, 2, &i, &item, 4);
    rsa->rng = (item != 0) ? item->data : 0;

    R_EITEMS_find_item(eitems, 1, 3, &i, &item, 4);
    rsa->surrender = (int)((item != 0) ? item->data : 0);

    if ((ctx = BN_CTX_new()) == 0) {
        goto done;
    }

    ctx->surrender = rsa->surrender;

    if (ctxArg->flags & 4) {
        i = 0;
        R_EITEMS_find_item(eitems, 16, 1, &i, &item, 4);
        if (item == 0) {
            ret = 2;
            goto done;
        }

        count = item->length;
        rsa->primeCount = count;

        if ((primes = (BIGNUM *)R_malloc(count * 60)) == 0) {
            goto done;
        }

        for (i = 0; i < count * 3; i++) {
            BN_init(&primes[i]);
        }

        if ((primeCtxs = (void **)R_malloc(count * 4)) == 0) {
            goto done;
        }

        rsa->primeCtxs = primeCtxs;

        for (i = 0; i < count; i++) {
            BN_ME_CTX_new(0, &primeCtxs[i]);
        }

        rsa->primes = primes;

        R_EITEMS_find_item(eitems, 16, 18, &i, &item, 4);
        BN_bin2bn(item->data, item->length, &rsa->d);

        i = 0;
        while (i < count) {
            R_EITEMS_find_item(eitems, 16, i * 3 + 19, &n, &item, 4);
            BN_bin2bn(item->data, item->length, &primes[i * 3]);

            R_EITEMS_find_item(eitems, 16, i * 3 + 20, &n, &item, 4);
            if (item == 0) {
                goto done;
            }
            BN_bin2bn(item->data, item->length, &primes[i * 3 + 1]);

            if (i != 0) {
                R_EITEMS_find_item(eitems, 16, i * 3 + 21, &n, &item, 4);
                if (item == 0) {
                    goto done;
                }
                BN_bin2bn(item->data, item->length, &primes[i * 3 + 2]);
            }

            if (BN_ME_CTX_set(primeCtxs[i], &primes[i * 3], 1, 0, ctx) != 0) {
                goto done;
            }
            if (BN_ME_CTX_set(primeCtxs[i], &primes[i * 3 + 1], 3, 0, ctx) != 0) {
                goto done;
            }

            i = i + 1;
        }
    }

    i = 0;
    R_EITEMS_find_item(eitems, 16, 16, &i, &item, 4);
    BN_bin2bn(item->data, item->length, &rsa->n);

    if (ctxArg->flags & 1) {
        R_EITEMS_find_item(eitems, 16, 17, &i, &item, 4);
        if (item == 0) {
            goto done;
        }

        BN_bin2bn(item->data, item->length, &rsa->e);

        BN_ME_CTX_new(0, &rsa->modExpCtx);

        if (BN_ME_CTX_set(rsa->modExpCtx, &rsa->n, 1, 0, ctx) != 0) {
            goto done;
        }

        if (BN_ME_CTX_set(rsa->modExpCtx, &rsa->e, 3, 0, ctx) != 0) {
            goto done;
        }
    }

    ret = 0;

done:
    if (ctx != 0) {
        BN_CTX_free(ctx);
    }

    return ret;
}
