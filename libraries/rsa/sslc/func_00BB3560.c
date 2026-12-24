// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB3560.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   ERR_get_error: takes the oldest recorded error.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB3560.c.
   Games: Both games (File 1's Japanese and US discs, and File 2). Versions: Japanese. */

extern unsigned long err_get_error_values(int consume, char **file, int *line, char **data, int *flags);

// src: PES6 src/overlays/https/func_00BB3560.c func_00BB3560
unsigned long ERR_get_error(void) {
    return err_get_error_values(1, 0, 0, 0, 0);
}
