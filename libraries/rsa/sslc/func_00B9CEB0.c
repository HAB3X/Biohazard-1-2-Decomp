// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00B9CEB0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: d2i_ASN1_BOOLEAN.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9CEB0.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - packed item (ASN.1, DER): the standard layout certificates and keys are stored in: each item is a kind number, a
     length and its contents, and items can hold other items. To pack is to write one; to unpack is to read one.
   - read position: how far the reader has got in the packed bytes; it moves on past each item read.
   - error noted: the library writes a fault number to its error list; no player ever sees it.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"

extern int ASN1_get_object(unsigned char **pp, long *plength, int *ptag, int *pclass, long omax);

/* Reads a packed yes/no value (kind 1, one content byte) and moves the read position past it; `a`, when given, gets
   the value too. Out: the value (0 for no, anything else for yes), or -1 with an error noted: reason 101 for a bad
   item head, 117 for an item of another kind, 108 for a length other than 1 byte.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00B9CEB0.c func_00B9CEB0
int d2i_ASN1_BOOLEAN(int *a, unsigned char **pp, long length) {
    int ret = -1;
    unsigned char *p;
    long len;
    int inf;
    int tag;
    int xclass;
    int i = 0;
    p = *pp;
    inf = ASN1_get_object(&p, &len, &tag, &xclass, length);
    if (inf & 0x80) {
        i = 101;
        goto err;
    }
    if (tag != 1) {
        i = 117;
        goto err;
    }
    if (len != 1) {
        i = 108;
        goto err;
    }
    ret = (int)(*(p++));
    if (a != ((void *)0)) {
        *a = ret;
    }
    *pp = p;
    return ret;
err:
    ERR_put_error(13, 125, i, (void *)0, 0);

    return ret;
}
