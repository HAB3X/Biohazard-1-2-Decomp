// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol: SSL_shutdown.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCDDA0.c. */

#include "pes6/m2c.h"
#include "nethttp/sslc/ssl_obj.h"

extern s32 SSL_state(void *);

// src: PES6 src/overlays/https/func_00BCDDA0.c func_00BCDDA0
u32 SSL_shutdown(s32 arg0) {
    if (arg0 != 0) {
        if (!(SSL_state((void *)arg0) & 0x3000) || (((SslcConn *)arg0)->options & 0x40000)) {
            return ((SslcConn *)arg0)->method->ssl_shutdown(arg0);
        }
        return 1;
    }
    return 1;
}
