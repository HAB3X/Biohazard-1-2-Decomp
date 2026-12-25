// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BDFDA8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   X509_NAME_ENTRY_set_data: sets an entry's value bytes and string type (-1 keeps it, -2 picks it from the bytes).
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDFDA8.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/asn1.h"

typedef unsigned int size_t;

/* match: the calls go through labels so that gcc cannot use its built-in functions */
size_t strlen_call(const char *) __asm__("strlen");

extern size_t strlen_call(const char *);

extern int ASN1_STRING_set(ASN1_STRING *str, unsigned char *data, int len);

extern int ASN1_PRINTABLE_type(unsigned char *s, int max);

typedef struct X509_name_entry_st {
    unsigned char reserved_0000[8];
    ASN1_STRING *value;
    unsigned char reserved_000c[4];
} X509_NAME_ENTRY;

/* Sets the text of one part of a certificate name (such as the server's name), counting its length when `len` is
   below 0. `type` -1 keeps the old text kind; -2 picks the narrowest kind that fits the text; any other value is
   the kind to use. Out: 1, or 0 on failure.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by
   X509_NAME_ENTRY_create_by_OBJ.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BDFDA8.c func_00BDFDA8
int X509_NAME_ENTRY_set_data(X509_NAME_ENTRY *ne, int type, unsigned char *bytes, int len) {
    int i;
    if ((ne == ((void *)0)) || ((bytes == ((void *)0)) && (len != 0))) {
        return 0;
    }
    if (len < 0) {
        len = strlen_call((char *)bytes);
    }
    i = ASN1_STRING_set(ne->value, bytes, len);
    if (!i) {
        return 0;
    }
    if (type != (-1)) {
        if (type == (-2)) {
            ne->value->type = ASN1_PRINTABLE_type(bytes, len);
        } else {
            ne->value->type = type;
        }
    }
    return 1;
}
