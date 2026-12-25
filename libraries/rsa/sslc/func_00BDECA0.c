// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BDECA0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_EXTENSION_set_data: copies the value into the extension.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDECA0.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

extern int ASN1_STRING_set(ASN1_STRING *str, unsigned char *data, int len);

/* Sets the contents of a certificate extra. Out: 1, or 0 on failure.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link; called by X509_EXTENSION_create_by_OBJ.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BDECA0.c func_00BDECA0
int X509_EXTENSION_set_data(X509_EXTENSION *ex, ASN1_STRING *data) {
    int i;
    if (ex == 0) {
        return 0;
    }
    i = ASN1_STRING_set((ASN1_STRING *)ex->value, data->data, data->length);
    if (!i) {
        return 0;
    }
    return 1;
}
