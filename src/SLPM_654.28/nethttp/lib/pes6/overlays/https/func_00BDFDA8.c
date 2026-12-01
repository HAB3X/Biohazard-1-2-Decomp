// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDFDA8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9EA80 ASN1_PRINTABLE_type
#define func_00B9F528 ASN1_STRING_set
#define func_00BDFDA8 X509_NAME_ENTRY_set_data

typedef unsigned int size_t;
size_t func_001C80F0__as_strlen(const char *) __asm__("strlen");
extern size_t func_001C80F0__as_strlen(const char *);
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
extern int func_00B9F528(ASN1_STRING *str, unsigned char *data, int len);
extern int func_00B9EA80(unsigned char *s, int max);
typedef struct X509_name_entry_st {
    unsigned char reserved_0000[8];
    ASN1_STRING *value;
    unsigned char reserved_000c[4];
} X509_NAME_ENTRY;


// src: PES6 src/overlays/https/func_00BDFDA8.c func_00BDFDA8
int func_00BDFDA8(X509_NAME_ENTRY *ne, int type, unsigned char *bytes, int len) {
    int i;
    if ((ne == ((void *)0)) || ((bytes == ((void *)0)) && (len != 0)))
        return 0;
    if (len < 0)
        len = func_001C80F0__as_strlen((char *)bytes);
    i = func_00B9F528(ne->value, bytes, len);
    if (!i)
        return 0;
    if (type != (-1)) {
        if (type == (-2))
            ne->value->type = func_00B9EA80(bytes, len);
        else
            ne->value->type = type;
    }
    return 1;
}
