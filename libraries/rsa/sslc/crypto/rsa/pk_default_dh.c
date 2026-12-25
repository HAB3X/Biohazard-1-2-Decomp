// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > crypto > rsa > pk_default_dh.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, its crypto library (pk_default_dh.c).
   DH_new and DH_set_default_meth: new objects take the method the installed hook returns.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the donor headers' and sources' names for these */
#define dh_default_meth_hook D_00716780
#include <stdio.h>
#include "rcom/pk_int.h"
#include "ssl/crypto/dh/dh.h"

extern PK_METH *(*dh_default_meth_hook)(void);

/* Makes an empty Diffie-Hellman key record with the standard set of methods.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/rsa/pk_default_dh.c DH_new
DH *DH_new(void) {
    return DH_new_meth((*dh_default_meth_hook)());
}

/* Sets the function that supplies the standard Diffie-Hellman methods.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/sslc-2.1.0/crypto/rsa/pk_default_dh.c DH_set_default_meth
void DH_set_default_meth(PK_METH *(*fn)(void)) {
    dh_default_meth_hook = fn;
}
