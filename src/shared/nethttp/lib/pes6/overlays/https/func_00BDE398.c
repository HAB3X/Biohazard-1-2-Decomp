// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDE398.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9E310 i2t_ASN1_OBJECT
#define func_00BAA530 BUF_MEM_new
#define func_00BAA588 BUF_MEM_free
#define func_00BAA5E0 BUF_MEM_grow
#define func_00BB3380 ERR_put_error
#define func_00BB8220 OBJ_nid2sn
#define func_00BB8398 OBJ_obj2nid
#define func_00BC0A88 R_free
#define func_00BDE398 X509_NAME_oneline

extern char D_0071FA30[];
typedef unsigned int size_t;
size_t func_001C80F0__as_strlen(const char *) __asm__("strlen");
extern void func_00BC0A88(void *);
extern char D_00719AC0[17];
extern void *memcpy(void *, const void *, size_t);
extern size_t func_001C80F0__as_strlen(const char *);
typedef struct stack_st {
    int num;
    char **data;
    unsigned char reserved_08[12];
} STACK;
typedef struct buf_mem_st {
    unsigned char reserved_00[4];
    char *data;
    unsigned char reserved_08[4];
} BUF_MEM;
extern BUF_MEM *func_00BAA530(void);
extern void func_00BAA588(BUF_MEM *a);
extern int func_00BAA5E0(BUF_MEM *str, int len);
extern void func_00BB3380(int lib, int func, int reason, char *file, int line);
typedef struct asn1_object_st ASN1_OBJECT;
typedef struct asn1_string_st {
    int length;
    int type;
    unsigned char *data;
    unsigned char reserved_0c[12];
} ASN1_STRING;
extern int func_00B9E310(char *buf, int buf_len, ASN1_OBJECT *a);
extern char *func_00BB8220(int n);
extern int func_00BB8398(ASN1_OBJECT *o);
typedef struct X509_name_entry_st {
    unsigned char reserved_0000[4];
    ASN1_OBJECT *object;
    ASN1_STRING *value;
    unsigned char reserved_000c[4];
} X509_NAME_ENTRY;
typedef struct X509_name_st {
    unsigned char reserved_0000[4];
    STACK *entries;
    unsigned char reserved_0008[16];
} X509_NAME;


// src: PES6 src/overlays/https/func_00BDE398.c func_00BDE398
char *func_00BDE398(X509_NAME *a, char *buf, int len) {
    X509_NAME_ENTRY *ne;
    unsigned int i;
    int n;
    int lold;
    int l;
    int l1;
    int l2;
    int num;
    int j;
    int type;
    char *s;
    char *p;
    unsigned char *q;
    BUF_MEM *b = (void *)0;

    int gs_doit[4];
    char tmp_buf[80];
    if (a == ((void *)0))
        return D_0071FA30;
    if (buf == ((void *)0)) {
        if ((b = func_00BAA530()) == ((void *)0))
            goto err;
        if (!func_00BAA5E0(b, 200))
            goto err;
        b->data[0] = '\0';
        len = 200;
    }
    len--;
    l = 0;
    for (i = 0; ((int)i) < a->entries->num; i++) {
        ne = (X509_NAME_ENTRY *)a->entries->data[i];
        n = func_00BB8398(ne->object);
        if ((n == 0) || ((s = func_00BB8220(n)) == ((void *)0))) {
            func_00B9E310(tmp_buf, sizeof(tmp_buf), ne->object);
            s = tmp_buf;
        }
        l1 = func_001C80F0__as_strlen(s);
        type = ne->value->type;
        num = ne->value->length;
        q = ne->value->data;
        if ((type == 27) && ((num % 4) == 0)) {
            gs_doit[0] = (gs_doit[1] = (gs_doit[2] = (gs_doit[3] = 0)));
            for (j = 0; j < num; j++)
                if (q[j] != 0)
                    gs_doit[j & 3] = 1;

            if ((gs_doit[0] | gs_doit[1]) | gs_doit[2])
                gs_doit[0] = (gs_doit[1] = (gs_doit[2] = (gs_doit[3] = 1)));
            else {
                gs_doit[0] = (gs_doit[1] = (gs_doit[2] = 0));
                gs_doit[3] = 1;
            }
        } else
            gs_doit[0] = (gs_doit[1] = (gs_doit[2] = (gs_doit[3] = 1)));
        for (l2 = (j = 0); j < num; j++) {
            if (!gs_doit[j & 3])
                continue;
            l2++;
            if ((q[j] < ' ') || (q[j] > '~'))
                l2 += 3;
        }

        lold = l;
        l += ((1 + l1) + 1) + l2;
        if (b != ((void *)0)) {
            if (!func_00BAA5E0(b, l + 1))
                goto err;
            p = &b->data[lold];
        } else if (l > len) {
            break;
        } else
            p = &buf[lold];
        *(p++) = '/';
        memcpy(p, s, (unsigned int)l1);
        p += l1;
        *(p++) = '=';
        q = ne->value->data;
        for (j = 0; j < num; j++) {
            if (!gs_doit[j & 3])
                continue;
            n = q[j];
            if ((n < ' ') || (n > '~')) {
                *(p++) = '\\';
                *(p++) = 'x';
                *(p++) = D_00719AC0[(n >> 4) & 0x0f];
                *(p++) = D_00719AC0[n & 0x0f];
            } else
                *(p++) = n;
        }

        *p = '\0';
    }

    if (b != ((void *)0)) {
        p = b->data;
        func_00BC0A88((char *)((char *)b));
    } else
        p = buf;
    return p;
err:
    func_00BB3380(11, 230, 1 | 32, (void *)0, 0);

    if (b != ((void *)0))
        func_00BAA588(b);
    return (void *)0;
}
