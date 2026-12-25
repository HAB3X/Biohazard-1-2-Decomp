// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BA5C50.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   bn_sqr_normal: squares n words: the cross products once, doubled, plus the squares.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA5C50.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

extern unsigned long bn_mul_add_words(unsigned long *rp, unsigned long *ap, int num, unsigned long w);

extern unsigned long bn_mul_words(unsigned long *rp, unsigned long *ap, int num, unsigned long w);

extern void bn_sqr_words(unsigned long *rp, unsigned long *ap, int num);

extern unsigned long bn_add_words(unsigned long *rp, unsigned long *ap, unsigned long *bp, int num);

/* Squares a row of `n` digits the schoolbook way, faster than a plain multiply: each product of two different digits
   (a cross product) appears twice in a square, so it is worked out once and the total doubled; then each digit's own
   square is added. `tmp` is scratch room for 2 * `n` digits.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BA5C50.c func_00BA5C50
void bn_sqr_normal(unsigned long *r, unsigned long *a, int n, unsigned long *tmp) {
    int i;
    int j;
    int max;
    unsigned long *ap;
    unsigned long *rp;
    max = n * 2;
    ap = a;
    rp = r;
    rp[0] = (rp[max - 1] = 0);
    rp++;
    j = n;
    if ((--j) > 0) {
        ap++;
        rp[j] = bn_mul_words(rp, ap, j, ap[-1]);
        rp += 2;
    }
    for (i = n - 2; i > 0; i--) {
        unsigned long digit = ap[0];
        j--;
        ap++;
        rp[j] = bn_mul_add_words(rp, ap, j, digit);
        rp += 2;
    }

    bn_add_words(r, r, r, max);
    bn_sqr_words(tmp, a, n);
    bn_add_words(r, r, tmp, max);
}
