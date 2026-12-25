// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BACDD8.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   SSLCERT_from_binary_bio: calls the certificate provider's function in slot 34 (SSL-C installs d2i_X509_bio
   there, in SSLCERT_normal_setup); without one it reports a missing callback and returns 0.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BACDD8.c.
   Words: certificate (X.509): a signed file in the standard X.509 layout that proves a server is who it says it is;
   DER: the plain binary layout of a certificate or key; d2i_ functions read it, i2d_ functions write it; BIO: SSL-C's
   stand-in for a file or a network line, so code reads and writes without caring which; callback: a function handed
   over to be run later, when something happens; error report a/b/c: a note kept in a list for a developer (no player
   sees it); a is the library part, b the function, c the fault, and a fault of 2048 or more is one passed up from
   another part (2048 plus that part's number); provider (slot N): the table of certificate functions
   SSLCERT_normal_setup installs, one numbered slot per job. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* the shared headers below still use these donor placeholders */
#define func_00BB3380 ERR_put_error
#include "http/rcom_certificate.h"

extern RcomApiFunction D_007204FC[];

/* Reads a packed certificate from a data channel. The secure-connection layer does all its certificate work through
   a table of installed functions, so the certificate code can be swapped; this one calls the table's entry for the
   job. Out: the entry's answer, or 0 when none is installed.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Called only from code not yet turned into C.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BACDD8.c func_00BACDD8
X509 *SSLCERT_from_binary_bio(BIO *bio, X509 **cert) {
    typedef X509 *(*Operation)(BIO *bio, X509 **cert);
    Operation operation = (Operation)D_007204FC[0];
    if (!operation) {
        /* No function installed: error report 26/113/14 (the certificate table, this function, not supported). */
        RCOM_MISSING_CERTIFICATE_CALLBACK(0x71);
        return 0;
    }
    return operation(bio, cert);
}
