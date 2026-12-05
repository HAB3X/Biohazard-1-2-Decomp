// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (rsa_pk.c). */
/*
 * RSA_dup, RSA_flags and rsa_get_pk_ctx of the SSL-C fork.
 */
/* SSL-C: the RSA of the fork keeps its key as an R_EITEMS list and its method as a PK_METH;
 * pk_ctx is created on first use, under the lock. */
/* ---- costruttore/distruttore reali ---- */

#define RSA_PK_FILE "./pubkey/rsa/../../pubkey/rsa/rsa_pk.c"

#include <stdio.h>
#include "openbn/sslc-2.1.0/crypto/cryptlib.h"
#include "openbn/rcom-1.1.0/r_eitems.h"
#include "openbn/rcom-1.1.0/pk_int.h"
#include "openbn/sslc-2.1.0/crypto/rsa/rsa.h"
#include "openbn/rcom-1.1.0/rsa_int.h"

// src: OPENBN ref/sslc-2.1.0/crypto/rsa/rsa_pk.c RSA_flags
int RSA_flags(RSA *r) {
    return (r != 0) ? r->flags : 0;
}

extern char D_0071D808[];
/* match: the original's __FILE__ string stays in the game's data. */
#undef __FILE__
#define __FILE__ D_0071D808
// src: OPENBN ref/sslc-2.1.0/crypto/rsa/rsa_pk.c rsa_get_pk_ctx
void *rsa_get_pk_ctx(RSA *rsa) {
    void *ctx = 0;

    if (rsa->pk_ctx == 0) {
        R_lock_ctrl(9, 9, RSA_PK_FILE, 850);

        if (rsa->pk_ctx != 0) {
            ctx = rsa->pk_ctx;
        } else {
            ctx = PK_CTX_new();
            if (ctx == 0)
                ;
            else if (PK_CTX_set(ctx, rsa->meth, rsa->eitems, 0, 0) != 0) {
                PK_CTX_free(ctx);
                ctx = 0;
            } else {
                rsa->pk_ctx = ctx;
            }
        }

        R_lock_ctrl(10, 9, RSA_PK_FILE, 871);
    } else {
        ctx = rsa->pk_ctx;
    }
    return ctx;
}
