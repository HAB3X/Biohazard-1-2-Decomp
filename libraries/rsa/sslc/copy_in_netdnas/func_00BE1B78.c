// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > copy in netdnas > func_00BE1B78.c */
/* netdnas: frees one entry of a certificate revocation list: serial number, date and extensions. SSL-C 2.1.0, the
   overlay's SSL library.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE1B78.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - symbol, likely: line: a symbol is a name the game's name lists give a function; a "likely:" line is our best guess
     of the library's name for a function still named by its address.
   - certificate (X.509): a server's signed identity card: its name, its public key, and a signature from someone who
     vouches for it.
   - serial number: the number the issuer gives each certificate it signs.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#ifdef VERSION_F2
/* File 2's lists name these after File 2's addresses. */
#define func_006F0A40 func_006E0178
#define D_00710FA8 func_007006E0
#define func_00709C28 func_006F9360
#define func_006D0028 func_006BF760
#endif

#include "ssl/netdnas_sslc.h"

extern void D_00710FA8(X509_EXTENSION *a); /* likely X509_EXTENSION_free */

/* Frees one entry of a list of withdrawn certificates: the cancelled certificate's serial number, the date it was
   withdrawn, its list of extra fields, and the entry.
   Likely library name: X509_REVOKED_free (SSLeay's x_crl.c function frees the same parts).
   Part of the DNAS disc check's own copy of the library, used when you go online; nothing shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BE1B78.c func_00BE1B78
void func_00710A30(X509_REVOKED *a) {
    if (a == 0) {
        return;
    }
    func_006D0028(a->serialNumber);
    func_006D0028(a->revocationDate);
    func_00709C28(a->extensions, D_00710FA8);
    func_006F0A40(a);
}
