// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00B9F7B8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: i2d_X509_NAME_ENTRY.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9F7B8.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - certificate (X.509): a server's signed identity card: its name, its public key, and a signature from someone who
     vouches for it.
   - packed item (ASN.1, DER): the standard layout certificates and keys are stored in: each item is a kind number, a
     length and its contents, and items can hold other items. To pack is to write one; to unpack is to read one.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/asn1.h"

extern int i2d_ASN1_OBJECT(ASN1_OBJECT *a, unsigned char **pp);

extern int i2d_ASN1_PRINTABLE(ASN1_STRING *a, unsigned char **pp);

typedef struct X509_name_entry_st {
    unsigned char reserved_0000[4];
    ASN1_OBJECT *object;
    ASN1_STRING *value;
    unsigned char reserved_000c[4];
} X509_NAME_ENTRY;

/* Writes one part of a certificate name as a packed sequence (kind 16) of two items: which part it is (its
   identifier, such as "common name") and its text. With no output given it only works out the length. Out: the
   length in bytes.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00B9F7B8.c func_00B9F7B8
int i2d_X509_NAME_ENTRY(X509_NAME_ENTRY *a, unsigned char **pp) {
    int r = 0;
    int ret = 0;
    unsigned char *p;
    if (a == ((void *)0)) {
        return 0;
    }
    ret += i2d_ASN1_OBJECT(a->object, (void *)0);
    ret += i2d_ASN1_PRINTABLE(a->value, (void *)0);
    r = ASN1_object_size(1, ret, 16);
    if (pp == ((void *)0)) {
        return r;
    }
    p = *pp;
    ASN1_put_object(&p, 1, ret, 16, 0x00);
    i2d_ASN1_OBJECT(a->object, &p);
    i2d_ASN1_PRINTABLE(a->value, &p);
    *pp = p;
    return r;
    ;
}
