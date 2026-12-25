// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > EVP_CIPHER_key_length.c */
/* NETHTTP.BIN: SSL-C's EVP_CIPHER_key_length.
   The bytes are those of CRI accessors; the layouts are only what these read.
   From Digimon World 4's decomp (crashbashash/DW4_Decomp, used with the author's permission): src/cri/adxb.c.
   It runs when the game opens a secure connection (a scrambled link to its online servers).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

typedef struct {
    /* 0x00 */ int nid;
    /* 0x04 */ int block_size;
    /* 0x08 */ int key_len;
} EVP_CIPHER;

/* Gives how long a key a scrambling method wants, in bytes.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DW4 src/cri/adxb.c ADXB_GetAdxpd
int EVP_CIPHER_key_length(const EVP_CIPHER *cipher) {
    return cipher->key_len;
}
