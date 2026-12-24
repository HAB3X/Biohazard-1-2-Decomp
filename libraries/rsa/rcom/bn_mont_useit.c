// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > bn_mont_useit.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (bn_mont_useit.c).
   bn_mont_ctx_useit: the word method's init function, which does nothing.
   Games: Both games (File 1's Japanese and US discs, and File 2). Versions: Japanese. */

/*
 * bn_mont_ctx_useit: the initFn of the word method.
 */

// src: OPENBN ref/rcom-1.1.0/bn_mont_useit.c bn_mont_ctx_useit
int bn_mont_ctx_useit(void *ctx) {
    return 0;
}
