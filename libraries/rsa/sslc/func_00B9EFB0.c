// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00B9EFB0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: ASN1_get_object.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9EFB0.c.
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

extern int asn1_get_length(unsigned char **pp, int *inf, long *rl, int max);

/* Reads the head of a packed item: its kind number (such as 2 for a whole number), its class (who defined the kind:
   the rules themselves, or a numbered wrapper) and its length, and moves the read position to its contents. Out: two
   marks: 0x20 when the item holds other items, 1 when its length is open-ended; 0x80 is added, with an error noted,
   when the head is bad or the item runs past the data.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00B9EFB0.c func_00B9EFB0
int ASN1_get_object(unsigned char **pp, long *plength, int *ptag, int *pclass, long omax) {
    int i;
    int ret;
    long l;
    unsigned char *p = *pp;
    int tag;
    int xclass;
    int inf;
    long max = omax;
    if (!max) {
        goto err;
    }
    ret = (*p) & 0x20;
    xclass = (*p) & 0xc0;
    i = (*p) & 0x1f;
    if (i == 0x1f) {
        p++;
        if ((--max) == 0) {
            goto err;
        }
        l = 0;
        while ((*p) & 0x80) {
            l <<= 7L;
            l |= (*(p++)) & 0x7f;
            if ((--max) == 0) {
                goto err;
            }
        }

        l <<= 7L;
        l |= (*(p++)) & 0x7f;
        tag = (int)l;
    } else {
        tag = i;
        p++;
        if ((--max) == 0) {
            goto err;
        }
    }
    *ptag = tag;
    *pclass = xclass;
    if (!asn1_get_length(&p, &inf, plength, (int)max)) {
        goto err;
    }
    *pp = p;
    return ret | inf;
err:
    ERR_put_error(13, 107, 120, (void *)0, 0);

    return 0x80;
}
