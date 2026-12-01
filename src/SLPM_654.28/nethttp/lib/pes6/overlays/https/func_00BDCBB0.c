// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDCBB0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB8B50 OBJ_cmp
#define func_00BDCBB0 X509_NAME_cmp

typedef unsigned int size_t;
int func_001C4698__as_memcmp(const void *, const void *, size_t) __asm__("memcmp");
extern int func_001C4698__as_memcmp(const void *, const void *, size_t);
typedef struct stack_st {
    int num;
    char **data;
    unsigned char reserved_08[12];
} STACK;
typedef struct asn1_object_st ASN1_OBJECT;
typedef struct asn1_string_st {
    int length;
    unsigned char reserved_04[4];
    unsigned char *data;
    unsigned char reserved_0c[12];
} ASN1_STRING;
extern int func_00BB8B50(ASN1_OBJECT *a, ASN1_OBJECT *b);
typedef struct X509_name_entry_st {
    unsigned char reserved_0000[4];
    ASN1_OBJECT *object;
    ASN1_STRING *value;
    int set;
} X509_NAME_ENTRY;
typedef struct X509_name_st {
    unsigned char reserved_0000[4];
    STACK *entries;
    unsigned char reserved_0008[16];
} X509_NAME;


// src: PES6 src/overlays/https/func_00BDCBB0.c func_00BDCBB0
int func_00BDCBB0(X509_NAME *a, X509_NAME *b) {
    int i;
    int j;
    X509_NAME_ENTRY *na;
    X509_NAME_ENTRY *nb;
    if (a->entries->num != b->entries->num)
        return a->entries->num - b->entries->num;
    for (i = a->entries->num - 1; i >= 0; i--) {
        na = (X509_NAME_ENTRY *)a->entries->data[i];
        nb = (X509_NAME_ENTRY *)b->entries->data[i];
        j = na->value->length - nb->value->length;
        if (j)
            return j;
        j = func_001C4698__as_memcmp(na->value->data, nb->value->data, na->value->length);
        if (j)
            return j;
        j = na->set - nb->set;
        if (j)
            return j;
    }

    for (i = a->entries->num - 1; i >= 0; i--) {
        na = (X509_NAME_ENTRY *)a->entries->data[i];
        nb = (X509_NAME_ENTRY *)b->entries->data[i];
        j = func_00BB8B50(na->object, nb->object);
        if (j)
            return j;
    }

    return 0;
}
