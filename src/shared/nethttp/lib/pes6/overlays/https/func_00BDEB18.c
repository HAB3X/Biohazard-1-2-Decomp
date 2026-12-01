// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDEB18.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB3380 ERR_put_error
#define func_00BDEB18 X509_EXTENSION_create_by_OBJ
#define func_00BDEC18 X509_EXTENSION_set_object
#define func_00BDEC70 X509_EXTENSION_set_critical
#define func_00BDECA0 X509_EXTENSION_set_data
#define func_00BE2060 X509_EXTENSION_new
#define func_00BE20F0 X509_EXTENSION_free

extern void func_00BB3380(int lib, int func, int reason, char *file, int line);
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
typedef struct X509_extension_st {
    ASN1_OBJECT *object;
    short critical;
    short netscape_hack;
    ASN1_STRING *value;
    long argl;
    char *argp;
    void (*ex_free)();
} X509_EXTENSION;
extern X509_EXTENSION *func_00BE2060(void);
extern void func_00BE20F0(X509_EXTENSION *a);
extern int func_00BDEC18(X509_EXTENSION *ex, ASN1_OBJECT *obj);
extern int func_00BDEC70(X509_EXTENSION *ex, int crit);
extern int func_00BDECA0(X509_EXTENSION *ex, ASN1_STRING *data);


// src: PES6 src/overlays/https/func_00BDEB18.c func_00BDEB18
X509_EXTENSION *func_00BDEB18(X509_EXTENSION **ex, ASN1_OBJECT *obj, int crit, ASN1_STRING *data) {
    X509_EXTENSION *ret;
    if ((ex == ((void *)0)) || ((*ex) == ((void *)0))) {
        if ((ret = func_00BE2060()) == ((void *)0)) {
            func_00BB3380(11, 222, 1 | 32, (void *)0, 0);
            return (void *)0;
        }
    } else
        ret = *ex;
    if (!func_00BDEC18(ret, obj))
        goto err;
    if (!func_00BDEC70(ret, crit))
        goto err;
    if (!func_00BDECA0(ret, data))
        goto err;
    if ((ex != ((void *)0)) && ((*ex) == ((void *)0)))
        *ex = ret;
    return ret;
err:
    if ((ex == ((void *)0)) || (ret != (*ex)))
        func_00BE20F0(ret);

    return (void *)0;
}
