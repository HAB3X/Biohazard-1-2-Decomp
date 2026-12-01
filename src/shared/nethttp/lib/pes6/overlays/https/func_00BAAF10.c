// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAAF10.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_001C34D0 getenv
#define func_00BAAF10 by_file_ctrl
#define func_00BAAFD0 X509_load_cert_file
#define func_00BB3380 ERR_put_error
#define func_00BDE240 X509_get_default_cert_file
#define func_00BDE260 X509_get_default_cert_file_env

extern char *func_001C34D0(const char *__string);
extern void func_00BB3380(int lib, int func, int reason, char *file, int line);
typedef struct x509_lookup_st X509_LOOKUP;
extern char *func_00BDE240(void);
extern char *func_00BDE260(void);
extern int func_00BAAFD0(X509_LOOKUP *ctx, char *file, int type);


// src: PES6 src/overlays/https/func_00BAAF10.c func_00BAAF10
int func_00BAAF10(X509_LOOKUP *ctx, int cmd, char *argp, long argl, char **ret) {
    int ok = 0;
    char *file;
    switch (cmd) {
    case 1:
        if (argl == 3) {
            ok = func_00BAAFD0(ctx, func_00BDE240(), 1);
            if (!ok) {
                func_00BB3380(11, 214, 157, 0, 0);
            } else {
                file = (char *)func_001C34D0(func_00BDE260());
                ok = func_00BAAFD0(ctx, file, 1);
            }
        } else
            ok = func_00BAAFD0(ctx, argp, (int)argl);
        break;
    }

    return ok != 0;
}
