// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDF8E0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BDF8E0 X509_NAME_get_entry

typedef struct stack_st {
    int num;
    char **data;
    int sorted;
    int num_alloc;
    int (*comp)();
} STACK;
typedef struct buf_mem_st {
    int length;
    char *data;
    int max;
} BUF_MEM;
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
    unsigned char reserved_0008[16];
} X509_NAME;


// src: PES6 src/overlays/https/func_00BDF8E0.c func_00BDF8E0
X509_NAME_ENTRY *func_00BDF8E0(X509_NAME *name, int loc) {
    if (((name == ((void *)0)) || (name->entries->num <= loc)) || (loc < 0))
        return (void *)0;
    else
        return (X509_NAME_ENTRY *)name->entries->data[loc];
}
