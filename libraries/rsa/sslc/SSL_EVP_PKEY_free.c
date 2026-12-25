// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > SSL_EVP_PKEY_free.c */
/* NETHTTP.BIN: SSL-C's SSL_EVP_PKEY_free, which only calls EVP_PKEY_free.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxdvd.c.
   It runs when the game opens a secure connection (a scrambled link to its online servers).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

void EVP_PKEY_free(unsigned int pkey);

/* Frees a key record (the secure-connection layer's name for EVP_PKEY_free).
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DW4 src/cri/adxdvd.c ADXPS2_SetDvdLayer
void SSL_EVP_PKEY_free(unsigned int pkey) {
    EVP_PKEY_free(pkey);
}
