// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BCD098.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol.
   ssl3_renegotiate: asks for a new handshake unless renegotiation is disabled.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCD098.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

typedef struct ssl_st {
    unsigned char reserved_00[32];
    int (*handshake_func)();
    unsigned char reserved_24[48];
    struct ssl3_ctx_st *s3;
    unsigned char reserved_58[112];
} SSL;

typedef struct ssl3_ctx_st {
    long flags;
    unsigned char reserved_08[268];
    int renegotiate;
    unsigned char reserved_118[584];
} SSL3_CTX;

/* Asks for the keys of a running connection to be agreed afresh. Out: 1; 0 when the connection may not do so.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BCD098.c func_00BCD098
int ssl3_renegotiate(SSL *s) {
    if (s->handshake_func == ((void *)0)) {
        return 1;
    }
    if (s->s3->flags & 0x0001) {
        return 0;
    }
    s->s3->renegotiate = 1;
    return 1;
}
