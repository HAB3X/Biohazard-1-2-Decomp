// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDED58.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BDED58 X509v3_data_type_by_NID
#define func_00BDEDE0 find_by_nid

typedef struct x509_extension_method_st {
    int nid;
    int data_type;
    int pack_type;
    void (*ex_clear)();
    int (*ex_get_bool)();
    int (*ex_set_bool)();
    int (*ex_get_str)();
    int (*ex_set_str)();
    char *(*ex_get_struct)();
    int (*ex_set_struct)();
    int (*a2i)();
    int (*i2a)();
} X509_EXTENSION_METHOD;
extern X509_EXTENSION_METHOD *func_00BDEDE0(int nid);

// src: PES6 src/overlays/https/func_00BDED58.c func_00BDED58
int func_00BDED58(int nid) {
    X509_EXTENSION_METHOD *x;
    x = func_00BDEDE0(nid);
    if (x == 0)
        return -1;
    else
        return x->data_type;
}
