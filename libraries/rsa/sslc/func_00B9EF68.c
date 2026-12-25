// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00B9EF68.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: ASN1_check_infinite_end.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9EF68.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - read position: how far the reader has got in the packed bytes; it moves on past each item read.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* Says whether the read position is at the two zero bytes that end an open-ended item (one whose head gives no
   length, only "until the end mark"), stepping past them when it is. Out: 1 when at the end (or nothing is left), 0
   when not.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00B9EF68.c func_00B9EF68
int ASN1_check_infinite_end(unsigned char **p, long len) {
    if (len <= 0) {
        return 1;
    } else if (((len >= 2) && ((*p)[0] == 0)) && ((*p)[1] == 0)) {
        *p += 2;
        return 1;
    }
    return 0;
}
