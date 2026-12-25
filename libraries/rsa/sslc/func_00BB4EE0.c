// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB4EE0.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   CRYPTO_dup_ex_data: copies the extra data slots, running each registered duplicate function.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB4EE0.c.
   Words: stack (sk_): SSL-C's growable list of pointers; extra data (ex_data): numbered places where the program using
   the library can hang its own values on a record. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

extern int CRYPTO_set_ex_data(CRYPTO_EX_DATA *ad, int idx, char *val);

extern char *CRYPTO_get_ex_data(CRYPTO_EX_DATA *ad, int idx);

/* Copies a record's extra-data values to another record, letting each slot's own copying function adjust its value.
   Out: 1.
   Name: from Monster Hunter 1's symbols (the same library).
   Used inside the secure-connection library the game's HTTPS link runs on. Nothing in the game calls it; it came with
   the library.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB4EE0.c func_00BB4EE0
int CRYPTO_dup_ex_data(STACK *meth, CRYPTO_EX_DATA *to, CRYPTO_EX_DATA *from) {
    int i;
    int j;
    int m;
    int r;
    CRYPTO_EX_DATA_FUNCS *mm;
    char *from_d;
    /* No slot list, or nothing stored in the source record: nothing to copy. */
    if (meth == 0) {
        return 1;
    }
    if (from->sk == 0) {
        return 1;
    }
    m = meth->num;
    j = from->sk->num;
    /* For each value stored: let the slot's own copying function (when it has one) adjust it, then store it in the
       copy. Its answer (r) is not used. */
    for (i = 0; i < j; i++) {
        from_d = CRYPTO_get_ex_data(from, i);
        if (i < m) {
            mm = (CRYPTO_EX_DATA_FUNCS *)meth->data[i];
            if (mm->dup_func != 0) {
                r = mm->dup_func(to, from, (char **)(&from_d), i, mm->argl, mm->argp);
            }
        }
        CRYPTO_set_ex_data(to, i, from_d);
    }

    return 1;
}
