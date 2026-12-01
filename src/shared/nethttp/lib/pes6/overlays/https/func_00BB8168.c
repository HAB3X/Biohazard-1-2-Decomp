// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB8168.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_00C3EFA0 added
#define func_00BB3380 ERR_put_error
#define func_00BB6378 lh_retrieve
#define func_00BB8168 OBJ_nid2obj

extern void func_00BB3380(int lib, int func, int reason, char *file, int line);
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
extern ASN1_OBJECT D_00717258[140];
typedef struct added_obj_st {
    int type;
    ASN1_OBJECT *obj;
} ADDED_OBJ;
extern LHASH *D_00C3EFA0;


// src: PES6 src/overlays/https/func_00BB8168.c func_00BB8168
ASN1_OBJECT *func_00BB8168(int n) {
    ADDED_OBJ ad;
    ADDED_OBJ *adp;
    ASN1_OBJECT ob;
    if ((n >= 0) && (n < 140)) {
        if ((n != 0) && (D_00717258[n].nid == 0)) {
            func_00BB3380(8, 103, 101, 0, 0);
            return 0;
        }
        return (ASN1_OBJECT *)(&D_00717258[n]);
    } else if (D_00C3EFA0 == 0)
        return 0;
    else {
        ad.type = 3;
        ad.obj = &ob;
        ob.nid = n;
        adp = (ADDED_OBJ *)func_00BB6378(D_00C3EFA0, (char *)(&ad));
        if (adp != 0)
            return adp->obj;
        else {
            func_00BB3380(8, 103, 101, 0, 0);
            return 0;
        }
    }
}
