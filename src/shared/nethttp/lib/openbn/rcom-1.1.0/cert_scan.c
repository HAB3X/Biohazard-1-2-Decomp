// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (cert.c). The SSLCERT layer of SSL-C: a table of
   methods over the X509 functions and the private keys, filled by SSLCERT_normal_setup through SSLCERT_set_field, and
   the trampolines that call them. A trampoline with an empty slot reports ERR_put_error(26, function, 14) and returns 0
   unless noted. */

#include <stdio.h>
#include <string.h>
#include "openbn/sslc-2.1.0/crypto/err/err.h"
#include "openbn/rcom-1.1.0/sslcert.h"
