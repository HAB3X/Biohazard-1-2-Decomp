// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00B9F0E0.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: asn1_get_length.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9F0E0.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - packed item (ASN.1, DER): the standard layout certificates and keys are stored in: each item is a kind number, a
     length and its contents, and items can hold other items. To pack is to write one; to unpack is to read one.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* Reads the length field of a packed item: one byte for a length up to 127; for a longer one, a byte of 0x80 plus a
   count, then that many bytes of length; or the single byte 0x80, the mark for "open-ended" (sets `inf`). Out: 1, or
   0 on a bad field.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00B9F0E0.c func_00B9F0E0
int asn1_get_length(unsigned char **pp, int *inf, long *rl, int max) {
    unsigned char *p = *pp;
    long ret = 0;
    int i;
    if ((max--) < 1) {
        return 0;
    }
    if ((*p) == 0x80) {
        *inf = 1;
        ret = 0;
        p++;
    } else {
        *inf = 0;
        i = (*p) & 0x7f;
        if ((*(p++)) & 0x80) {
            if (i > sizeof(*rl)) {
                return 0;
            }
            if ((max--) == 0) {
                return 0;
            }
            while ((i--) > 0) {
                ret <<= 8L;
                ret |= *(p++);
                if ((max--) == 0) {
                    return 0;
                }
            }

        } else {
            ret = i;
        }
    }
    if (ret < 0) {
        return 0;
    }
    *pp = p;
    *rl = ret;
    return 1;
}
