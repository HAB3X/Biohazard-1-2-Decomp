// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB3590.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   ERR_peek_error: reads the oldest recorded error without taking it.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB3590.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

extern unsigned long err_get_error_values(int consume, char **file, int *line, char **data, int *flags);

/* Looks at the oldest error on the running job's list without taking it off. Out: its packed number, or 0.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB3590.c func_00BB3590
unsigned long ERR_peek_error(void) {
    return err_get_error_values(0, 0, 0, 0, 0);
}
