// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > obj_001530E0.gcc_10.c */
/* NETHTTP.BIN: SSL-C's EVP_sha1_digest: returns that algorithm's method table.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/cvfs/obj_001530E0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

int SHA1_Final();
int SHA1_Init();
int SHA1_Setup();
int SHA1_Update();

void *D_00716B28[18] = {
    (void *)0x40, (void *)0x41, (void *)0x14, (void *)SHA1_Init, (void *)SHA1_Update, (void *)SHA1_Final,
    0, 0, 0, 0, 0, 0,
    0, (void *)0x40, (void *)0xC4, (void *)SHA1_Setup, 0, 0,
};

/* Gives the method record for the SHA-1 fingerprint (a 20-byte check number worked out from data; see
   libraries/README.md) by itself (no signing).
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by R_rand_meth_sha1 and
   ssl3_generate_key_block; the library reaches it through a table of functions.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DMC3 src/lib/cri/cvfs/obj_001530E0.gcc.c func_001530E0
void *EVP_sha1_digest(void) {
    return D_00716B28;
}
