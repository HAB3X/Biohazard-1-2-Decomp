// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDD580.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BD9E98 sk_push
#define func_00BDD190 X509_LOOKUP_new
#define func_00BDD210 X509_LOOKUP_free
#define func_00BDD580 X509_STORE_add_lookup

typedef struct stack_st {
    int num;
    char **data;
    unsigned char reserved_08[12];
} STACK;
extern int func_00BD9E98(STACK *st, char *data);
typedef struct x509_lookup_method_st X509_LOOKUP_METHOD;
typedef struct x509_store_st {
    unsigned char reserved_00[8];
    STACK *get_cert_methods;
    unsigned char reserved_0c[20];
} X509_STORE;
typedef struct x509_lookup_st {
    unsigned char reserved_00[8];
    X509_LOOKUP_METHOD *method;
    unsigned char reserved_0c[4];
    X509_STORE *store_ctx;
} X509_LOOKUP;
extern X509_LOOKUP *func_00BDD190(X509_LOOKUP_METHOD *method);
extern void func_00BDD210(X509_LOOKUP *ctx);


// src: PES6 src/overlays/https/func_00BDD580.c func_00BDD580
X509_LOOKUP *func_00BDD580(X509_STORE *v, X509_LOOKUP_METHOD *m) {
    int i;
    STACK *sk;
    X509_LOOKUP *lu;
    sk = v->get_cert_methods;
    for (i = 0; i < sk->num; i++) {
        lu = (X509_LOOKUP *)sk->data[i];
        if (m == lu->method) {
            return lu;
        }
    }

    lu = func_00BDD190(m);
    if (lu == ((void *)0))
        return (void *)0;
    else {
        lu->store_ctx = v;
        if (func_00BD9E98(v->get_cert_methods, (char *)lu))
            return lu;
        else {
            func_00BDD210(lu);
            return (void *)0;
        }
    }
}
