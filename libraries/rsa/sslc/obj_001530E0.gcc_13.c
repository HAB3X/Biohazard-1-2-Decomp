// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > obj_001530E0.gcc_13.c */
/* NETHTTP.BIN: SSL-C's PK_METH_rsa_pkcs1: returns its table.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/cvfs/obj_001530E0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

extern char D_00718578[];

/* Gives the set of methods for RSA (a key-pair method; see libraries/README.md) with the standard filling
   (PKCS #1: the padding that brings short data up to the key's size).
   Name: worked out from what it does. Used by the game's secure (HTTPS) online link and the DNAS check (Sony's
   online disc check); called by crypto_sslc_rsa_private_decrypt_init, crypto_sslc_rsa_private_encrypt_init,
   crypto_sslc_rsa_public_decrypt_init and crypto_sslc_rsa_public_encrypt_init.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DMC3 src/lib/cri/cvfs/obj_001530E0.gcc.c func_001530E0
void *PK_METH_rsa_pkcs1(void) {
    return D_00718578;
}
