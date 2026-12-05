// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (pk_rsa.c). */
/*
 * pk_rsa_sslc: the operations of the RSA implementation behind the RSA PK_METH.
 */
/* The opFn of the RSA method: 1 (private encrypt) and 10 (sign) go to
 * pk_rsa_private_encrypt_sslc, 2 to pk_rsa_private_decrypt_sslc, 3 to pk_rsa_public_encrypt_sslc,
 * 4 to pk_rsa_public_decrypt_sslc, 9 to pk_rsa_verify, with all the arguments; the others return 2. */

#include "openbn/rcom-1.1.0/bn_me.h"

#include "openbn/rcom-1.1.0/pk_rsa_impl.h"
