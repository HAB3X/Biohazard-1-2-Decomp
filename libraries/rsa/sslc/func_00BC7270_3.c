// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BC7270_3.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   TLSv1_client_method: the TLS 1 client method, built from the base method on first use.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC7270.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/client_method.h"

extern void *memcpy(void *, const void *, unsigned int);

extern int D_007199B8;

extern PalClientMethod D_00720910;

extern const PalClientMethod *tlsv1_base_method(void);

extern struct ssl_st;

extern int ssl3_connect(struct ssl_st *);

extern SSL_METHOD *tls1_get_client_method(int version);

/* Gives the function table a connection uses to speak TLS version 1 as the client. The table is filled in on first
   use.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BC7270.c func_00BC7270
SSL_METHOD *TLSv1_client_method(void) {
    if (D_007199B8) {
        D_007199B8 = 0;
        memcpy((char *)&D_00720910, (char *)tlsv1_base_method(), sizeof(PalClientMethod));
        D_00720910.base.ssl_connect = ssl3_connect;
        D_00720910.base.get_ssl_method = tls1_get_client_method;
    }
    return &D_00720910.base;
}
