// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > func_00BC0538.c */
/* NETHTTP.BIN: part of RSA's library under SSL-C (RSA's secure-connection library). A lock lets only one job at a time
   use something shared.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the donor headers' and sources' names for these */
#define D_00C3F1BC app_locks
#define func_00BC0748 R_lock_ctrl
#define func_00BC0A88 R_free
#include "http/lock_names.h"

extern char *sk_pop(STACK *stack);

extern void sk_free(STACK *stack);

extern char D_0071D598[];

/* Frees the list of extra lock names and every name on it, with the library's own lock held so no other job uses the
   list meanwhile. Runs when the library shuts down.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by NETHTTP.BIN, the program the online lobby's web browser fetches pages with, for its secure (https)
   connections.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BC0538.c func_00BC0538
void R_lockids_free(void) {
    func_00BC0748(CRYPTO_LOCK | CRYPTO_WRITE, PAL_APP_LOCK, D_0071D598 /* "./os/lock/../../os/lock/r_lock.c" */, 174);
    if (D_00C3F1BC) {
        while (D_00C3F1BC->num) {
            func_00BC0A88(sk_pop(D_00C3F1BC));
        }
        sk_free(D_00C3F1BC);
        D_00C3F1BC = 0;
    }
    func_00BC0748(CRYPTO_UNLOCK | CRYPTO_WRITE, PAL_APP_LOCK, D_0071D598 /* "./os/lock/../../os/lock/r_lock.c" */, 188);
}
