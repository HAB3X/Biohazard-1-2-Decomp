// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9D490.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9D240 d2i_ASN1_bytes
#define func_00B9D490 asn1_collate_primative
#define func_00B9EF68 ASN1_check_infinite_end
#define func_00B9F3D0 asn1_Finish
#define func_00B9F690 ASN1_STRING_free
#define func_00BAA5E0 BUF_MEM_grow
#define func_00BB3380 ERR_put_error
#define func_00BC0A88 R_free

typedef unsigned int size_t;
extern void func_00BC0A88(void *);
extern void *memcpy(void *, const void *, size_t);
typedef struct buf_mem_st {
    int length;
    char *data;
    int max;
} BUF_MEM;
extern int func_00BAA5E0(BUF_MEM *str, int len);
extern void func_00BB3380(int lib, int func, int reason, char *file, int line);
typedef struct asn1_ctx_st {
    unsigned char *p;
    int eos;
    int error;
    int inf;
    int tag;
    int xclass;
    long slen;
    unsigned char *max;
    unsigned char *q;
    unsigned char **pp;
    int line;
} ASN1_CTX;
typedef struct asn1_string_st {
    int length;
    int type;
    unsigned char *data;
    long flags;
} ASN1_STRING;
extern void func_00B9F690(ASN1_STRING *a);
extern int func_00B9F3D0(ASN1_CTX *c);
extern int func_00B9EF68(unsigned char **p, long len);
extern ASN1_STRING *func_00B9D240(ASN1_STRING **a, unsigned char **pp, long length, int Ptag,
                                  int Pclass);


// src: PES6 src/overlays/https/func_00B9D490.c func_00B9D490
int func_00B9D490(ASN1_STRING *a, ASN1_CTX *c) {
    ASN1_STRING *os = (void *)0;
    BUF_MEM b;
    int num;
    b.length = 0;
    b.max = 0;
    b.data = (void *)0;
    if (a == ((void *)0)) {
        c->error = 3 | 32;
        goto err;
    }
    num = 0;
    for (;;) {
        if (c->inf & 1) {
            c->eos = func_00B9EF68(&c->p, (long)(c->max - c->p));
            if (c->eos)
                break;
        } else {
            if (c->slen <= 0)
                break;
        }
        c->q = c->p;
        if (func_00B9D240(&os, &c->p, c->max - c->p, c->tag, c->xclass) == ((void *)0)) {
            c->error = 2061;
            goto err;
        }
        if (!func_00BAA5E0(&b, num + os->length)) {
            c->error = 2055;
            goto err;
        }
        memcpy(&b.data[num], os->data, os->length);
        if (!(c->inf & 1))
            c->slen -= c->p - c->q;
        num += os->length;
    }

    if (!func_00B9F3D0(c))
        goto err;
    a->length = num;
    if (a->data != ((void *)0))
        func_00BC0A88((char *)a->data);
    a->data = (unsigned char *)b.data;
    if (os != ((void *)0))
        func_00B9F690(os);
    return 1;
err:
    func_00BB3380(13, 103, c->error, (void *)0, 0);

    if (os != ((void *)0))
        func_00B9F690(os);
    if (b.data != ((void *)0))
        func_00BC0A88((char *)b.data);
    return 0;
}
