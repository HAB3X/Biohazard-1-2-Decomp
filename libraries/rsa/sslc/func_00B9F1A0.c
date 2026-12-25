// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00B9F1A0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: ASN1_put_object.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9F1A0.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - packed item (ASN.1, DER): the standard layout certificates and keys are stored in: each item is a kind number, a
     length and its contents, and items can hold other items. To pack is to write one; to unpack is to read one.
   - bit: one binary digit, 0 or 1; 8 bits make a byte.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

extern void asn1_put_length(unsigned char **pp, int length);

/* Writes the head of a packed item: its kind number, its class, whether it holds other items (`constructed`), and its
   length. A kind number of 31 or more takes extra bytes, 7 bits each. `constructed` 2 with length 0 writes the
   open-ended mark (0x80) instead of a length.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00B9F1A0.c func_00B9F1A0
void ASN1_put_object(unsigned char **pp, int constructed, int length, int tag, int xclass) {
    unsigned char *p = *pp;
    int i;
    i = (constructed) ? (0x20) : (0);
    i |= xclass & 0xc0;
    if (tag < 31) {
        *(p++) = i | (tag & 0x1f);
    } else {
        *(p++) = i | 0x1f;
        while (tag > 0x7f) {
            *(p++) = (tag & 0x7f) | 0x80;
            tag >>= 7;
        }

        *(p++) = tag & 0x7f;
    }
    if ((constructed == 2) && (length == 0)) {
        *(p++) = 0x80;
    } else {
        asn1_put_length(&p, length);
    }
    *pp = p;
}
