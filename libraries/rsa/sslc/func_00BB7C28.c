// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BB7C28.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   OBJ_NAME_cleanup: removes the names of one type, or with a negative type everything including the tables.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB7C28.c.
   Words: stack (sk_): SSL-C's growable list of pointers; LHASH: SSL-C's hash table, which grows and shrinks as entries
   come and go; object number (NID): SSL-C's own number for one standard name, such as an algorithm or a certificate
   field. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

typedef struct lhash_st {
    unsigned char reserved_00[40];
    unsigned long down_load;
    unsigned char reserved_30[120];
} LHASH;

extern void lh_free(LHASH *lh);

typedef struct stack_st STACK;

extern void sk_free(STACK *);

typedef struct obj_name_st OBJ_NAME;

extern LHASH *D_00716FC0;

extern STACK *names_cmp;

extern STACK *names_hash;

extern STACK *D_00716FD0;

extern int free_type;

extern void names_lh_free(OBJ_NAME *onp, int type);

/* Empties the table of named methods of one kind of name, or of all kinds (then the table itself goes too).
   Name: from Monster Hunter 1's symbols (the same library).
   Used inside the secure-connection library the game's HTTPS link runs on. Called by SSL_library_cleanup and
   EVP_OBJ_cleanup.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BB7C28.c func_00BB7C28
void OBJ_NAME_cleanup(int type) {
    unsigned long down_load;
    if (D_00716FC0 == ((void *)0)) {
        return;
    }
    free_type = type;
    down_load = D_00716FC0->down_load;
    D_00716FC0->down_load = 0;
    lh_doall(D_00716FC0, names_lh_free);
    if (type < 0) {
        lh_free(D_00716FC0);
        sk_free(names_hash);
        sk_free(names_cmp);
        sk_free(D_00716FD0);
        D_00716FC0 = (void *)0;
        names_hash = (void *)0;
        names_cmp = (void *)0;
        D_00716FD0 = (void *)0;
    } else {
        D_00716FC0->down_load = down_load;
    }
}
