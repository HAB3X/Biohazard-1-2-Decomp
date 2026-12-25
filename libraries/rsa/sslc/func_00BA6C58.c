// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BA6C58.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   bn_sub_words: r = a - b over n words, returning the borrow.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA6C58.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* Subtracts one row of `n` digits from another of the same length into `r`, borrowing 1 from the next digit when a
   digit goes below 0; it does four digits a turn. Out: the borrow left over (0 or 1).
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BA6C58.c func_00BA6C58
unsigned long bn_sub_words(unsigned long *r, unsigned long *a, unsigned long *b, int n) {
    unsigned long t1;
    unsigned long t2;
    int c = 0;

    if (n <= 0) {
        return (unsigned long)0;
    }
    for (;;) {
        t1 = a[0];
        t2 = b[0];
        r[0] = (t1 - t2) - c;
        if (t1 != t2) {
            c = t1 < t2;
        }
        if ((--n) <= 0) {
            break;
        }
        t1 = a[1];
        t2 = b[1];
        r[1] = (t1 - t2) - c;
        if (t1 != t2) {
            c = t1 < t2;
        }
        if ((--n) <= 0) {
            break;
        }
        t1 = a[2];
        t2 = b[2];
        r[2] = (t1 - t2) - c;
        if (t1 != t2) {
            c = t1 < t2;
        }
        if ((--n) <= 0) {
            break;
        }
        t1 = a[3];
        t2 = b[3];
        r[3] = (t1 - t2) - c;
        if (t1 != t2) {
            c = t1 < t2;
        }
        if ((--n) <= 0) {
            break;
        }
        a += 4;
        b += 4;
        r += 4;
    }

    return c;
}
