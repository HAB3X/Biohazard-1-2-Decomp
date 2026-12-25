// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > sslc_globals.c */
/* NETHTTP.BIN: functions of RSA SSL-C 2.1.0 and RCOM that keep their state in the libraries' global data instead of
   the statics of the donor sources. Only the members used here are declared.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/common_global.h"

/* SSL-C's global data (get_sslc_global). */
struct SslGlobal {
    /* 0x00 */ char unk00[0x10];
    /* 0x10 */ char ssl3_enc[1];
};

/* A method table whose member at 0x54 points into the global data once it is set up. */
struct SslMethodData {
    /* 0x00 */ char unk00[0x54];
    /* 0x54 */ void *unk54;
};

/* A modular exponentiation method; a context of it starts with a pointer to it. */
struct BnMeMeth {
    /* 0x00 */ char unk00[0x10];
    /* 0x10 */ int (*construct)(struct BnMeMeth *, void **);
    /* 0x14 */ void *destroy;
    /* 0x18 */ int (*set)(void *ctx, void *mod, int mode, int flags, void *extra);
};

struct BnMeCtx {
    /* 0x00 */ struct BnMeMeth *meth;
};

struct SslGlobal *get_sslc_global(void);

void ERR_put_error(int lib, int func, int reason, const char *file, int line);

int BN_num_bits(void *a);

void *BN_bnme_get(int bits, int flags);

void *DSA_new_internal(void);

void DSA_free_internal(void *);

extern struct SslMethodData SSLv23_data;

extern struct SslMethodData D_00718B60;

/* Makes an empty DSA key record, through the installed function. Out: the record, or 0 with an error noted when DSA
   is not installed.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by d2i_DSAPrivateKey,
   d2i_DSAPublicKey and d2i_DSAparams.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/rsa/pk_default.c DSA_new
void *DSA_new(void) {
    void *(*create)(void) = get_common_global()->dsa_new;

    if (create == 0) { /* not installed: note error 10 (the DSA part), step 104, reason 14 */
        ERR_put_error(10, 104, 14, 0, 0);
        return 0;
    }
    return create();
}

/* Installs the library's own DSA make and free functions in the shared settings, and clears the size, sign,
   sign-setup, verify and parameter-copy entries (the copy entry too); SSL_enable_DSA fills those in next. Out: 1.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by SSL_enable_DSA.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/dsa/dsa_set_hooks.c DSA_enable_default_method
int DSA_enable_default_method(void) {
    struct CommonGlobal *g = get_common_global();

    g->dsa_new = DSA_new_internal;
    g->dsa_free = DSA_free_internal;
    g->dsa_size = 0;
    g->dsa_sign_setup = 0;
    g->dsa_sign = 0;
    g->dsa_verify = 0;
    g->dsa_params_dup = 0;
    return 1;
}

/* Makes a working record (a block of memory holding one sum's settings) for "raise to a power, keep the
   remainder" sums on very big numbers: the sums RSA and Diffie-Hellman keys are built on, used when the game checks
   the server's identity. It uses the given set of methods or the installed default. Out: the record, or 0 on
   failure.
   Name: from RSA's RCOM 1.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by pk_dh_sslc_init and
   pk_rsa_sslc_init.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/bn_me_ctx.c BN_ME_CTX_new
void *BN_ME_CTX_new(struct BnMeMeth *meth, void **out) {
    struct BnMeMeth *(*make_default)(void) = get_common_global()->bn_me_default;
    void *dummy;

    /* No place to put the answer: use a spare one. No methods given: use the default. */
    if (out == 0) {
        out = &dummy;
    }
    if (meth == 0) {
        meth = make_default();
    }
    /* Let the methods make the record (not 0 is a failure). */
    if (meth->construct(meth, out) != 0) {
        return 0;
    }
    return *out;
}

/* Sets a "power, keep the remainder" working record (see BN_ME_CTX_new) up for its modulus: the number each sum's
   remainder is taken after dividing by. When `mode` is 1, the record has methods and the 1 mark of `flags` is clear,
   it first picks the methods again from the list of kind 2 by the modulus's size in bits (the default when none
   fits); other values keep the methods. `mode`, `flags` and `extra` then go on to the methods. Out: the methods'
   answer (0 is success).
   Name: from RSA's RCOM 1.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by pk_dh_sslc_init and
   pk_rsa_sslc_init.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/bn_me_ctx.c BN_ME_CTX_set
int BN_ME_CTX_set(struct BnMeCtx *ctx, void *mod, int mode, int flags, void *extra) {
    struct BnMeMeth *(*make_default)(void) = get_common_global()->bn_me_default;
    struct BnMeMeth *(*getter)(void);

    if (mode == 1 && ctx->meth != 0 && !(flags & 1)) {
        getter = (struct BnMeMeth * (*)(void)) BN_bnme_get(BN_num_bits(mod), 2);
        if (getter != 0) {
            ctx->meth = getter();
        } else {
            ctx->meth = make_default();
        }
    }
    return ctx->meth->set(ctx, mod, mode, flags, extra);
}

/* Fills in the "any version" function table (SSLv23_data) on first use: its entry for the SSL 3 scrambling steps
   (still named unk54) gets the shared settings' one when empty.
   Name: worked out from what it does. Used by the game's secure (HTTPS) online link and the DNAS check (Sony's
   online disc check); called by sslv23_base_method.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void ssl23_data_init(void) {
    struct SslGlobal *g = get_sslc_global();

    if (SSLv23_data.unk54 == 0) {
        SSLv23_data.unk54 = g->ssl3_enc;
    }
}

/* Fills in the SSL 2 function table (still named by its address, D_00718B60) on first use: its entry for the SSL 3
   scrambling steps (still named unk54) gets the shared settings' one when empty.
   Name: worked out from what it does. Used by the game's secure (HTTPS) online link and the DNAS check (Sony's
   online disc check); called by sslv2_base_method.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
void ssl2_data_init(void) {
    struct SslGlobal *g = get_sslc_global();

    if (D_00718B60.unk54 == 0) {
        D_00718B60.unk54 = g->ssl3_enc;
    }
}
