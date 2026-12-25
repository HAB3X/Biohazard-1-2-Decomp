// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00B9D160.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: i2d_ASN1_bytes.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9D160.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - string record: a record holding a run of bytes, its length and its kind.
   - packed item (ASN.1, DER): the standard layout certificates and keys are stored in: each item is a kind number, a
     length and its contents, and items can hold other items. To pack is to write one; to unpack is to read one.
   - bit: one binary digit, 0 or 1; 8 bits make a byte.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

typedef unsigned int size_t;

extern void *memcpy(void *, const void *, size_t);

typedef struct asn1_string_st {
    int length;
    int type;
    unsigned char *data;
} ASN1_STRING;

extern int i2d_ASN1_BIT_STRING(ASN1_STRING *a, unsigned char **pp);

extern void ASN1_put_object(unsigned char **pp, int constructed, int length, int tag, int xclass);

extern int ASN1_object_size(int constructed, int length, int tag);

/* Writes a string record's bytes as a packed item under a given kind number (`tag`) and class (`xclass`). Kinds 16
   (a sequence: items in order) and 17 (a set: items in any order) are written as made of parts; a string of bits
   (kind 3) goes to its own writer. With no output given it only works out the length. Out: the length in bytes.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00B9D160.c func_00B9D160
int i2d_ASN1_bytes(ASN1_STRING *a, unsigned char **pp, int tag, int xclass) {
    int ret;
    int r;
    int constructed;
    unsigned char *p;
    if (a == ((void *)0)) {
        return 0;
    }
    if (tag == 3) {
        return i2d_ASN1_BIT_STRING(a, pp);
    }
    ret = a->length;
    r = ASN1_object_size(0, ret, tag);
    if (pp == ((void *)0)) {
        return r;
    }
    p = *pp;
    if ((tag == 16) || (tag == 17)) {
        constructed = 1;
    } else {
        constructed = 0;
    }
    ASN1_put_object(&p, constructed, ret, tag, xclass);
    memcpy(p, a->data, a->length);
    p += a->length;
    *pp = p;
    return r;
}
