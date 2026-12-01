// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9FAC8.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9F1A0 ASN1_put_object
#define func_00B9F348 ASN1_object_size
#define func_00B9F7B8 i2d_X509_NAME_ENTRY
#define func_00B9FAC8 i2d_X509_NAME_entries
#define func_00BAA5E0 BUF_MEM_grow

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
extern int func_00BAA5E0(BUF_MEM *str, int len);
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
extern void func_00B9F1A0(unsigned char **pp, int constructed, int length, int tag, int xclass);
extern int func_00B9F348(int constructed, int length, int tag);
typedef struct X509_name_entry_st {
    unsigned char reserved_0000[12];
    int set;
    int size;
} X509_NAME_ENTRY;
typedef struct X509_name_st {
    unsigned char reserved_0000[4];
    STACK *entries;
    int modified;
    BUF_MEM *bytes;
    unsigned char reserved_0010[8];
} X509_NAME;
extern int func_00B9F7B8(X509_NAME_ENTRY *a, unsigned char **pp);


// src: PES6 src/overlays/https/func_00B9FAC8.c func_00B9FAC8
int func_00B9FAC8(X509_NAME *a) {
    X509_NAME_ENTRY *ne;
    X509_NAME_ENTRY *fe = (void *)0;
    STACK *sk;
    BUF_MEM *buf = (void *)0;
    int set = 0;
    int r;
    int ret = 0;
    int i;
    unsigned char *p;
    int size = 0;
    sk = a->entries;
    for (i = 0; i < sk->num; i++) {
        ne = (X509_NAME_ENTRY *)sk->data[i];
        if (fe == ((void *)0)) {
            fe = ne;
            size = 0;
        }
        if (ne->set != set) {
            ret += func_00B9F348(1, size, 17);
            fe->size = size;
            fe = ne;
            size = 0;
            set = ne->set;
        }
        size += func_00B9F7B8(ne, (void *)0);
    }

    ret += func_00B9F348(1, size, 17);
    if (fe != ((void *)0))
        fe->size = size;
    r = func_00B9F348(1, ret, 16);
    buf = a->bytes;
    if (!func_00BAA5E0(buf, r))
        goto err;
    p = (unsigned char *)buf->data;
    func_00B9F1A0(&p, 1, ret, 16, 0x00);
    set = -1;
    for (i = 0; i < sk->num; i++) {
        ne = (X509_NAME_ENTRY *)sk->data[i];
        if (set != ne->set) {
            set = ne->set;
            func_00B9F1A0(&p, 1, ne->size, 17, 0x00);
        }
        func_00B9F7B8(ne, &p);
    }

    a->modified = 0;
    return r;
err:
    return -1;
}
