// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9FFD8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_00BA0090 X509_NAME_ENTRY_free
#define func_00B9FFD8 X509_NAME_free
#define func_00BAA588 BUF_MEM_free
#define func_00BC0A88 R_free
#define func_00BDA010 sk_pop_free

extern void func_00BC0A88(void *);
typedef struct stack_st {
    int num;
    char **data;
    int sorted;
    int num_alloc;
    int (*comp)();
} STACK;
extern void func_00BDA010(STACK *st, void (*func)());
typedef struct buf_mem_st {
    int length;
    char *data;
    int max;
} BUF_MEM;
extern void func_00BAA588(BUF_MEM *a);
typedef struct asn1_object_st {
    char *sn;
    char *ln;
    int nid;
    int length;
    unsigned char *data;
    int flags;
} ASN1_OBJECT;
typedef struct asn1_string_st {
    int length;
    int type;
    unsigned char *data;
    long flags;
} ASN1_STRING;
typedef struct X509_name_entry_st {
    ASN1_OBJECT *object;
    ASN1_STRING *value;
    int set;
    int size;
} X509_NAME_ENTRY;
typedef struct X509_name_st {
    unsigned char reserved_0000[4];
    STACK *entries;
    unsigned char reserved_0008[4];
    BUF_MEM *bytes;
    unsigned char reserved_0010[8];
} X509_NAME;
extern void D_00BA0090(X509_NAME_ENTRY *a);


// src: PES6 src/overlays/https/func_00B9FFD8.c func_00B9FFD8
void func_00B9FFD8(X509_NAME *a) {
    func_00BAA588(a->bytes);
    func_00BDA010(a->entries, D_00BA0090);
    func_00BC0A88((char *)((char *)a));
}
