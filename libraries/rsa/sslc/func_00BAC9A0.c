// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BAC9A0.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   SSLCERT_STORE_CTX_init: calls the certificate provider's function in slot 41 (SSL-C installs X509_STORE_CTX_init
   there, in SSLCERT_normal_setup); without one it reports a missing callback.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAC9A0.c.
   Words: certificate (X.509): a signed file in the standard X.509 layout that proves a server is who it says it is;
   callback: a function handed over to be run later, when something happens; stack (sk_): SSL-C's growable list of
   pointers; error report a/b/c: a note kept in a list for a developer (no player sees it); a is the library part, b the
   function, c the fault, and a fault of 2048 or more is one passed up from another part (2048 plus that part's number);
   provider (slot N): the table of certificate functions SSLCERT_normal_setup installs, one numbered slot per job.
   Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the shared headers below still use these donor placeholders */
#define func_00BB3380 ERR_put_error
#include "http/rcom_certificate.h"

extern RcomApiFunction D_007204BC[];

/* Sets a chain-checking record up with the store, the certificate to check and the others that came with it. The
   secure-connection layer does all its certificate work through a table of installed functions, so the certificate
   code can be swapped; this one calls the table's entry for the job. Does nothing when none is installed.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Called only from code not yet turned into C.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BAC9A0.c func_00BAC9A0
void SSLCERT_STORE_CTX_init(X509_STORE_CTX *ctx, X509_STORE *store, X509 *cert, STACK *chain) {
    typedef void (*Operation)(X509_STORE_CTX *ctx, X509_STORE *store, X509 *cert, STACK *chain);
    Operation operation = (Operation)D_007204BC[0];
    if (operation) {
        operation(ctx, store, cert, chain);
    } else {
        /* No function installed: error report 26/143/14 (the certificate table, this function, not supported). */
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x8f);
    }
}
