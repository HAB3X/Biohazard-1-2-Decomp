// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BDEE50.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509v3_cleanup_extensions: frees the registered extension methods.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/X509v3_cleanup_extensions.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/mem.h"
#include "http/ssleay_091b_types.h"

extern void sk_free(STACK *);

extern STACK *extensions;

/* Frees the list of handling records for certificate extras.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). It came
   with the library for the game's secure (HTTPS) online link, but nothing in the game calls it.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/X509v3_cleanup_extensions.c X509v3_cleanup_extensions
void X509v3_cleanup_extensions(void) {
    int i;
    if (extensions != 0) {
        for (i = 0; i < extensions->num; i++) {
            R_free((char *)extensions->data[i]);
        }

        sk_free(extensions);
        extensions = (void *)0;
    }
}
