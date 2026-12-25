// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > obj_001530E0.gcc_8.c */
/* NETHTTP.BIN: SSL-C's EVP_md5: returns that algorithm's method table.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/cvfs/obj_001530E0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

int MD5_Final();
int MD5_Init();
int MD5_Update();
int RSA_sign();
int RSA_verify();

void *D_00716A98[18] = {
    (void *)0x4, (void *)0x8, (void *)0x10, (void *)MD5_Init, (void *)MD5_Update, (void *)MD5_Final,
    (void *)RSA_sign, (void *)RSA_verify, (void *)0x6, (void *)0x13, 0, 0,
    0, (void *)0x40, (void *)0x60, 0, 0, 0,
};

/* Gives the method record for the MD5 fingerprint (a 16-byte check number), signed with RSA (a key-pair
   method; see libraries/README.md).
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by SSL_library_evp_setup.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DMC3 src/lib/cri/cvfs/obj_001530E0.gcc.c func_001530E0
void *EVP_md5(void) {
    return D_00716A98;
}
