// cc: ee-gcc2.9-991111 -O2
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > func_00195960_1.c */
/* NETHTTP.BIN: part of RSA's library under SSL-C (RSA's secure-connection library). A lock lets only one job at a time
   use something shared (the library's lists, say); a job takes the lock, does its work and gives it back.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libpad/func_00195960.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"

extern char D_00718604[];

/* Registers the game's routine for adding to a shared count without another job getting in between (R_locked_add then
   uses it instead of taking a lock). Out: 1.
   Name: RSA's, from open-bn (the published source of Sony's BB Navigator, which has the same library).
   Used by NETHTTP.BIN, the program the online lobby's web browser fetches pages with, for its secure (https)
   connections.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/ntgui2eu/sdk/libpad/func_00195960.c func_00195960
s32 R_locked_add_set_cb(s32 callback) {
    (*(s32 *)D_00718604) = callback;
    return 1;
}
