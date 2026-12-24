// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > bn_mont_useit.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (bn_mont_useit.c).
   bn_mont_ctx_useit: the word method's init function, which does nothing.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/*
 * bn_mont_ctx_useit: the initFn of the word method.
 */

/* The built-in method's "start up" function: nothing to do. Out: 0.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/bn_mont_useit.c bn_mont_ctx_useit
int bn_mont_ctx_useit(void *ctx) {
    return 0;
}
