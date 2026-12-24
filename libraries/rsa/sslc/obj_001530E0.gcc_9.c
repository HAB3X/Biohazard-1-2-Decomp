// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > obj_001530E0.gcc_9.c */
/* NETHTTP.BIN: SSL-C's EVP_md5_digest: returns that algorithm's method table.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/cvfs/obj_001530E0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

int MD5_Final();
int MD5_Init();
int MD5_Update();

void *D_00716AE0[18] = {
    (void *)0x4, 0, (void *)0x10, (void *)MD5_Init, (void *)MD5_Update, (void *)MD5_Final,
    0, 0, 0, 0, 0, 0,
    0, (void *)0x40, (void *)0x60, 0, 0, 0,
};

/* Gives the method record for the MD5 fingerprint by itself (no signing).
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DMC3 src/lib/cri/cvfs/obj_001530E0.gcc.c func_001530E0
void *EVP_md5_digest(void) {
    return D_00716AE0;
}
