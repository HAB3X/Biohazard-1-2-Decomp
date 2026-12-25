// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BCD328.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   SSL_get_ex_data_X509_STORE_CTX_idx: the extra-data index under which the verify callback finds its SSL, registered
   on first use.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCD328.c.
   Words: callback: a function handed over to be run later, when something happens. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

extern char D_0071DF20[];

/* Gives the number of the extra-data slot in which a chain-checking record carries its connection, reserving it on
   first use.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Called only from code not yet turned into C.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BCD328.c func_00BCD328
int SSL_get_ex_data_X509_STORE_CTX_idx() {
    /* ssl_x509_store_ctx_idx is initialized to -1. */
    extern int D_00719268;
    if (D_00719268 < 0) {
        D_00719268 = SSLCERT_STORE_CTX_get_ex_new_index(0, D_0071DF20 /* "SSL for verify callback" */, (void *)0,
                                                        (void *)0, (void *)0);
    }
    return D_00719268;
}
