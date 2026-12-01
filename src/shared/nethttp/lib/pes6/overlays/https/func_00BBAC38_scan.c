// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBAC38.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define D_00C4BE18 D_0071D2A8
#define D_00C4BE30 D_0071D2C0
#define func_001C23B0 Libc_Fiprintf
#define func_00BB3380 ERR_put_error
#define func_00BB43A8 EVP_get_pw_prompt
#define func_00BB43C0 EVP_read_pw_string

extern char D_00C4BE18[];
extern char D_00C4BE30[];
typedef unsigned int size_t;
extern struct _reent {
    unsigned char reserved_00[12];
    struct __sFILE *_stderr;
    unsigned char reserved_10[736];
};
size_t func_001C80F0__as_strlen(const char *) __asm__("strlen");
extern struct _reent *_impure_ptr;
typedef struct __sFILE FILE;
extern int func_001C23B0(FILE *, const char *, ...);
extern void *memset(void *, int, size_t);
extern size_t func_001C80F0__as_strlen(const char *);
extern void func_00BB3380(int lib, int func, int reason, char *file, int line);
extern int func_00BB43C0(char *buf, int length, char *prompt, int verify);
extern char *func_00BB43A8(void);


// src: PES6 src/overlays/https/func_00BBAC38.c pem_pwd_def_cb
int pem_pwd_def_cb(char *buf, int num, int w) {
    int i;
    int j;
    char *prompt;
    prompt = func_00BB43A8();
    if (prompt == 0)
        prompt = D_00C4BE18;
    for (;;) {
        i = func_00BB43C0(buf, num, prompt, w);
        if (i != 0) {
            func_00BB3380(9, 119, 109, 0, 0);
            memset(buf, 0, (unsigned int)num);
            return -1;
        }
        j = func_001C80F0__as_strlen(buf);
        if (j < 4) {
            func_001C23B0(_impure_ptr->_stderr, D_00C4BE30, 4);
        } else
            break;
    }

    return j;
}
