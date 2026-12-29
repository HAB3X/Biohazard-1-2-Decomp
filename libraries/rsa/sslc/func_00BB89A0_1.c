// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB89A0_1.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   cmp_by_name: compares two cipher choices by name.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/ln_cmp.c.
   The words these comments use are explained in libraries/README.md. */

/* a cipher choice, as far as this reaches it (SSL_CIPHER in ssl/ssl/ssl_2.h) */
typedef struct {
    int valid;
    const char *name;
} SSL_CIPHER;

extern int strcmp(const char *, const char *);

/* Compares two cipher choices by name, for sorting.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Nothing calls it by name; it sits in a table of functions (in
   ssl_ciph_create_cipher_list.c) and runs from there. */
// src: PES6 src/overlays/https/ln_cmp.c ln_cmp
int cmp_by_name(SSL_CIPHER **ap, SSL_CIPHER **bp) {
    return strcmp((*ap)->name, (*bp)->name);
}
