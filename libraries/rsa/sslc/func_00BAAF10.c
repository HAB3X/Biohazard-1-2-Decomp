// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BAAF10.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   by_file_ctrl: the file lookup's control call; loads a certificate file, with X509_FILETYPE_DEFAULT taking SSLeay's
   default file and its environment override.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAAF10.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - certificate (X.509): a server's signed identity card: its name, its public key, and a signature from someone who
     vouches for it.
   - control function, command: the one function of a channel or look-up that takes every other request, picked by a
     command number.
   - packed item (ASN.1, DER): the standard layout certificates and keys are stored in: each item is a kind number, a
     length and its contents, and items can hold other items. To pack is to write one; to unpack is to read one.
   - text-armoured file (PEM), base-64: a key or certificate written as plain letters between BEGIN and END lines;
     base-64 writes any 3 bytes as 4 letters or digits.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"

extern char *getenv(const char *__string);

typedef struct x509_lookup_st X509_LOOKUP;

extern char *X509_get_default_cert_file(void);

extern char *X509_get_default_cert_file_env(void);

extern int X509_load_cert_file(X509_LOOKUP *ctx, char *file, int type);

/* The file look-up's control function: it takes command 1 (load trusted certificates from a file) and no other. With
   `argl` 3 (the "use the defaults" kind) it loads the library's standard file, then the file an outside setting names
   (the environment value X509_get_default_cert_file_env gives); otherwise it loads the file `argp` names, of kind
   `argl` (1 text-armoured, 2 plain packed bytes). Out: 1 when something was loaded, 0 when not.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BAAF10.c func_00BAAF10
int by_file_ctrl(X509_LOOKUP *ctx, int cmd, char *argp, long argl, char **ret) {
    int ok = 0;
    char *file;
    switch (cmd) {
    case 1:
        if (argl == 3) {
            ok = X509_load_cert_file(ctx, X509_get_default_cert_file(), 1);
            if (!ok) {
                ERR_put_error(11, 214, 157, 0, 0);
            } else {
                file = (char *)getenv(X509_get_default_cert_file_env());
                ok = X509_load_cert_file(ctx, file, 1);
            }
        } else {
            ok = X509_load_cert_file(ctx, argp, (int)argl);
        }
        break;
    }

    return ok != 0;
}
