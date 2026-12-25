// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00B9FFD8.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: X509_NAME_free.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9FFD8.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - certificate (X.509): a server's signed identity card: its name, its public key, and a signature from someone who
     vouches for it.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/mem.h"
#include "nethttp/sslc/stack.h"
#include "nethttp/sslc/asn1.h"

typedef struct buf_mem_st {
    int length;
    char *data;
    int max;
} BUF_MEM;

extern void BUF_MEM_free(BUF_MEM *a);

typedef struct X509_name_entry_st {
    ASN1_OBJECT *object;
    ASN1_STRING *value;
    int set;
    int size;
} X509_NAME_ENTRY;

typedef struct X509_name_st {
    unsigned char reserved_0000[4];
    STACK *entries;
    unsigned char reserved_0008[4];
    BUF_MEM *bytes;
    unsigned char reserved_0010[8];
} X509_NAME;

extern void X509_NAME_ENTRY_free(X509_NAME_ENTRY *a);

/* Frees a certificate-name record with all its parts.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00B9FFD8.c func_00B9FFD8
void X509_NAME_free(X509_NAME *a) {
    BUF_MEM_free(a->bytes);
    sk_pop_free(a->entries, X509_NAME_ENTRY_free);
    R_free((char *)((char *)a));
}
