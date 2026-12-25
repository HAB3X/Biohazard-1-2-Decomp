// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00B9FA40.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: i2d_X509_NAME.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9FA40.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - packed item (ASN.1, DER): the standard layout certificates and keys are stored in: each item is a kind number, a
     length and its contents, and items can hold other items. To pack is to write one; to unpack is to read one.
   - certificate (X.509): a server's signed identity card: its name, its public key, and a signature from someone who
     vouches for it.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

typedef unsigned int size_t;

extern void *memcpy(void *, const void *, size_t);

typedef struct buf_mem_st {
    int length;
    char *data;
    int max;
} BUF_MEM;

typedef struct X509_name_st {
    unsigned char reserved_0000[8];
    int modified;
    BUF_MEM *bytes;
    unsigned char reserved_0010[8];
} X509_NAME;

extern int i2d_X509_NAME_entries(X509_NAME *a);

/* Writes a certificate name as packed bytes. A name keeps a packed copy of itself; when the name has changed the copy
   is made again first (i2d_X509_NAME_entries). With output given, the copy's bytes are copied there. Out: the length
   in bytes, or below 0 when the copy cannot be made.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00B9FA40.c func_00B9FA40
int i2d_X509_NAME(X509_NAME *a, unsigned char **pp) {
    int ret;
    if (a == ((void *)0)) {
        return 0;
    }
    if (a->modified) {
        ret = i2d_X509_NAME_entries(a);
        if (ret < 0) {
            return ret;
        }
    }
    ret = a->bytes->length;
    if (pp != ((void *)0)) {
        memcpy(*pp, a->bytes->data, ret);
        *pp += ret;
    }
    return ret;
}
