// cc: ee-gcc2.9-991111 -O2 -G0 -DNO_ERR -Iinclude/newlib -Iinclude/gcc
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (dh_meth_new.c). */
/*
 * DH_new_meth.
 */
/* The DH object of SSL-C: the key is an R_EITEMS list and the operations go through a PK_CTX that
 * DH_new_meth creates. */

#include <string.h>
#include <stdio.h>
#include "openbn/sslc-2.1.0/crypto/cryptlib.h"
#include "openbn/rcom-1.1.0/r_eitems.h"
#include "openbn/rcom-1.1.0/pk_int.h"
#include "openbn/sslc-2.1.0/crypto/dh/dh.h"
#include "openbn/rcom-1.1.0/r_rand.h"

// src: OPENBN ref/sslc-2.1.0/crypto/dh/dh_meth_new.c DH_new_meth
#line 16
DH *DH_new_meth(PK_METH *meth) {
    DH *ret;
    DH *result;

    ret = 0;
    result = 0;

    if (meth == 0) {
        ERR_PUT_error(5, 105, 14, __FILE__, __LINE__);
        return 0;
    } else if ((ret = (DH *)R_malloc(24)) == 0) {
        ERR_PUT_error(5, 105, 33, __FILE__, __LINE__);
        return 0;
    }

    memset(ret, 0, 24);
    ret->meth = meth;

    if ((ret->pk_ctx = PK_CTX_new()) == 0)
        goto cleanup;
    if ((ret->eitems = R_EITEMS_new()) == 0)
        goto cleanup;
    ret->references = 1;
    R_EITEMS_add(ret->eitems, 1, 2, 0, (int)R_rand_get_default(), 0, 0);
    result = ret;
    ret = 0;

cleanup:
    if (ret != 0) {
        if (ret->pk_ctx != 0)
            PK_CTX_free(ret->pk_ctx);
        if (ret->eitems != 0)
            R_EITEMS_free(ret->eitems);
        R_free(ret);
    }
    return result;
}
