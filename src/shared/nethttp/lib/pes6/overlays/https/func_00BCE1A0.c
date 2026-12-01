// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCE1A0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BCE1A0 ssl_get_ciphers_by_id

typedef struct stack_st STACK;
typedef struct ssl_ctx_st {
    unsigned char reserved_00[20];
    STACK *cipher_list_by_id;
    unsigned char reserved_18[168];
} SSL_CTX;
typedef struct ssl_st {
    unsigned char reserved_00[100];
    STACK *cipher_list_by_id;
    unsigned char reserved_68[116];
    SSL_CTX *ctx;
} SSL;


// src: PES6 src/overlays/https/func_00BCE1A0.c func_00BCE1A0
STACK *func_00BCE1A0(SSL *s) {
    if ((s != ((void *)0)) && (s->cipher_list_by_id != ((void *)0))) {
        return s->cipher_list_by_id;
    } else if (((s != ((void *)0)) && (s->ctx != ((void *)0))) &&
               (s->ctx->cipher_list_by_id != ((void *)0))) {
        return s->ctx->cipher_list_by_id;
    }
    return (void *)0;
}
