// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol: ssl_free_wbio_buffer.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCF1A8.c. */

#include "pes6/m2c.h"
#include "nethttp/sslc/ssl_obj.h"

extern void BIO_free(s32);

s32 BIO_pop(s32);

// src: PES6 src/overlays/https/func_00BCF1A8.c func_00BCF1A8
void ssl_free_wbio_buffer(void *arg0) {
    s32 temp_a0;
    s32 temp_v0;

    temp_a0 = ((SslcConn *)arg0)->bbio;
    if (temp_a0 != 0) {
        if (temp_a0 == ((SslcConn *)arg0)->wbio) {
            temp_v0 = BIO_pop(temp_a0);
            if (temp_v0 != 0) {
                ((SslcConn *)arg0)->wbio = temp_v0;
            }
        }
        BIO_free(((SslcConn *)arg0)->bbio);
        ((SslcConn *)arg0)->bbio = 0;
    }
}
