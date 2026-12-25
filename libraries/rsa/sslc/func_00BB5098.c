// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB5098.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   CRYPTO_new_ex_data: starts an object's extra data and runs the registered constructors.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB5098.c.
   Words: stack (sk_): SSL-C's growable list of pointers; extra data (ex_data): numbered places where the program using
   the library can hang its own values on a record. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

extern char *CRYPTO_get_ex_data(CRYPTO_EX_DATA *ad, int idx);

/* Starts a record's extra-data values, calling each slot's own starting function.
   Name: from Monster Hunter 1's symbols (the same library).
   Used inside the secure-connection library the game's HTTPS link runs on. Called by BIO_set, X509_STORE_CTX_init and 2
   more.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB5098.c func_00BB5098
void CRYPTO_new_ex_data(STACK *meth, char *obj, CRYPTO_EX_DATA *ad) {
    CRYPTO_EX_DATA_FUNCS *m;
    char *ptr;
    int i;
    int max;
    ad->sk = (void *)0;
    if (meth != 0) {
        max = meth->num;
        for (i = 0; i < max; i++) {
            m = (CRYPTO_EX_DATA_FUNCS *)meth->data[i];
            if ((m != 0) && (m->new_func != 0)) {
                ptr = CRYPTO_get_ex_data(ad, i);
                m->new_func(obj, ptr, ad, i, m->argl, m->argp);
            }
        }
    }
}
