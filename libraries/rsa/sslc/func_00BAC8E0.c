// cc: ee-gcc2.9-991111 -O2
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BAC8E0.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   SSLCERT_STORE_set_verify_cb: the provider's function in slot 39; returns 0 without one.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAC8E0.c.
   Words: certificate (X.509): a signed file in the standard X.509 layout that proves a server is who it says it is;
   callback: a function handed over to be run later, when something happens; provider (slot N): the table of certificate
   functions SSLCERT_normal_setup installs, one numbered slot per job. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/rcom_certificate.h"

extern RcomApiFunction D_007204B4[];

/* Sets the function a store calls at each step of checking a chain. The secure-connection layer does all its
   certificate work through a table of installed functions, so the certificate code can be swapped; this one calls
   the table's entry for the job. Out: the entry's answer, or 0 when none is installed.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Nothing in the game calls it; it came with
   the library.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BAC8E0.c func_00BAC8E0
s32 SSLCERT_STORE_set_verify_cb(void *context, s32 value) {
    typedef s32 (*SetValue)(void *, s32);
    SetValue operation = (SetValue)D_007204B4[0];
    if (!operation) {
        return 0;
    }
    return operation(context, value);
}
