// cc: ee-gcc2.9-991111 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BAA998.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   free_dir: the directory lookup's destructor.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAA998.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/mem.h"
#include "http/ssleay_091b_types.h"

extern void BUF_MEM_free(BUF_MEM *a);

typedef struct x509_lookup_method_st {
    char *name;
    int (*new_item)();
    void (*R_free)();
    int (*init)();
    int (*shutdown)();
    int (*ctrl)();
    int (*get_by_subject)();
    int (*get_by_issuer_serial)();
    int (*get_by_fingerprint)();
    int (*get_by_alias)();
} X509_LOOKUP_METHOD;

typedef struct x509_store_st {
    int cache;
    LHASH *certs;
    STACK *get_cert_methods;
    int (*verify)();
    int (*verify_cb)();
    CRYPTO_EX_DATA ex_data;
    int references;
    int depth;
} X509_STORE;

typedef struct x509_lookup_st {
    int init;
    int skip;
    X509_LOOKUP_METHOD *method;
    char *method_data;
    X509_STORE *store_ctx;
} X509_LOOKUP;

typedef struct lookup_dir_st {
    BUF_MEM *buffer;
    int num_dirs;
    char **dirs;
    int *dirs_type;
    int num_dirs_alloced;
} BY_DIR;

/* Frees a folder look-up's parts: each folder name, the list of names and their kinds, the work area for file names,
   and the look-up's own record.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BAA998.c func_00BAA998
void free_dir(X509_LOOKUP *lu) {
    BY_DIR *a;
    int i;
    a = (BY_DIR *)lu->method_data;
    for (i = 0; i < a->num_dirs; i++) {
        if (a->dirs[i] != 0) {
            R_free((char *)a->dirs[i]);
        }
    }

    if (a->dirs != 0) {
        R_free((char *)a->dirs);
    }
    if (a->dirs_type != 0) {
        R_free((char *)a->dirs_type);
    }
    if (a->buffer != 0) {
        BUF_MEM_free(a->buffer);
    }
    R_free((char *)a);
}
