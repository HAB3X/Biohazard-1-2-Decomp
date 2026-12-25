// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB4FC0.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   CRYPTO_free_ex_data: runs the registered free functions and releases the slots.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB4FC0.c.
   Words: stack (sk_): SSL-C's growable list of pointers. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

extern void sk_free(STACK *);

extern char *CRYPTO_get_ex_data(CRYPTO_EX_DATA *ad, int idx);

/* Frees a record's extra-data values, calling each slot's own freeing function.
   Name: from Monster Hunter 1's symbols (the same library).
   Used inside the secure-connection library the game's HTTPS link runs on. Called by BIO_free, SSL_free and 4 more.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB4FC0.c func_00BB4FC0
void CRYPTO_free_ex_data(STACK *meth, char *obj, CRYPTO_EX_DATA *ad) {
    CRYPTO_EX_DATA_FUNCS *m;
    char *ptr;
    int i;
    int max;
    if (meth != 0) {
        max = meth->num;
        for (i = 0; i < max; i++) {
            m = (CRYPTO_EX_DATA_FUNCS *)meth->data[i];
            if ((m != 0) && (m->free_func != 0)) {
                ptr = CRYPTO_get_ex_data(ad, i);
                m->free_func(obj, ptr, ad, i, m->argl, m->argp);
            }
        }
    }
    if (ad->sk != 0) {
        sk_free(ad->sk);
        ad->sk = (void *)0;
    }
}
