// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BBAC38.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   pem_pwd_def_cb: SSLeay's default passphrase prompt, repeated until at least four characters are typed.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBAC38.c.
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"

extern char D_0071D2A8[];

extern char D_0071D2C0[];

typedef unsigned int size_t;

extern struct _reent {
    unsigned char reserved_00[12];
    struct __sFILE *_stderr;
    unsigned char reserved_10[736];
};

/* match: the calls go through labels so that gcc cannot use its built-in functions */
size_t strlen_call(const char *) __asm__("strlen");

extern struct _reent *_impure_ptr;

typedef struct __sFILE FILE;

extern int Libc_Fiprintf(FILE *, const char *, ...);

extern void *memset(void *, int, size_t);

extern size_t strlen_call(const char *);

extern int EVP_read_pw_string(char *buf, int length, char *prompt, int verify);

extern char *EVP_get_pw_prompt(void);

/* The stock way of asking for the password of a scrambled key file: asks until at least 4 characters are given. Out:
   the password's length, or -1 with an error noted.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BBAC38.c pem_pwd_def_cb
int pem_pwd_def_cb(char *buf, int num, int w) {
    int i;
    int j;
    char *prompt;
    prompt = EVP_get_pw_prompt();
    if (prompt == 0) {
        prompt = D_0071D2A8 /* "Enter PEM pass phrase:" */;
    }
    for (;;) {
        i = EVP_read_pw_string(buf, num, prompt, w);
        if (i != 0) {
            ERR_put_error(9, 119, 109, 0, 0);
            memset(buf, 0, (unsigned int)num);
            return -1;
        }
        j = strlen_call(buf);
        if (j < 4) {
            Libc_Fiprintf(_impure_ptr->_stderr,
                          D_0071D2C0 /* "pass phrase is too short, must be at least %d chars\n" */, 4);
        } else {
            break;
        }
    }

    return j;
}
