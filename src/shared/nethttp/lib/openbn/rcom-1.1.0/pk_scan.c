// cc: ee-gcc2.9-991111 -O2 -G0 -mlong32 -fno-strict-aliasing -Iinclude/newlib -Iinclude/gcc
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (pk.c). */
/*
 * The PK layer of RCOM: a public key context (PK_CTX) driven through a table of methods (PK_METH).
 * The operations share opFn with an opcode: 1 private encrypt, 3 public encrypt, 4 public decrypt,
 * 6 phase 2, 10 sign.
 */

#include "openbn/rcom-1.1.0/pk_int.h"

#include "openbn/rcom-1.1.0/r_eitem.h"
#include "openbn/rcom-1.1.0/r_eitems.h"

// src: OPENBN ref/rcom-1.1.0/pk.c PK_CTX_set
int PK_CTX_set(PK_CTX *ctxArg, PK_METH *methods, void *eitems, void *unused4, void *unused5) {
    ctxArg->methods = methods;
    return (*methods->initFn)(ctxArg, eitems, unused4, unused5);
}
