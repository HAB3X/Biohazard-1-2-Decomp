// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BD8788.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   SSL_SESSION_get_ex_new_index: registers an extra-data index for sessions.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD8788.c.
   Words: session: the keys agreed with one server, kept so the next link can reuse them; stack (sk_): SSL-C's growable
   list of pointers. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/stack.h"

extern int CRYPTO_get_ex_new_index(int idx, STACK **sk, long argl, char *argp, int (*new_func)(), int (*dup_func)(),
                                   void (*free_func)());

extern int D_00719948;

extern STACK *D_0071994C;

/* Reserves a new extra-data slot on session records. Out: the slot's number.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Nothing in the game calls it; it came with the library.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BD8788.c func_00BD8788
int SSL_SESSION_get_ex_new_index(long argl, char *argp, int (*new_func)(), int (*dup_func)(), void (*free_func)()) {
    D_00719948++;
    return CRYPTO_get_ex_new_index(D_00719948 - 1, &D_0071994C, argl, argp, new_func, dup_func, free_func);
}
