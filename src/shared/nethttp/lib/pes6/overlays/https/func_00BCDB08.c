// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCDB08.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA31B8 BIO_free_all
#define func_00BCDB08 SSL_set_bio

typedef struct bio_st {
    unsigned char reserved_00[36];
    struct bio_st *next_bio;
    unsigned char reserved_28[32];
} BIO;
extern void func_00BA31B8(BIO *a);
typedef struct ssl_st {
    unsigned char reserved_00[12];
    BIO *rbio;
    BIO *wbio;
    BIO *bbio;
    unsigned char reserved_18[152];
} SSL;


// src: PES6 src/overlays/https/func_00BCDB08.c func_00BCDB08
void func_00BCDB08(SSL *s, BIO *rbio, BIO *wbio) {
    if (s->bbio != ((void *)0)) {
        if (s->wbio == s->bbio) {
            s->wbio = s->wbio->next_bio;
            s->bbio->next_bio = (void *)0;
        }
    }
    if ((s->rbio != ((void *)0)) && (s->rbio != rbio))
        func_00BA31B8(s->rbio);
    if (((s->wbio != ((void *)0)) && (s->wbio != wbio)) && (s->rbio != s->wbio))
        func_00BA31B8(s->wbio);
    s->rbio = rbio;
    s->wbio = wbio;
}
