// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > obj_0015A2E0.gcc_1.c */
/* NETHTTP.BIN: SSL-C: the RSA public-key decoding table, and the callback RSA verifies an octet string with.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/cvfs/obj_0015A2E0.gcc.c.
   It runs when the game opens a secure connection (a scrambled link to its online servers).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* The script itself, in read-only data; the address name is all the tree has. */
extern char D_00718928[];
/* Where this signature-checking routine is kept; the address name is all the tree has. */
extern int (*D_0071872C)();

/* Gives a script (a list of steps the library's packer runs to write or read a key in its standard packed form): this
   one reads an RSA public key. PK_decode_rsa_public_key uses it.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DMC3 src/lib/cri/cvfs/obj_0015A2E0.gcc.c func_0015A348
void *OP_rsa_pkcs1_public_key_decode(void) {
    return D_00718928;
}

/* Stores the routine that checks an RSA signature over a packed byte string (a string of bytes in the standard packed
   form). A signature is a mark made with a private key and checked with the public key. SSL_enable_RSA calls it.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DMC3 src/lib/cri/cvfs/obj_0015A2E0.gcc.c func_0015A368
void RSA_set_ASN1_OCTET_verify_cb(int (*cb)()) {
    D_0071872C = cb;
}
