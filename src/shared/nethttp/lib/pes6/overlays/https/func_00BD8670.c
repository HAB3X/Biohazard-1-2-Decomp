// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BD8670.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BD8670 SSL_CIPHER_get_version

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
char *func_00BD8670(SSL_CIPHER *c) {
    int i;
    if (c == ((void *)0))
        return D_0071F540;
    i = (int)(c->id >> 24L);
    if (i == 3)
        return D_0071F548;
    else if (i == 2)
        return D_0071F308;
    else
        return D_0071F4B0;
}
