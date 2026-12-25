// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00B9F740.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: asn1_add_error.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9F740.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - packed item (ASN.1, DER): the standard layout certificates and keys are stored in: each item is a kind number, a
     length and its contents, and items can hold other items. To pack is to write one; to unpack is to read one.
   - error noted: the library writes a fault number to its error list; no player ever sees it.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

extern int sprintf(char *, const char *, ...);

extern void ERR_add_error_data(int num, ...);

extern char D_0071B2F8[];

extern char D_0071B300[];

extern char D_0071B308[];

extern char D_0071B318[];

/* Attaches the text "address=... offset=..." to the newest error in the error list, as extra detail for debug tools:
   `address` is where the packed data starts in memory and `offset` how many bytes in the reading failed.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00B9F740.c func_00B9F740
void asn1_add_error(unsigned char *address, int offset) {
    char buf1[16];
    char buf2[16];
    sprintf(buf1, D_0071B2F8 /* "%lu" */, (unsigned long)address);
    sprintf(buf2, D_0071B300 /* "%d" */, offset);
    ERR_add_error_data(4, D_0071B308 /* "address=" */, buf1, D_0071B318 /* " offset=" */, buf2);
}
