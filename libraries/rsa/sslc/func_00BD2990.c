// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BD2990.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   ssl3_get_server_done: receives SERVER-DONE.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD2990.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"

typedef struct ssl_st SSL;

extern void ssl3_send_alert(SSL *s, int level, int desc);

extern long ssl3_get_message(SSL *s, int st1, int stn, int mt, long max, int *ok);

/* SSL 3: reads the server's "I have sent everything" message of the opening exchange. Out: 1 when it came; 0 or less
   while more data is needed.
   @bug: a message with a body sends a fatal decode alert but still returns success. SSLeay does the same.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BD2990.c func_00BD2990
int ssl3_get_server_done(SSL *s) {
    int ok;
    int ret = 0;
    long n;
    n = ssl3_get_message(s, 0x160 | 0x1000, 0x161 | 0x1000, 14, 30, &ok);
    if (!ok) {
        return (int)n;
    }
    if (n > 0) {
        ssl3_send_alert(s, 2, 50);
        ERR_put_error(20, 145, 159, (void *)0, 0);
    }
    ret = 1;
    return ret;
}
