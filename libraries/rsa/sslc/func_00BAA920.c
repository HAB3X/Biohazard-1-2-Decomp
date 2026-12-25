// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BAA920.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library.
   new_dir: the directory lookup's constructor.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BAA920.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - certificate (X.509): a server's signed identity card: its name, its public key, and a signature from someone who
     vouches for it.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "http/ssleay_091b_types.h"

typedef struct {
    BUF_MEM *buffer;
    int num_dirs;
    char **dirs;
    int *dirs_type;
    int num_dirs_alloced;
} BY_DIR;

typedef struct {
    int init, skip;
    void *method;
    char *method_data;
} X509_LOOKUP;

extern char *R_malloc(int size);

extern BUF_MEM *BUF_MEM_new(void);

extern void R_free(void *ptr);

/* Sets a folder look-up (the way a store of trusted certificates finds them in folders) up with an empty list of
   folders and a work area for building file names. Out: 1, or 0 when memory runs out.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BAA920.c func_00BAA920
int new_dir(X509_LOOKUP *lookup) {
    BY_DIR *dir = (BY_DIR *)R_malloc(sizeof(BY_DIR));
    if (!dir) {
        return 0;
    }
    if (!(dir->buffer = BUF_MEM_new())) {
        R_free(dir);
        return 0;
    }
    dir->num_dirs = 0;
    dir->dirs = 0;
    dir->dirs_type = 0;
    dir->num_dirs_alloced = 0;
    lookup->method_data = (char *)dir;
    return 1;
}
