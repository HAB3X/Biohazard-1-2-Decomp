// cc: ee-gcc2.9-991111 -O2
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > func_00195960_1.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C.
   R_locked_add_set_cb: installs the application's locked add callback.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/ntgui2eu/sdk/libpad/func_00195960.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"

extern char D_00718604[];

/* Registers the game's function for adding to a counter safely while other jobs run. Out: 1.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/ntgui2eu/sdk/libpad/func_00195960.c func_00195960
s32 R_locked_add_set_cb(s32 callback) {
    (*(s32 *)D_00718604) = callback;
    return 1;
}
