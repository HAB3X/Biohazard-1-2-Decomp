// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00B9F740.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: asn1_add_error.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9F740.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

extern int sprintf(char *, const char *, ...);

extern void ERR_add_error_data(int num, ...);

extern char D_0071B2F8[];

extern char D_0071B300[];

extern char D_0071B308[];

extern char D_0071B318[];

/* Attaches "address=... offset=..." to the newest error, to show where in the packed data reading failed.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00B9F740.c func_00B9F740
void asn1_add_error(unsigned char *address, int offset) {
    char buf1[16];
    char buf2[16];
    sprintf(buf1, D_0071B2F8 /* "%lu" */, (unsigned long)address);
    sprintf(buf2, D_0071B300 /* "%d" */, offset);
    ERR_add_error_data(4, D_0071B308 /* "address=" */, buf1, D_0071B318 /* " offset=" */, buf2);
}
