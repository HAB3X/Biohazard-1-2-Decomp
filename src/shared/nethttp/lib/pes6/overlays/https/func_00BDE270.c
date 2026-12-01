// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDE270.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BB3380 ERR_put_error
#define func_00BBA358 EVP_PKEY_copy_parameters
#define func_00BBA490 EVP_PKEY_missing_parameters
#define func_00BDCE40 X509_get_pubkey
#define func_00BDE270 X509_get_pubkey_parameters

typedef struct stack_st {
    int num;
    char **data;
    unsigned char reserved_08[12];
} STACK;
extern void func_00BB3380(int lib, int func, int reason, char *file, int line);
typedef struct evp_pkey_st EVP_PKEY;
extern int func_00BBA358(EVP_PKEY *to, EVP_PKEY *from);
extern int func_00BBA490(EVP_PKEY *pkey);
typedef struct x509_st X509;
extern EVP_PKEY *func_00BDCE40(X509 *x);


// src: PES6 src/overlays/https/func_00BDE270.c func_00BDE270
int func_00BDE270(EVP_PKEY *pkey, STACK *chain) {
    EVP_PKEY *ktmp = (void *)0;
    EVP_PKEY *ktmp2;
    int i;
    int j;
    if ((pkey != ((void *)0)) && (!func_00BBA490(pkey)))
        return 1;
    for (i = 0; i < chain->num; i++) {
        ktmp = func_00BDCE40((X509 *)chain->data[i]);
        if (ktmp == ((void *)0)) {
            func_00BB3380(11, 223, 162, (void *)0, 0);
            return 0;
        }
        if (!func_00BBA490(ktmp))
            break;
        else {
            ktmp = (void *)0;
        }
    }

    if (ktmp == ((void *)0)) {
        func_00BB3380(11, 223, 161, (void *)0, 0);
        return 0;
    }
    for (j = i - 1; j >= 0; j--) {
        ktmp2 = func_00BDCE40((X509 *)chain->data[j]);
        func_00BBA358(ktmp2, ktmp);
    }

    if (pkey != ((void *)0))
        func_00BBA358(pkey, ktmp);
    return 1;
}
