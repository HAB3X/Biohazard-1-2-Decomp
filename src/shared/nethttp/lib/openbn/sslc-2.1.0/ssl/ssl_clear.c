// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol (ssl_clear.c). */
/*
 * SSL_clear and ssl_clear_internal: SSL_clear is a wrapper of ssl_clear_internal in SSL-C.
 */

#include <stdio.h>
#include "openbn/sslc-2.1.0/crypto/objects/objects.h"
#include "openbn/sslc-2.1.0/crypto/lhash/lhash.h"
#include "openbn/sslc-2.1.0/ssl/ssl_locl.h"

// src: OPENBN ref/sslc-2.1.0/ssl/ssl_clear.c SSL_clear
int SSL_clear(s)
SSL *s; {
    return(ssl_clear_internal(s,0));
    }
