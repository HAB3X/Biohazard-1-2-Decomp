// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (rsa_obj.c). */
#define rsa_default_meth_hook D_00718718
/* SSL-C: the RSA of the fork keeps its key as an R_EITEMS list and its method as a PK_METH;
 * pk_ctx is created on first use, under the lock. */
/* ---- costruttore/distruttore reali ---- */

#include <stdio.h>
#include "openbn/sslc-2.1.0/crypto/cryptlib.h"
#include "openbn/rcom-1.1.0/r_eitems.h"
#include "openbn/rcom-1.1.0/pk_int.h"
#include "openbn/sslc-2.1.0/crypto/rsa/rsa.h"
#include "openbn/rcom-1.1.0/rsa_int.h"

extern PK_METH *(*rsa_default_meth_hook)(void);

// src: OPENBN ref/sslc-2.1.0/crypto/rsa/rsa_obj.c RSA_new
RSA *RSA_new(void) {
    return RSA_new_meth((*rsa_default_meth_hook)());
}

// src: OPENBN ref/sslc-2.1.0/crypto/rsa/rsa_obj.c RSA_set_default_meth
void RSA_set_default_meth(PK_METH *(*fn)(void)) {
    rsa_default_meth_hook = fn;
}

/* ---- accessor eitems ---- */
// src: OPENBN ref/sslc-2.1.0/crypto/rsa/rsa_obj.c RSA_get
int RSA_get(RSA *r, int component, unsigned char **data, int *len) {
    int result = 0;
    R_EITEM *item;

    result = R_EITEMS_find_item(r->eitems, 16, component, 0, &item, 0);
    if (item != 0) {
        if (data != 0)
            *data = item->data;
        if (len != 0)
            *len = item->length;
        return 0;
    } else {
        if (data != 0)
            *data = 0;
        if (len != 0)
            *len = 0;
        return 0;
    }
}

// src: OPENBN ref/sslc-2.1.0/crypto/rsa/rsa_obj.c RSA_size
int RSA_size(RSA *r) {
    int result = 0;
    R_EITEM *item = 0;
    int index = 0;

    R_EITEMS_find_item(r->eitems, 16, 16, &index, &item, 0);
    if (item != 0) {
        result = item->length;
        if (item->data[0] == 0)
            result -= 1;
    }
    return result;
}
