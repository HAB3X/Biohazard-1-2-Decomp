// cc: ee-gcc2.9-991111 -O2 -G0 -mlong32 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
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

// src: OPENBN ref/sslc-2.1.0/crypto/rsa/rsa_pk.c RSA_dup
#line 18
RSA *RSA_dup(RSA *r) {
    RSA *ret = 0;

    ret = RSA_new_meth(r->meth);
    if (ret == 0)
        goto err;

    if (!R_EITEMS_dup(ret->eitems, r->eitems, 18))
        goto err;

    if (r->extra_buf != 0) {
        ret->extra_buf = (RSA_EXTRA *)R_malloc(12);
        if (ret->extra_buf == 0)
            goto err;
        ret->extra_buf->unk_00 = r->extra_buf->unk_00;
        ret->extra_buf->unk_04 = r->extra_buf->unk_04;
        ret->extra_buf->unk_08 = r->extra_buf->unk_08;
    }
    return ret;

err:
    if (ret != 0)
        RSA_free(ret);
    return 0;
}
