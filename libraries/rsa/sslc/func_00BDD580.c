// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BDD580.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   File 2's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   X509_STORE_add_lookup: the store's lookup for a method, adding one on first use.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDD580.c.
   Words: certificate (X.509): a signed file in the standard X.509 layout that proves a server is who it says it is;
   stack (sk_): SSL-C's growable list of pointers. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

typedef struct stack_st {
    int num;
    char **data;
    unsigned char reserved_08[12];
} STACK;

extern int sk_push(STACK *st, char *data);

typedef struct x509_lookup_method_st X509_LOOKUP_METHOD;

typedef struct x509_store_st {
    unsigned char reserved_00[8];
    STACK *get_cert_methods;
    unsigned char reserved_0c[20];
} X509_STORE;

typedef struct x509_lookup_st {
    unsigned char reserved_00[8];
    X509_LOOKUP_METHOD *method;
    unsigned char reserved_0c[4];
    X509_STORE *store_ctx;
} X509_LOOKUP;

extern X509_LOOKUP *X509_LOOKUP_new(X509_LOOKUP_METHOD *method);

extern void X509_LOOKUP_free(X509_LOOKUP *ctx);

/* Gives a store one more way of finding certificates, unless it has that way already. Out: the look-up record, or
   nothing.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Called by X509_STORE_set_default_paths.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BDD580.c func_00BDD580
X509_LOOKUP *X509_STORE_add_lookup(X509_STORE *v, X509_LOOKUP_METHOD *m) {
    int i;
    STACK *sk;
    X509_LOOKUP *lu;
    /* A look-up of this kind is already in the store: give it. */
    sk = v->get_cert_methods;
    for (i = 0; i < sk->num; i++) {
        lu = (X509_LOOKUP *)sk->data[i];
        if (m == lu->method) {
            return lu;
        }
    }

    /* Otherwise make one, tie it to the store and add it to the store's list; when the list cannot take it, free it and
       give nothing. */
    lu = X509_LOOKUP_new(m);
    if (lu == ((void *)0)) {
        return (void *)0;
    } else {
        lu->store_ctx = v;
        if (sk_push(v->get_cert_methods, (char *)lu)) {
            return lu;
        } else {
            X509_LOOKUP_free(lu);
            return (void *)0;
        }
    }
}
