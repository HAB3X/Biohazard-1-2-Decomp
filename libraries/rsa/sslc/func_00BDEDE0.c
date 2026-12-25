// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BDEDE0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   find_by_nid: the registered extension method for an identifier, or null.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDEDE0.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

extern int sk_find(STACK *st, char *data);

typedef struct x509_extension_method_st {
    int nid;
    int data_type;
    int pack_type;
    void (*ex_clear)();
    int (*ex_get_bool)();
    int (*ex_set_bool)();
    int (*ex_get_str)();
    int (*ex_set_str)();
    char *(*ex_get_struct)();
    int (*ex_set_struct)();
    int (*a2i)();
    int (*i2a)();
} X509_EXTENSION_METHOD;

extern STACK *extensions;

/* Finds the handling record for a certificate extra by its number. Out: the record, or nothing.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link; called by X509v3_data_type_by_NID and X509v3_pack_type_by_NID.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BDEDE0.c func_00BDEDE0
X509_EXTENSION_METHOD *find_by_nid(int nid) {
    X509_EXTENSION_METHOD x;
    int i;
    x.nid = nid;
    if (extensions == 0) {
        return (void *)0;
    }
    i = sk_find(extensions, (char *)(&x));
    if (i < 0) {
        return (void *)0;
    } else {
        return (X509_EXTENSION_METHOD *)extensions->data[i];
    }
}
