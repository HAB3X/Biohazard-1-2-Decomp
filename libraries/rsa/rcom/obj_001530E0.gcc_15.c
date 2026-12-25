// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > rcom > obj_001530E0.gcc_15.c */
/* NETHTTP.BIN: SSL-C's OP_rsa_pkcs1_public_key_encode: returns its table.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/cvfs/obj_001530E0.gcc.c.
   It runs when the game opens a secure connection (a scrambled link to its online servers).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* The script itself, in read-only data; the address name is all the tree has. */
extern char D_00718970[];

/* Gives a script (a list of steps the library's packer runs to write or read a key in its standard packed form): this
   one writes an RSA public key. PK_encode_rsa_public_key uses it.
   Name: from Monster Hunter 1's symbols. Runs when the game opens a secure connection online, and during the DNAS
   check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DMC3 src/lib/cri/cvfs/obj_001530E0.gcc.c func_001530E0
void *OP_rsa_pkcs1_public_key_encode(void) {
    return D_00718970;
}
