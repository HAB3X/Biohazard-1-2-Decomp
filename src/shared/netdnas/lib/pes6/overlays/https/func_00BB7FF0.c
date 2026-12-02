// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB7FF0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the
   block below gives each one the Outbreak name of its address (a ported function the donor names by
   address takes Outbreak's name in the text). Everything else of the file is a declaration here. */
#define D_00C3EFA0 D_00757B70
#define func_00BB61D0 func_006E61C0
#define func_00BB7EB0 func_006E7EA0
#define func_00BB89C8 func_006E89B8
#define func_00BC0A38 func_006F09F0
#define func_00BC0A88 func_006F0A40

typedef unsigned int size_t;
extern void func_00BC0A88(void *);
extern void *func_00BC0A38(size_t __size);
typedef struct lhash_st LHASH;
extern char *func_00BB61D0(LHASH *lh, char *data);
typedef struct asn1_object_st {
    char *sn;
    char *ln;
    int nid;
    int length;
    unsigned char *data;
    int flags;
} ASN1_OBJECT;
extern ASN1_OBJECT *func_00BB89C8(ASN1_OBJECT *o);
typedef struct added_obj_st {
    int type;
    ASN1_OBJECT *obj;
} ADDED_OBJ;
extern LHASH *D_00C3EFA0;
extern int func_00BB7EB0();


// src: PES6 src/overlays/https/func_00BB7FF0.c func_00BB7FF0
int func_006E7FE0(ASN1_OBJECT *obj) {
    ASN1_OBJECT *o;
    ADDED_OBJ *ao[4];
    ADDED_OBJ *aop;
    int i;
    if (D_00C3EFA0 == ((void *)0))
        if (!func_00BB7EB0())
            return 0;
    if ((o = func_00BB89C8(obj)) == ((void *)0))
        goto err;
    ao[0] = (void *)0;
    ao[1] = (void *)0;
    ao[2] = (void *)0;
    ao[3] = (void *)0;
    ao[3] = (ADDED_OBJ *)func_00BC0A38(sizeof(ADDED_OBJ));
    if ((o->length != 0) && (obj->data != ((void *)0)))
        ao[0] = (ADDED_OBJ *)func_00BC0A38(sizeof(ADDED_OBJ));
    if (o->sn != ((void *)0))
        ao[1] = (ADDED_OBJ *)func_00BC0A38(sizeof(ADDED_OBJ));
    if (o->ln != ((void *)0))
        ao[2] = (ADDED_OBJ *)func_00BC0A38(sizeof(ADDED_OBJ));
    for (i = 0; i <= 3; i++) {
        if (ao[i] != ((void *)0)) {
            ao[i]->type = i;
            ao[i]->obj = o;
            aop = (ADDED_OBJ *)func_00BB61D0(D_00C3EFA0, (char *)ao[i]);
            if (aop != ((void *)0))
                func_00BC0A88((char *)aop);
        }
    }

    o->flags &= ~((0x01 | 0x04) | 0x08);
    return o->nid;
err:
    for (i = 0; i <= 3; i++)
        if (ao[i] != ((void *)0))
            func_00BC0A88((char *)ao[i]);

    if (o != ((void *)0))
        func_00BC0A88((char *)o);
    return 0;
}
