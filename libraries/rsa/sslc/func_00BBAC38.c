// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BBAC38.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   pem_pwd_def_cb: SSLeay's default passphrase prompt, repeated until at least four characters are typed.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BBAC38.c.
   Words: PEM: a certificate or key written as plain text, between '-----BEGIN' and '-----END' lines; callback: a
   function handed over to be run later, when something happens; error report a/b/c: a note kept in a list for a
   developer (no player sees it); a is the library part, b the function, c the fault, and a fault of 2048 or more is one
   passed up from another part (2048 plus that part's number). Other words: libraries/README.md.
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
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Called only from code not yet turned into C.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BBAC38.c pem_pwd_def_cb
int pem_pwd_def_cb(char *buf, int num, int w) {
    int i;
    int j;
    char *prompt;
    /* Use the question the program set, or the stock one. */
    prompt = EVP_get_pw_prompt();
    if (prompt == 0) {
        prompt = D_0071D2A8 /* "Enter PEM pass phrase:" */;
    }
    /* Ask for the password (w set: type it twice to check). When the asking fails, wipe what was typed and give -1. A
       password under 4 characters gets a warning on the debug console (never seen by a player) and the question
       again. */
    for (;;) {
        i = EVP_read_pw_string(buf, num, prompt, w);
        if (i != 0) {
            /* Error report 9/119/109 (PEM text): no password could be got. */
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
