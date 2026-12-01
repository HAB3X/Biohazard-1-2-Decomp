// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAA860.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_001C34D0 getenv
#define func_00BAA860 dir_ctrl
#define func_00BAAA48 add_cert_dir
#define func_00BB3380 ERR_put_error
#define func_00BDE230 X509_get_default_cert_dir
#define func_00BDE250 X509_get_default_cert_dir_env

extern char *func_001C34D0(const char *__string);
extern void func_00BB3380(int lib, int func, int reason, char *file, int line);
typedef struct x509_lookup_st {
    unsigned char reserved_00[12];
    char *method_data;
    unsigned char reserved_10[4];
} X509_LOOKUP;
extern char *func_00BDE230(void);
extern char *func_00BDE250(void);
typedef struct lookup_dir_st BY_DIR;
extern int func_00BAAA48(BY_DIR *ctx, char *dir, int type);


// src: PES6 src/overlays/https/func_00BAA860.c func_00BAA860
int func_00BAA860(X509_LOOKUP *ctx, int cmd, char *argp, long argl, char **retp) {
    int ret = 0;
    BY_DIR *ld;
    char *dir;
    ld = (BY_DIR *)ctx->method_data;
    switch (cmd) {
    case 2:
        if (argl == 3) {
            ret = func_00BAAA48(ld, func_00BDE230(), 1);
            if (!ret) {
                func_00BB3380(11, 215, 156, (void *)0, 0);
            } else {
                dir = (char *)func_001C34D0(func_00BDE250());
                ret = func_00BAAA48(ld, dir, 1);
            }
        } else
            ret = func_00BAAA48(ld, argp, (int)argl);
        break;
    }

    return ret;
}
