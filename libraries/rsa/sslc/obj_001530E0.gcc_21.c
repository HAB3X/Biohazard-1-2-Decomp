// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > obj_001530E0.gcc_21.c */
/* NETHTTP.BIN: SSL-C's X509_get_default_cert_file_env: returns a fixed string.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/cvfs/obj_001530E0.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

extern char D_0071FA20[];

/* Gives the name of the setting that can override the standard certificate file.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); called by by_file_ctrl.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DMC3 src/lib/cri/cvfs/obj_001530E0.gcc.c func_001530E0
char *X509_get_default_cert_file_env(void) {
    return D_0071FA20;
}
