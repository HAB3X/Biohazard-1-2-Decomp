// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BCC458.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   ssl3_tmp_free: frees what a handshake leaves behind: the key block, the temporary DH key and the CA name list.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCC458.c.
   Words: certificate (X.509): a signed file in the standard X.509 layout that proves a server is who it says it is;
   RSA, DSA, DH: key-pair methods; RSA and DSA sign and lock data with a public and a secret key, DH lets two sides
   agree a shared key over an open line; SSL, TLS, handshake: the agreed way two computers set up a scrambled link; the
   opening exchange of keys and certificates is the handshake. SSL 2, SSL 3 and TLS 1 are its versions; stack (sk_):
   SSL-C's growable list of pointers. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the shared headers below still use these donor placeholders */
#define func_00BCB8C8 ssl3_cleanup_key_block
#define func_00BCC458 ssl3_tmp_free
#include "http/ssl_lifetime.h"

extern struct X509_name_st;

extern void DH_free(DH *key);
extern void SSLCERT_NAME_free(struct X509_name_st *name);
extern void sk_pop_free(STACK *stack, void (*freeEntry)());

/* Frees what a connection holds only during the opening exchange: the key block, the temporary DH key and the list of
   accepted certificate signers' names.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Called by ssl3_free.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BCC458.c func_00BCC458
void ssl3_tmp_free(SSL *ssl) {
    ssl3_cleanup_key_block(ssl);
    if (ssl->s3->temporaryDH) {
        DH_free(ssl->s3->temporaryDH);
        ssl->s3->temporaryDH = 0;
    }
    if (ssl->s3->caNames) {
        sk_pop_free(ssl->s3->caNames, SSLCERT_NAME_free);
        ssl->s3->caNames = 0;
    }
}
