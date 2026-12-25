// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BABFF8_1.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   SSLCERT_PKEY_reference_inc: calls provider slot 55 (SSL_EVP_PKEY_reference_inc, as SSLCERT_set_field's jump table
   places it); without one it reports a missing callback.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BABFF8.c.
   Words: certificate (X.509): a signed file in the standard X.509 layout that proves a server is who it says it is;
   callback: a function handed over to be run later, when something happens; reference count: how many parts of the
   program still use a record; it is freed when that reaches 0; error report a/b/c: a note kept in a list for a
   developer (no player sees it); a is the library part, b the function, c the fault, and a fault of 2048 or more is one
   passed up from another part (2048 plus that part's number); provider (slot N): the table of certificate functions
   SSLCERT_normal_setup installs, one numbered slot per job. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the shared headers below still use these donor placeholders */
#define func_00BB3380 ERR_put_error
#include "http/rcom_certificate.h"

extern RcomApiFunction D_00720510[];

/* Counts one more user of a key record. The secure-connection layer does all its certificate work through a table of
   installed functions, so the certificate code can be swapped; this one calls the table's entry for the job. Does
   nothing when none is installed.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Called by sslcert_do_d2i_PublicKey.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BABFF8.c func_00BABFF8
void SSLCERT_PKEY_reference_inc(EVP_PKEY *key) {
    typedef s32 (*Operation)(EVP_PKEY *key);
    Operation operation = (Operation)D_00720510[0];
    if (operation) {
        operation(key);
    } else {
        /* No function installed: error report 26/136/14 (the certificate table, this function, not supported). */
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x88);
    }
}
