// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB3560.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   ERR_get_error: takes the oldest recorded error.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB3560.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

extern unsigned long err_get_error_values(int consume, char **file, int *line, char **data, int *flags);

/* Takes the oldest error off the running job's list. Out: its packed number, or 0 when the list is empty.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB3560.c func_00BB3560
unsigned long ERR_get_error(void) {
    return err_get_error_values(1, 0, 0, 0, 0);
}
