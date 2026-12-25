// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BAAA48.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   add_cert_dir: splits a ':'-separated list into the lookup's search directories.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAAA48.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - @bug: a mistake in the original code, kept because the game has it.
   - match: note, Code: note: notes for programmers on why a line is spelled as it is: only that spelling rebuilds the
     game's exact code.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"
#include "nethttp/sslc/mem.h"

typedef unsigned int size_t;

/* match: the calls go through other names (such as memcpy_call) so the compiler cannot put its own built-in copies
   of those functions in their place, which would change the code. */
int strncmp_call(const char *, const char *, size_t) __asm__("strncmp");

extern void *memcpy(void *, const void *, size_t);

extern int strncmp_call(const char *, const char *, size_t);

extern char *strncpy(char *, const char *, size_t);

typedef struct lookup_dir_st {
    unsigned char reserved_00[4];
    int num_dirs;
    char **dirs;
    int *dirs_type;
    int num_dirs_alloced;
} BY_DIR;

unsigned int strlen_call(const char *) __asm__("strlen");

extern unsigned int strlen_call(const char *);

/* Adds folders to a folder look-up from a list written with ':' between the names (`dir`), each of kind `type`. It
   is meant to leave out folders already there, but does not (see the second bug). Out: 1, or 0 for an empty list or
   when memory runs out.
   @bug: an empty name (a ':' at the start or end, or two in a row) skips ahead without moving past it, and the next
   step works out a length of -1, which the copy takes as a huge length.
   @bug: the check for a folder already in the list skips only its own comparison step, so a repeated folder is added
   again. Both mistakes are in SSLeay too.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BAAA48.c func_00BAAA48
int add_cert_dir(BY_DIR *ctx, char *dir, int type) {
    int j;
    int len;
    int *ip;
    char *s;
    char *ss;
    char *p;
    char **pp;
    if ((!dir) || (!strlen_call(dir))) {
        return 0;
    }
    s = dir;
    p = s;
    for (;;) {
        if (((*p) == ':') || ((*p) == '\0')) {
            ss = s;
            s = p + 1;
            len = (int)(p - ss);
            if (len == 0) {
                continue;
            }
            for (j = 0; j < ctx->num_dirs; j++) {
                if (strncmp_call(ctx->dirs[j], ss, (unsigned int)len) == 0) {
                    continue;
                }
            }

            if (ctx->num_dirs_alloced < (ctx->num_dirs + 1)) {
                ctx->num_dirs_alloced += 10;
                pp = (char **)R_malloc(ctx->num_dirs_alloced * (sizeof(char *)));
                ip = (int *)R_malloc(ctx->num_dirs_alloced * (sizeof(int)));
                if ((pp == ((void *)0)) || (ip == ((void *)0))) {
                    ERR_put_error(11, 213, 1 | 32, (void *)0, 0);
                    return 0;
                }
                memcpy(pp, ctx->dirs, (ctx->num_dirs_alloced - 10) * (sizeof(char *)));
                memcpy(ip, ctx->dirs_type, (ctx->num_dirs_alloced - 10) * (sizeof(int)));
                if (ctx->dirs != ((void *)0)) {
                    R_free((char *)((char *)ctx->dirs));
                }
                if (ctx->dirs_type != ((void *)0)) {
                    R_free((char *)((char *)ctx->dirs_type));
                }
                ctx->dirs = pp;
                ctx->dirs_type = ip;
            }
            ctx->dirs_type[ctx->num_dirs] = type;
            ctx->dirs[ctx->num_dirs] = (char *)R_malloc(((unsigned int)len) + 1);
            if (ctx->dirs[ctx->num_dirs] == ((void *)0)) {
                return 0;
            }
            strncpy(ctx->dirs[ctx->num_dirs], ss, (unsigned int)len);
            ctx->dirs[ctx->num_dirs][len] = '\0';
            ctx->num_dirs++;
        }
        if ((*p) == '\0') {
            break;
        }
        p++;
    }

    return 1;
}
