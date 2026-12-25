// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BBB3D0.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   load_iv: reads num bytes of hex from a PEM header into an IV, advancing past them.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBB3D0.c.
   Words: PEM: a certificate or key written as plain text, between '-----BEGIN' and '-----END' lines; error report
   a/b/c: a note kept in a list for a developer (no player sees it); a is the library part, b the function, c the fault,
   and a fault of 2048 or more is one passed up from another part (2048 plus that part's number). Other words:
   libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"

/* Reads a starting value written as hexadecimal text from a heading line. Out: 1, or 0 with an error noted on a bad
   character.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Called only from code not yet turned into C.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BBB3D0.c func_00BBB3D0
int load_iv(unsigned char **fromp, unsigned char *to, int num) {
    int v;
    int i;
    unsigned char *from;
    from = *fromp;
    /* Clear the output, then read twice num hexadecimal digits (0-9, A-F or a-f), two to a byte, high half first. */
    for (i = 0; i < num; i++) {
        to[i] = 0;
    }

    num *= 2;
    for (i = 0; i < num; i++) {
        if (((*from) >= '0') && ((*from) <= '9')) {
            v = (*from) - '0';
        } else if (((*from) >= 'A') && ((*from) <= 'F')) {
            v = ((*from) - 'A') + 10;
        } else if (((*from) >= 'a') && ((*from) <= 'f')) {
            v = ((*from) - 'a') + 10;
        } else {
            /* Error report 9/101/103 (PEM text): the starting value in the headings has bad characters. */
            ERR_put_error(9, 101, 103, (void *)0, 0);
            return 0;
        }
        from++;
        to[i / 2] |= v << ((long)((!(i & 1)) * 4));
    }

    /* Move the caller's place past the digits. */
    *fromp = from;
    return 1;
}
