// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00B9FF40.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: X509_NAME_new.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9FF40.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - certificate (X.509): a server's signed identity card: its name, its public key, and a signature from someone who
     vouches for it.
   - list (stack): a growing list of entries.
   - error noted: the library writes a fault number to its error list; no player ever sees it.
   - @bug: a mistake in the original code, kept because the game has it.
   - packed item (ASN.1, DER): the standard layout certificates and keys are stored in: each item is a kind number, a
     length and its contents, and items can hold other items. To pack is to write one; to unpack is to read one.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"
#include "nethttp/sslc/mem.h"
#include "nethttp/sslc/asn1.h"

typedef unsigned int size_t;

typedef struct buf_mem_st BUF_MEM;

extern BUF_MEM *BUF_MEM_new(void);

typedef struct stack_st_X509_NAME_ENTRY STACK_X509_NAME_ENTRY;

typedef struct X509_name_st {
    int reserved00;
    STACK_X509_NAME_ENTRY *entries;
    int modified;
    BUF_MEM *bytes;
    unsigned char reserved_0010[8];
} X509_NAME;

/* Makes an empty certificate-name record: an empty list of parts and an empty area for its packed copy, marked as
   changed so the copy is made when first needed. Out: the record, or nothing with an error noted.
   @bug: when the packed-copy area cannot be made (BUF_MEM_new fails), the record and its list are never freed (a
   memory leak) and no error is noted.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00B9FF40.c func_00B9FF40
X509_NAME *X509_NAME_new(void) {
    X509_NAME *ret = (void *)0;
    ASN1_CTX c;
    if ((ret = (X509_NAME *)R_malloc(sizeof(X509_NAME))) == ((void *)0)) {
        c.line = 219;
        goto err2;
    }

    ret->reserved00 = 0;
    if ((ret->entries = sk_new((void *)0)) == ((void *)0)) {
        c.line = 222;
        goto err2;
    }
    if ((ret->bytes = BUF_MEM_new()) == ((void *)0)) {
        return (void *)0;
    }
    ret->modified = 1;
    return ret;
err2:
    ERR_put_error(13, 212, 1 | 32, (void *)0, 0);

    return (void *)0;
}
