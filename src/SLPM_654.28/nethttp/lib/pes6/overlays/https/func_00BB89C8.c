// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB89C8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9E8D0 ASN1_OBJECT_new
#define func_00BB3380 ERR_put_error
#define func_00BB89C8 OBJ_dup
#define func_00BC0A38 R_malloc
#define func_00BC0A88 R_free

typedef unsigned int size_t;
size_t func_001C80F0__as_strlen(const char *) __asm__("strlen");
extern void func_00BC0A88(void *);
extern void *func_00BC0A38(size_t __size);
extern void *memcpy(void *, const void *, size_t);
extern size_t func_001C80F0__as_strlen(const char *);
extern void func_00BB3380(int lib, int func, int reason, char *file, int line);
typedef struct asn1_object_st {
    char *sn;
    char *ln;
    int nid;
    int length;
    unsigned char *data;
    int flags;
} ASN1_OBJECT;
extern ASN1_OBJECT *func_00B9E8D0(void);


// src: PES6 src/overlays/https/func_00BB89C8.c func_00BB89C8
ASN1_OBJECT *func_00BB89C8(ASN1_OBJECT *o) {
    ASN1_OBJECT *r;
    int i;
    if (o == ((void *)0))
        return (void *)0;
    if (!(o->flags & 0x01))
        return o;
    r = (ASN1_OBJECT *)func_00B9E8D0();
    if (r == ((void *)0)) {
        func_00BB3380(8, 101, 2061, (void *)0, 0);
        return (void *)0;
    }
    r->data = (unsigned char *)func_00BC0A38(o->length);
    if (r->data == ((void *)0))
        goto err;
    memcpy(r->data, o->data, o->length);
    r->length = o->length;
    r->nid = o->nid;
    r->ln = (r->sn = (void *)0);
    if (o->ln != ((void *)0)) {
        i = func_001C80F0__as_strlen(o->ln) + 1;
        r->ln = (char *)func_00BC0A38(i);
        if (r->ln == ((void *)0))
            goto err;
        memcpy(r->ln, o->ln, i);
    }
    if (o->sn != ((void *)0)) {
        i = func_001C80F0__as_strlen(o->sn) + 1;
        r->sn = (char *)func_00BC0A38(i);
        if (r->sn == ((void *)0))
            goto err;
        memcpy(r->sn, o->sn, i);
    }
    r->flags = o->flags | ((0x01 | 0x04) | 0x08);
    return r;
err:
    func_00BB3380(8, 101, 1 | 32, (void *)0, 0);

    if (r != ((void *)0)) {
        if (r->ln != ((void *)0))
            func_00BC0A88((char *)r->ln);
        if (r->data != ((void *)0))
            func_00BC0A88((char *)r->data);
        func_00BC0A88((char *)r);
    }
    return (void *)0;
}
