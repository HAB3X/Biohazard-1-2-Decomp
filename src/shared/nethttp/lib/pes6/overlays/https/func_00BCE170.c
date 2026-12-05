// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol: SSL_get_ciphers.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCE170.c. */

#include "pes6/m2c.h"
#include "nethttp/sslc/ssl_obj.h"

// src: PES6 src/overlays/https/func_00BCE170.c func_00BCE170
s32 SSL_get_ciphers(void *arg0) {
    s32 var_v0;
    void *temp_a0;

    if ((arg0 == NULL) || (var_v0 = ((SslcConn *)arg0)->cipher_list, (var_v0 == 0))) {
        temp_a0 = ((SslcConn *)arg0)->ctx;
        var_v0 = 0;
        if (temp_a0 != NULL) {
            var_v0 = ((SslcSslCtx *)temp_a0)->cipher_list;
        }
    }
    return var_v0;
}
