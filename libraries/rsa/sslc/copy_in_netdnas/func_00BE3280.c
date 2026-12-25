// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > copy in netdnas > func_00BE3280.c */
/* netdnas: drops one reference to an X.509 certificate and frees it with its parts when none is left. The source path
   is ./crypto/asn1/x_x509.c. SSL-C 2.1.0, the overlay's SSL library.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BE3280.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - symbol, likely: line: a symbol is a name the game's name lists give a function; a "likely:" line is our best guess
     of the library's name for a function still named by its address.
   - certificate (X.509): a server's signed identity card: its name, its public key, and a signature from someone who
     vouches for it.
   - lock: a mark that stops two jobs changing the same record at once.
   - signature: a fingerprint scrambled with a private key; anyone with the public key can check it.
   - open-bn: the published source of Sony's BB Navigator, which includes this library's source.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#ifdef VERSION_F2
/* File 2's lists name these after File 2's addresses. */
#define func_006D0028 func_006BF760
#define func_006F0730 func_006DFE68
#define func_006F0A40 func_006E0178
#define func_0070F138 func_006FE870
#define func_0070FA88 func_006FF1C0
#define D_007798C0 f2_D_0074FBC0
#endif

#include "ssl/netdnas_sslc.h"

extern void func_0070F138(void *algorithm); /* likely X509_ALGOR_free */
extern void func_0070FA88(void *info);      /* likely X509_CINF_free */
extern char D_007798C0[];              /* "./crypto/asn1/../../crypto/asn1/x_x509.c" */

/* Lets go of a certificate. The certificate counts its users: this takes one away, holding the certificates' lock.
   When no user is left it frees its four parts (the main body, the signing method and the signature, each through the
   release function for that kind of part, then one plain memory area not yet named) and the certificate.
   Likely library name: X509_free (the library's published source in open-bn frees the same four parts).
   Part of the DNAS disc check's own copy of the library, used when you go online; nothing shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BE3280.c func_00BE3280
void func_00712138(X509 *x) {
    if (x != NULL) {
        if (func_006F0730(&x->references, -1, 3, D_007798C0, 0x6B) <= 0) {
            func_0070FA88(x->unk04);
            func_0070F138(x->unk08);
            func_006D0028(x->unk0C);
            if (x->unk18 != NULL) {
                func_006F0A40(x->unk18);
            }
            func_006F0A40(x);
        }
    }
}
