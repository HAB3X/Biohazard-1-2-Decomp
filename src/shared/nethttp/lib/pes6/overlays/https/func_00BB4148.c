// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB4148.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB3380 ERR_put_error
#define func_00BB3F00 EVP_EncryptUpdate
#define func_00BB4148 EVP_DecryptFinal

extern void func_00BB3380(int lib, int func, int reason, char *file, int line);
typedef struct evp_cipher_st {
    unsigned char reserved_00[4];
    int block_size;
    unsigned char reserved_08[20];
} EVP_CIPHER;
typedef struct evp_cipher_ctx_st {
    EVP_CIPHER *cipher;
    unsigned char reserved_04[4];
    int buf_len;
    unsigned char reserved_0c[64];
    unsigned char buf[8];
    unsigned char reserved_54[8300];
} EVP_CIPHER_CTX;
extern void func_00BB3F00(EVP_CIPHER_CTX *ctx, unsigned char *out, int *outl, unsigned char *in,
                          int inl);


// src: PES6 src/overlays/https/func_00BB4148.c func_00BB4148
int func_00BB4148(EVP_CIPHER_CTX *ctx, unsigned char *out, int *outl) {
    int i;
    int b;
    int n;
    *outl = 0;
    b = ctx->cipher->block_size;
    if (b > 1) {
        if (ctx->buf_len != b) {
            func_00BB3380(6, 111, 121, (void *)0, 0);
            return 0;
        }
        func_00BB3F00(ctx, ctx->buf, &n, ctx->buf, 0);
        if (n != b)
            return 0;
        n = ctx->buf[b - 1];
        if (n > b) {
            func_00BB3380(6, 111, 116, (void *)0, 0);
            return 0;
        }
        for (i = 0; i < n; i++) {
            if (ctx->buf[--b] != n) {
                func_00BB3380(6, 111, 116, (void *)0, 0);
                return 0;
            }
        }

        n = ctx->cipher->block_size - n;
        for (i = 0; i < n; i++)
            out[i] = ctx->buf[i];

        *outl = n;
    } else
        *outl = 0;
    return 1;
}
