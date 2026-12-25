// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > obj_00189E30.gcc.c */
/* NETHTTP.BIN: SSL-C's sk_pop_free: empties a stack and frees it.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/misc/obj_00189E30.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

void sk_clear();
void sk_free();

/* Frees every entry of a list with a given function, then the list.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by SSL_CTX_free, SSL_free,
   X509_CINF_free and others.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DMC3 src/lib/cri/misc/obj_00189E30.gcc.c func_00189F48
void sk_pop_free(int stack) {
    sk_clear(); /* match: the stack passes through */
    sk_free(stack);
}
