// cc: ee-gcc2.9-991111 -O2 -G0 -Iinclude/newlib -Iinclude/gcc
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > bn_mont_useit.c */
/* NETHTTP.BIN: RSA RCOM 1.1.0, the crypto component under SSL-C (bn_mont_useit.c).
   bn_mont_ctx_useit: the word method's init function, which does nothing.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */


/* The built-in method's "start up" function: nothing to do. Out: 0.
   Name: from Monster Hunter's symbol table (the same code), which is RCOM's own name. The method table calls it
   through a stored function.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: OPENBN ref/rcom-1.1.0/bn_mont_useit.c bn_mont_ctx_useit
int bn_mont_ctx_useit(void *ctx) {
    return 0;
}
