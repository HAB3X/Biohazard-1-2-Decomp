// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCD328.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BACA78 SSLCERT_STORE_CTX_get_ex_new_index
#define func_00BCD328 SSL_get_ex_data_X509_STORE_CTX_idx

extern int func_00BACA78(long argl, char *argp, int (*new_func)(), int (*dup_func)(),
                         void (*free_func)());


extern char D_0071DF20[];
// src: PES6 src/overlays/https/func_00BCD328.c func_00BCD328
int func_00BCD328() {
    /* ssl_x509_store_ctx_idx is initialized to -1. */
    extern int D_00719268;
    if (D_00719268 < 0) {
        D_00719268 = func_00BACA78(0, D_0071DF20 /* "SSL for verify callback" */, (void *)0, (void *)0, (void *)0);
    }
    return D_00719268;
}
