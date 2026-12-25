// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BDEC70.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_EXTENSION_set_critical: sets an extension's critical flag.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDEC70.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

/* Sets a certificate extra's "must be understood" mark. Out: 1; 0 for no extra.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link; called by X509_EXTENSION_create_by_OBJ.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BDEC70.c func_00BDEC70
int X509_EXTENSION_set_critical(X509_EXTENSION *ex, int crit) {
    if (ex == 0) {
        return 0;
    }
    ex->critical = (crit) ? (0xFF) : (0);
    return 1;
}
