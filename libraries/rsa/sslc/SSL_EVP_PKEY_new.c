// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > SSL_EVP_PKEY_new.c */
/* NETHTTP.BIN: SSL-C's SSL_EVP_PKEY_* names for EVP_PKEY's functions: each only calls the other.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxdvd.c.
   It runs when the game opens a secure connection (a scrambled link to its online servers).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

void *EVP_PKEY_new(const char *arg);
void EVP_PKEY_reference_inc(unsigned int pkey);
int EVP_PKEY_assign(void);

/* Code note: each of these hands its arguments on unchanged; the types are the donor's, which rebuild the
   game's bytes. */
/* Makes an empty key record (the secure-connection layer's name for EVP_PKEY_new). Out: the record, or 0.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DW4 src/cri/adxdvd.c ADXPS2_IsExistFileDvd
int SSL_EVP_PKEY_new(const char *arg) {
    return (int)EVP_PKEY_new(arg);
}

/* Counts one more user of a key record, so it is not freed while still in use.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DW4 src/cri/adxdvd.c ADXPS2_SetDvdLayer
void SSL_EVP_PKEY_reference_inc(unsigned int pkey) {
    EVP_PKEY_reference_inc(pkey);
}

/* Puts a key into a key record (the secure-connection layer's name for EVP_PKEY_assign).
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DW4 src/cri/adxdvd.c ADXPS2_GetDvdLayer
int SSL_EVP_PKEY_assign(void) {
    return EVP_PKEY_assign();
}
