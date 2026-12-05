// cc: ee-gcc2.9-991111 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol: ssl3_part_read.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCD070.c. */

#include "pes6/m2c.h"
#include "nethttp/sslc/ssl_obj.h"

// src: PES6 src/overlays/https/func_00BCD070.c func_00BCD070
s32 ssl3_part_read(void *arg0, s32 arg1) {
    ((SslcConn *)arg0)->rwstate = 3;
    if (arg1 < 0) {
        return arg1;
    }
    ((SslcConn *)arg0)->init_num = (s32)(((SslcConn *)arg0)->init_num + arg1);
    return 0;
}
