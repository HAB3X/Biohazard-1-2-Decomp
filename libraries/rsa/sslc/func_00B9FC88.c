// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00B9FC88.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: d2i_X509_NAME.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9FC88.c.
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
#include "nethttp/sslc/asn1.h"

typedef unsigned int size_t;

extern void *memcpy(void *, const void *, size_t);

typedef struct stack_st {
    int num;
    char **data;
    unsigned char reserved_08[12];
} STACK;

extern char *sk_pop(STACK *st);

typedef struct buf_mem_st {
    int length;
    char *data;
    unsigned char reserved_08[4];
} BUF_MEM;

extern int BUF_MEM_grow(BUF_MEM *str, int len);

extern STACK *d2i_ASN1_SET(STACK **a, unsigned char **pp, long length, char *(*func)(), void (*free_func)(), int ex_tag,
                           int ex_class);

extern int ASN1_check_infinite_end(unsigned char **p, long len);

typedef struct X509_name_entry_st {
    unsigned char reserved_00[12];
    int set;
} X509_NAME_ENTRY;

typedef struct X509_name_st {
    unsigned char reserved_00[4];
    STACK *entries;
    int modified;
    BUF_MEM *bytes;
    unsigned char reserved_10[8];
} X509_NAME;

extern X509_NAME_ENTRY *d2i_X509_NAME_ENTRY(X509_NAME_ENTRY **a, unsigned char **pp, long length);

extern X509_NAME *X509_NAME_new();

extern void X509_NAME_free(X509_NAME *a);

extern void X509_NAME_ENTRY_free(X509_NAME_ENTRY *a);

/* Reads a packed certificate name (country, organisation, common name and so on) part by part, making the record if
   none is given (or emptying the one given), and moves the read position past it. It also keeps a copy of the packed
   bytes with the name, for writing it out again unchanged. Out: the record, or nothing with an error noted.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses for its online login pages; nothing shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00B9FC88.c func_00B9FC88
X509_NAME *d2i_X509_NAME(X509_NAME **a, unsigned char **pp, long length) {
    int set = 0;
    int i;
    int idx = 0;
    unsigned char *orig;
    ASN1_CTX c;
    X509_NAME *ret = (void *)0;
    c.pp = pp;
    c.q = *pp;
    c.error = 4;
    if ((a == ((void *)0)) || ((*a) == ((void *)0))) {
        if ((ret = (X509_NAME *)X509_NAME_new()) == ((void *)0)) {
            c.line = 176;
            goto err;
        }
    } else {
        ret = *a;
    }

    orig = *pp;
    if (ret->entries->num > 0) {
        while (ret->entries->num > 0) {
            X509_NAME_ENTRY_free((X509_NAME_ENTRY *)sk_pop(ret->entries));
        }
    }
    c.p = *pp;
    c.max = (length == 0) ? (0) : (c.p + length);

    if (!asn1_GetSequence(&c, &length)) {
        c.line = 187;
        goto err;
    }

    for (;;) {
        if (((c.inf & 1) == 0) ? (c.slen <= 0) : (c.eos = ASN1_check_infinite_end(&c.p, c.slen))) {
            break;
        }
        c.q = c.p;
        if (d2i_ASN1_SET(&ret->entries, &c.p, c.slen, (char *(*)())d2i_X509_NAME_ENTRY,
                         (void (*)())X509_NAME_ENTRY_free, 17, 0x00) == ((void *)0)) {
            c.line = 192;
            goto err;
        }
        c.slen -= c.p - c.q;

        for (; idx < ret->entries->num; idx++) {
            ((X509_NAME_ENTRY *)ret->entries->data[idx])->set = set;
        }

        set++;
    }

    i = (int)(c.p - orig);
    if (!BUF_MEM_grow(ret->bytes, i)) {
        goto err;
    }
    memcpy(ret->bytes->data, orig, i);
    ret->bytes->length = i;
    ret->modified = 0;
    if (!asn1_Finish(&c)) {
        c.line = 207;
        goto err;
    }
    *pp = c.p;
    if (a != ((void *)0)) {
        *a = ret;
    }
    return ret;

err:
    ERR_put_error(13, 167, c.error, (void *)0, 0);

    asn1_add_error(*pp, (int)(c.q - (*pp)));
    if ((ret != ((void *)0)) && ((a == ((void *)0)) || ((*a) != ret))) {
        X509_NAME_free(ret);
    }
    return (void *)0;
}
