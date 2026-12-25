// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00B9F880.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: d2i_X509_NAME_ENTRY.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9F880.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - packed item (ASN.1, DER): the standard layout certificates and keys are stored in: each item is a kind number, a
     length and its contents, and items can hold other items. To pack is to write one; to unpack is to read one.
   - read position: how far the reader has got in the packed bytes; it moves on past each item read.
   - certificate (X.509): a server's signed identity card: its name, its public key, and a signature from someone who
     vouches for it.
   - error noted: the library writes a fault number to its error list; no player ever sees it.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"

typedef struct asn1_ctx_st {
    unsigned char *p;
    int eos;
    int error;
    int inf;
    int tag;
    int xclass;
    long slen;
    unsigned char *max;
    unsigned char *q;
    unsigned char **pp;
    int line;
} ASN1_CTX;

typedef struct asn1_object_st ASN1_OBJECT;

typedef struct asn1_string_st ASN1_STRING;

extern ASN1_OBJECT *d2i_ASN1_OBJECT(ASN1_OBJECT **a, unsigned char **pp, long length);

extern ASN1_STRING *d2i_ASN1_PRINTABLE(ASN1_STRING **a, unsigned char **pp, long l);

extern int asn1_Finish(ASN1_CTX *c);

typedef struct X509_name_entry_st {
    unsigned char reserved_00[4];
    ASN1_OBJECT *object;
    ASN1_STRING *value;
    int set;
    unsigned char reserved_10[4];
} X509_NAME_ENTRY;

extern int asn1_GetSequence(ASN1_CTX *c, long *length);

extern void asn1_add_error(unsigned char *address, int offset);

extern X509_NAME_ENTRY *X509_NAME_ENTRY_new();

extern void X509_NAME_ENTRY_free(X509_NAME_ENTRY *a);

/* Reads one packed part of a certificate name (which part it is, and its text), making the record if none is given,
   and moves the read position past it. Out: the record, or nothing with an error noted. The error notes the line of
   SSLeay's source that failed (62 to 69), which is why those numbers are set below.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00B9F880.c func_00B9F880
X509_NAME_ENTRY *d2i_X509_NAME_ENTRY(X509_NAME_ENTRY **a, unsigned char **pp, long length) {
    ASN1_CTX c;
    X509_NAME_ENTRY *ret = (void *)0;
    c.pp = pp;
    c.q = *pp;
    c.error = 4;
    if ((a == ((void *)0)) || ((*a) == ((void *)0))) {
        if ((ret = (X509_NAME_ENTRY *)X509_NAME_ENTRY_new()) == ((void *)0)) {
            c.line = 62;
            goto err;
        }
    } else {
        ret = *a;
    }

    c.p = *pp;
    c.max = (length == 0) ? (0) : (c.p + length);

    if (!asn1_GetSequence(&c, &length)) {
        c.line = 65;
        goto err;
    }

    c.q = c.p;
    if (d2i_ASN1_OBJECT(&ret->object, &c.p, c.slen) == ((void *)0)) {
        c.line = 66;
        goto err;
    }
    c.slen -= c.p - c.q;

    c.q = c.p;
    if (d2i_ASN1_PRINTABLE(&ret->value, &c.p, c.slen) == ((void *)0)) {
        c.line = 67;
        goto err;
    }
    c.slen -= c.p - c.q;

    ret->set = 0;
    if (!asn1_Finish(&c)) {
        c.line = 69;
        goto err;
    }
    *pp = c.p;
    if (a != ((void *)0)) {
        *a = ret;
    }
    return ret;

err:
    ERR_put_error(13, 168, c.error, (void *)0, 0);

    asn1_add_error(*pp, (int)(c.q - (*pp)));
    if ((ret != ((void *)0)) && ((a == ((void *)0)) || ((*a) != ret))) {
        X509_NAME_ENTRY_free(ret);
    }
    return (void *)0;
}
