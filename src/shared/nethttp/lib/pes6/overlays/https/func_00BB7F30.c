// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB7F30.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9E938 ASN1_OBJECT_free
#define func_00BB7F30 cleanup3
#define func_00BC0A88 R_free

extern void func_00BC0A88(void *);
typedef struct asn1_object_st {
    char *sn;
    char *ln;
    int nid;
    int length;
    unsigned char *data;
    int flags;
} ASN1_OBJECT;
extern void func_00B9E938(ASN1_OBJECT *a);
typedef struct added_obj_st {
    int type;
    ASN1_OBJECT *obj;
} ADDED_OBJ;


// src: PES6 src/overlays/https/func_00BB7F30.c func_00BB7F30
void func_00BB7F30(ADDED_OBJ *a) {
    if ((--a->obj->nid) == 0)
        func_00B9E938(a->obj);
    func_00BC0A88((char *)a);
}
