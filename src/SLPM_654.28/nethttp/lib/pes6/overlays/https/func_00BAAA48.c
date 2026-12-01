// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAAA48.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BAAA48 add_cert_dir
#define func_00BB3380 ERR_put_error
#define func_00BC0A38 R_malloc
#define func_00BC0A88 R_free

typedef unsigned int size_t;
int func_001C83D8__as_strncmp(const char *, const char *, size_t) __asm__("strncmp");
extern void func_00BC0A88(void *);
extern void *func_00BC0A38(size_t __size);
extern void *memcpy(void *, const void *, size_t);
extern int func_001C83D8__as_strncmp(const char *, const char *, size_t);
extern char *strncpy(char *, const char *, size_t);
extern void func_00BB3380(int lib, int func, int reason, char *file, int line);
typedef struct lookup_dir_st {
    unsigned char reserved_00[4];
    int num_dirs;
    char **dirs;
    int *dirs_type;
    int num_dirs_alloced;
} BY_DIR;
unsigned int func_001C80F0__as_strlen(const char *) __asm__("strlen");
extern unsigned int func_001C80F0__as_strlen(const char *);


// src: PES6 src/overlays/https/func_00BAAA48.c func_00BAAA48
int func_00BAAA48(BY_DIR *ctx, char *dir, int type) {
    int j;
    int len;
    int *ip;
    char *s;
    char *ss;
    char *p;
    char **pp;
    if ((!dir) || (!func_001C80F0__as_strlen(dir)))
        return 0;
    s = dir;
    p = s;
    for (;;) {
        if (((*p) == ':') || ((*p) == '\0')) {
            ss = s;
            s = p + 1;
            len = (int)(p - ss);
            if (len == 0)
                continue;
            for (j = 0; j < ctx->num_dirs; j++)
                if (func_001C83D8__as_strncmp(ctx->dirs[j], ss, (unsigned int)len) == 0)
                    continue;

            if (ctx->num_dirs_alloced < (ctx->num_dirs + 1)) {
                ctx->num_dirs_alloced += 10;
                pp = (char **)func_00BC0A38(ctx->num_dirs_alloced * (sizeof(char *)));
                ip = (int *)func_00BC0A38(ctx->num_dirs_alloced * (sizeof(int)));
                if ((pp == ((void *)0)) || (ip == ((void *)0))) {
                    func_00BB3380(11, 213, 1 | 32, (void *)0, 0);
                    return 0;
                }
                memcpy(pp, ctx->dirs, (ctx->num_dirs_alloced - 10) * (sizeof(char *)));
                memcpy(ip, ctx->dirs_type, (ctx->num_dirs_alloced - 10) * (sizeof(int)));
                if (ctx->dirs != ((void *)0))
                    func_00BC0A88((char *)((char *)ctx->dirs));
                if (ctx->dirs_type != ((void *)0))
                    func_00BC0A88((char *)((char *)ctx->dirs_type));
                ctx->dirs = pp;
                ctx->dirs_type = ip;
            }
            ctx->dirs_type[ctx->num_dirs] = type;
            ctx->dirs[ctx->num_dirs] = (char *)func_00BC0A38(((unsigned int)len) + 1);
            if (ctx->dirs[ctx->num_dirs] == ((void *)0))
                return 0;
            strncpy(ctx->dirs[ctx->num_dirs], ss, (unsigned int)len);
            ctx->dirs[ctx->num_dirs][len] = '\0';
            ctx->num_dirs++;
        }
        if ((*p) == '\0')
            break;
        p++;
    }

    return 1;
}
