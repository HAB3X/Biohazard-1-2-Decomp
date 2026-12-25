// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > func_00BC05D8.c */
/* NETHTTP.BIN: part of RSA's library under SSL-C (RSA's secure-connection library). A lock lets only one job at a time
   use something shared.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BC05D8.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"

M2C_UNK R_lock_ctrl(M2C_UNK, M2C_UNK, M2C_UNK *, M2C_UNK);

extern s32 *app_locks;

extern char D_0071D598[];

/* Gives how many locks the library has: the 27 built in, plus one for each extra name on the list, counted with the
   library's own lock held.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by NETHTTP.BIN, the program the online lobby's web browser fetches pages with, for its secure (https)
   connections.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BC05D8.c func_00BC05D8
s32 R_lock_num(void) {
    s32 count;

    R_lock_ctrl(9, 0x18, ((void *)D_0071D598), 0xC4);
    count = 0x1B;
    if (app_locks != NULL) {
        count = *app_locks + 0x1B;
    }
    R_lock_ctrl(0xA, 0x18, ((void *)D_0071D598), 0xCA);
    return count;
}
