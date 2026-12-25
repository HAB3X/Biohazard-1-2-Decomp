// cc: ee-gcc2.9-991111 -O2
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BACA78.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   SSLCERT_STORE_CTX_get_ex_new_index: calls the certificate provider's function in slot 44 (SSL-C installs
   X509_STORE_CTX_get_ex_new_index there, in SSLCERT_normal_setup); without one it reports a missing callback and
   returns -1.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BACA78.c.
   Words: certificate (X.509): a signed file in the standard X.509 layout that proves a server is who it says it is;
   callback: a function handed over to be run later, when something happens; error report a/b/c: a note kept in a list
   for a developer (no player sees it); a is the library part, b the function, c the fault, and a fault of 2048 or more
   is one passed up from another part (2048 plus that part's number); provider (slot N): the table of certificate
   functions SSLCERT_normal_setup installs, one numbered slot per job. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the shared headers below still use these donor placeholders */
#define func_00BB3380 ERR_put_error
#include "http/rcom_certificate.h"

extern RcomApiFunction D_007204C8[];

/* Reserves a new extra-data slot on chain-checking records. The secure-connection layer does all its certificate
   work through a table of installed functions, so the certificate code can be swapped; this one calls the table's
   entry for the job. Out: the slot's number, or -1 when none is installed.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Nothing in the game calls it; it came with
   the library.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BACA78.c func_00BACA78
s32 SSLCERT_STORE_CTX_get_ex_new_index(long number, char *argument, int (*create)(), int (*duplicate)(),
                                       void (*destroy)()) {
    typedef s32 (*GetIndex)(long, char *, int (*)(), int (*)(), void (*)());
    GetIndex operation = (GetIndex)D_007204C8[0];
    if (!operation) {
        /* No function installed: error report 26/102/14 (the certificate table, this function, not supported). */
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x66);
        return -1;
    }
    return operation(number, argument, create, duplicate, destroy);
}
