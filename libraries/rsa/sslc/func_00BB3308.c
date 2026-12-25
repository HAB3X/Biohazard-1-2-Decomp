// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB3308.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB3308.c.
   Words: LHASH: SSL-C's hash table, which grows and shrinks as entries come and go. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/m2c.h"
#include "nethttp/sslc/common_global.h"

M2C_UNK lh_free(s32);

M2C_UNK R_lock_ctrl(M2C_UNK, M2C_UNK, M2C_UNK *, M2C_UNK);

extern char D_0071C188[];

/* Frees the library's tables of error texts.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when part of the game's HTTPS link fails, to keep a note for a developer. Called by SSL_library_cleanup.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB3308.c func_00BB3308
void ERR_free_strings(void) {
    s32 strings;
    struct CommonGlobal *global;

    global = get_common_global();
    R_lock_ctrl(9, 1, ((void *)D_0071C188), 0x13E);
    strings = (s32)global->err_strings;
    if (strings != 0) {
        lh_free(strings);
        global->err_strings = 0;
    }
    R_lock_ctrl(0xA, 1, ((void *)D_0071C188), 0x14D);
}
