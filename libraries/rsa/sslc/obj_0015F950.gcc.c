// cc: ee-gcc2.96 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > obj_0015F950.gcc.c */
/* NETHTTP.BIN: SSL-C: where a certificate verification failed, and why.
   From Devil May Cry 3's decomp (dmc3-decomp, CC0): src/lib/cri/sj/obj_0015F950.gcc.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

/* a certificate verification's state, as far as these reach it */
typedef struct {
    /* 0x00 */ char unk_00[0x20];
    /* 0x20 */ int error_depth;
    /* 0x24 */ int error;
} X509_STORE_CTX;

/* Gives how far up the chain the check failed (0 is the certificate being checked).
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); SSLCERT_normal_setup passes it on
   to be called.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DMC3 src/lib/cri/sj/obj_0015F950.gcc.c func_0015FC70
int X509_STORE_CTX_get_error_depth(const X509_STORE_CTX *ctx) {
    return ctx->error_depth;
}

/* Gives the reason a chain check failed.
   Name: from RSA's SSL-C 2.1.0 source (open-bn's copy; open-bn is Sony's published BB Navigator source). Used by the
   game's secure (HTTPS) online link and the DNAS check (Sony's online disc check); SSLCERT_normal_setup passes it on
   to be called.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: DMC3 src/lib/cri/sj/obj_0015F950.gcc.c func_0015FC78
int X509_STORE_CTX_get_error(const X509_STORE_CTX *ctx) {
    return ctx->error;
}
