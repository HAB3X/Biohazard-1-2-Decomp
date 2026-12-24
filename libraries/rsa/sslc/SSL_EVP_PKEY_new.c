// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > SSL_EVP_PKEY_new.c */
/* NETHTTP.BIN: SSL-C's SSL_EVP_PKEY_* names for EVP_PKEY's functions: each only calls the other.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxdvd.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

void *EVP_PKEY_new(const char *arg);
void EVP_PKEY_reference_inc(unsigned int pkey);
int EVP_PKEY_assign(void);

/* match: the arguments pass through untouched; the types are the donor's, which give these bytes */
/* Makes an empty key record (the secure-connection layer's name for EVP_PKEY_new).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DW4 src/cri/adxdvd.c ADXPS2_IsExistFileDvd
int SSL_EVP_PKEY_new(const char *arg) {
    return (int)EVP_PKEY_new(arg);
}

/* Counts one more user of a key record.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DW4 src/cri/adxdvd.c ADXPS2_SetDvdLayer
void SSL_EVP_PKEY_reference_inc(unsigned int pkey) {
    EVP_PKEY_reference_inc(pkey);
}

/* Puts a key into a key record (the secure-connection layer's name for EVP_PKEY_assign).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DW4 src/cri/adxdvd.c ADXPS2_GetDvdLayer
int SSL_EVP_PKEY_assign(void) {
    return EVP_PKEY_assign();
}
