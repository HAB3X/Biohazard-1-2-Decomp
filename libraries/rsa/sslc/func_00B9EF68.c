// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00B9EF68.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: ASN1_check_infinite_end.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9EF68.c.
   Games: Both games (File 1's Japanese and US discs, and File 2). Versions: Japanese. */

// src: PES6 src/overlays/https/func_00B9EF68.c func_00B9EF68
int ASN1_check_infinite_end(unsigned char **p, long len) {
    if (len <= 0) {
        return 1;
    } else if (((len >= 2) && ((*p)[0] == 0)) && ((*p)[1] == 0)) {
        *p += 2;
        return 1;
    }
    return 0;
}
