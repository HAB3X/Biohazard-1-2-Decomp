// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BAA860.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   dir_ctrl: the directory lookup's control call; adds search directories, with X509_FILETYPE_DEFAULT taking SSLeay's
   default directory and its environment override.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAA860.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - certificate (X.509): a server's signed identity card: its name, its public key, and a signature from someone who
     vouches for it.
   - control function, command: the one function of a channel or look-up that takes every other request, picked by a
     command number.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"

extern char *getenv(const char *__string);

typedef struct x509_lookup_st {
    unsigned char reserved_00[12];
    char *method_data;
    unsigned char reserved_10[4];
} X509_LOOKUP;

extern char *X509_get_default_cert_dir(void);

extern char *X509_get_default_cert_dir_env(void);

typedef struct lookup_dir_st BY_DIR;

extern int add_cert_dir(BY_DIR *ctx, char *dir, int type);

/* The folder look-up's control function: it takes command 2 (add folders of trusted certificates) and no other. With
   `argl` 3 (the "use the defaults" kind) it adds the library's standard folder, then the folder an outside setting
   names (the environment value X509_get_default_cert_dir_env gives); otherwise it adds the folders `argp` lists, of
   kind `argl`. Out: 1, or 0 on failure (or for another command).
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BAA860.c func_00BAA860
int dir_ctrl(X509_LOOKUP *ctx, int cmd, char *argp, long argl, char **retp) {
    int ret = 0;
    BY_DIR *ld;
    char *dir;
    ld = (BY_DIR *)ctx->method_data;
    switch (cmd) {
    case 2:
        if (argl == 3) {
            ret = add_cert_dir(ld, X509_get_default_cert_dir(), 1);
            if (!ret) {
                ERR_put_error(11, 215, 156, (void *)0, 0);
            } else {
                dir = (char *)getenv(X509_get_default_cert_dir_env());
                ret = add_cert_dir(ld, dir, 1);
            }
        } else {
            ret = add_cert_dir(ld, argp, (int)argl);
        }
        break;
    }

    return ret;
}
