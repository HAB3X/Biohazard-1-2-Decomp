// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* NETHTTP.BIN: RSA SSL-C 2.1.0, the SSL protocol: SSL_CIPHER_get_version.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD8670.c. */

extern char D_0071F540[];

extern char D_0071F548[];

extern char D_0071F308[];

extern char D_0071F4B0[];

typedef struct ssl_cipher_st {
    int valid;
    char *name;
    unsigned long id;
    unsigned long algorithms;
    unsigned long algorithm2;
    unsigned long mask;
} SSL_CIPHER;

// src: PES6 src/overlays/https/func_00BD8670.c func_00BD8670
char *SSL_CIPHER_get_version(SSL_CIPHER *c) {
    int i;
    if (c == ((void *)0)) {
        return D_0071F540;
    }
    i = (int)(c->id >> 24L);
    if (i == 3) {
        return D_0071F548;
    } else if (i == 2) {
        return D_0071F308;
    } else {
        return D_0071F4B0;
    }
}
