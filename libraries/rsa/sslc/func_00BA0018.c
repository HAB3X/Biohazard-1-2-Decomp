// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BA0018.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: X509_NAME_ENTRY_new.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA0018.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - string record: a record holding a run of bytes, its length and its kind.
   - certificate (X.509): a server's signed identity card: its name, its public key, and a signature from someone who
     vouches for it.
   - error noted: the library writes a fault number to its error list; no player ever sees it.
   - @bug: a mistake in the original code, kept because the game has it.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"
#include "nethttp/sslc/mem.h"

typedef unsigned int size_t;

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

extern ASN1_STRING *ASN1_STRING_new(void);

typedef struct X509_name_entry_st {
    int reserved00;
    ASN1_OBJECT *object;
    ASN1_STRING *value;
    int set;
    int size;
} X509_NAME_ENTRY;

/* Makes an empty record for one part of a certificate name, with an empty string record for its text. Out: the
   record, or nothing with an error noted.
   @bug: when the string record cannot be made (ASN1_STRING_new fails), the part's record is never freed (a memory
   leak) and no error is noted.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BA0018.c func_00BA0018
X509_NAME_ENTRY *X509_NAME_ENTRY_new() {
    X509_NAME_ENTRY *ret = (void *)0;
    ASN1_CTX c;
    if ((ret = (X509_NAME_ENTRY *)R_malloc(sizeof(X509_NAME_ENTRY))) == ((void *)0)) {
        c.line = 238;
        goto err2;
    }

    ret->reserved00 = 0;
    ret->object = (void *)0;
    ret->set = 0;
    if ((ret->value = ASN1_STRING_new()) == ((void *)0)) {
        return (void *)0;
    }
    return ret;
err2:
    ERR_put_error(13, 211, 1 | 32, (void *)0, 0);

    return (void *)0;
}
