// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BCD070.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol: ssl3_part_read.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCD070.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"
#include "nethttp/sslc/ssl_obj.h"

/* Notes that a read stopped part-way and must be picked up again. Out: the count when it is negative (an error),
   otherwise 0.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BCD070.c func_00BCD070
s32 ssl3_part_read(void *ssl, s32 count) {
    ((SslcConn *)ssl)->rwstate = 3;
    if (count < 0) {
        return count;
    }
    ((SslcConn *)ssl)->init_num = (s32)(((SslcConn *)ssl)->init_num + count);
    return 0;
}
