// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > obj_001530E0.gcc_5.c */
/* NETHTTP.BIN: SSL-C's EVP_enc_null: returns that algorithm's method table.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/cvfs/obj_001530E0.gcc.c.
   Games: Both games (File 1's Japanese and US discs, and File 2). Versions: Japanese. */

extern char n_cipher[];

// src: DMC3 src/lib/cri/cvfs/obj_001530E0.gcc.c func_001530E0
void *EVP_enc_null(void) {
    return n_cipher;
}
