// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BCE1A0.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   ssl_get_ciphers_by_id: the connection's cipher list sorted by identifier, or the context's.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCE1A0.c.
   Words: cipher: one way of scrambling data with a key (DES, RC2 and RC4 are three); stack (sk_): SSL-C's growable list
   of pointers. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

typedef struct stack_st STACK;

typedef struct ssl_ctx_st {
    unsigned char reserved_00[20];
    STACK *cipher_list_by_id;
    unsigned char reserved_18[168];
} SSL_CTX;

typedef struct ssl_st {
    unsigned char reserved_00[100];
    STACK *cipher_list_by_id;
    unsigned char reserved_68[116];
    SSL_CTX *ctx;
} SSL;

/* Gives a connection's list of cipher choices sorted by identity number: its own, or its settings record's.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Called only from code not yet turned into C.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BCE1A0.c func_00BCE1A0
STACK *ssl_get_ciphers_by_id(SSL *s) {
    if ((s != ((void *)0)) && (s->cipher_list_by_id != ((void *)0))) {
        return s->cipher_list_by_id;
    } else if (((s != ((void *)0)) && (s->ctx != ((void *)0))) && (s->ctx->cipher_list_by_id != ((void *)0))) {
        return s->ctx->cipher_list_by_id;
    }
    return (void *)0;
}
