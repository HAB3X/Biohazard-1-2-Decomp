// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB84B0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_00C3EFA0 added
#define func_00BB6378 lh_retrieve
#define func_00BB84B0 OBJ_sn2nid
#define func_00BB8570 OBJ_bsearch

typedef struct lhash_st LHASH;
extern char *func_00BB6378(LHASH *lh, char *data);
typedef struct asn1_object_st {
    char *sn;
    char *ln;
    int nid;
    int length;
    unsigned char *data;
    int flags;
} ASN1_OBJECT;
extern ASN1_OBJECT *D_00717F78[100];
typedef struct added_obj_st {
    int type;
    ASN1_OBJECT *obj;
} ADDED_OBJ;
extern LHASH *D_00C3EFA0;
extern int func_006E9828(ASN1_OBJECT **ap, ASN1_OBJECT **bp);
extern char *func_00BB8570(char *key, char *base, int num, int size, int (*cmp)());


// src: PES6 src/overlays/https/func_00BB84B0.c func_00BB84B0
int func_00BB84B0(char *s) {
    ASN1_OBJECT o;
    ASN1_OBJECT *oo = &o;
    ASN1_OBJECT **op;
    ADDED_OBJ ad;
    ADDED_OBJ *adp;
    o.sn = s;
    if (D_00C3EFA0 != 0) {
        ad.type = 1;
        ad.obj = &o;
        adp = (ADDED_OBJ *)func_00BB6378(D_00C3EFA0, (char *)(&ad));
        if (adp != 0)
            return adp->obj->nid;
    }
    op = (ASN1_OBJECT **)func_00BB8570((char *)(&oo), (char *)D_00717F78, 100,
                                       sizeof(ASN1_OBJECT *), (int (*)())func_006E9828);
    if (op == 0)
        return 0;
    return (*op)->nid;
}
