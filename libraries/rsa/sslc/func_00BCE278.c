// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BCE278.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its SSL part (the talk with the server
   that sets up the link). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   ssl_bytes_to_cipher_list: turns a peer's list of cipher wire bytes into a stack of the ciphers known here.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BCE278.c.
   Words: cipher: one way of scrambling data with a key (DES, RC2 and RC4 are three); stack (sk_): SSL-C's growable list
   of pointers; error report a/b/c: a note kept in a list for a developer (no player sees it); a is the library part, b
   the function, c the fault, and a fault of 2048 or more is one passed up from another part (2048 plus that part's
   number). Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"

typedef struct stack_st STACK;

extern void sk_free(STACK *);

extern int sk_push(STACK *st, char *data);

extern void sk_zero(STACK *st);

typedef struct ssl_cipher_st SSL_CIPHER;

typedef struct ssl_method_st {
    unsigned char reserved_00[56];
    SSL_CIPHER *(*get_cipher_by_char)();
    int (*put_cipher_by_char)();
    unsigned char reserved_40[24];
} SSL_METHOD;

typedef struct ssl_st {
    unsigned char reserved_00[8];
    SSL_METHOD *method;
    unsigned char reserved_0c[188];
} SSL;

/* Turns the cipher codes received on the line into a list of the cipher choices they stand for, skipping unknown
   codes. Out: the list, or nothing with an error noted.
   Name: from Monster Hunter 1's symbols (the same library).
   Used while the game's HTTPS link is set up and used. Called only from code not yet turned into C.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BCE278.c func_00BCE278
STACK *ssl_bytes_to_cipher_list(SSL *s, unsigned char *p, int num, STACK **skp) {
    SSL_CIPHER *c;
    STACK *sk;
    int i;
    int n;
    /* Ask the version how many bytes one cipher code takes (2 in SSL 3, 3 in SSL 2); the data must be whole codes. */
    n = s->method->put_cipher_by_char((void *)0, (void *)0);
    if ((num % n) != 0) {
        /* Error report 20/162/151 (SSL): the list of ciphers received is broken. */
        ERR_put_error(20, 162, 151, (void *)0, 0);
        return (void *)0;
    }
    /* Use the caller's list (emptied), or make a new one. */
    if ((skp == ((void *)0)) || ((*skp) == ((void *)0))) {
        sk = sk_new((void *)0);
    } else {
        sk = *skp;
        sk_zero(sk);
    }
    /* Turn each code into its cipher entry; a code this side does not know is skipped. */
    for (i = 0; i < num; i += n) {
        c = s->method->get_cipher_by_char(p);
        p += n;
        if (c != ((void *)0)) {
            if (!sk_push(sk, (char *)c)) {
                /* Error report 20/162/33 (SSL): out of memory. */
                ERR_put_error(20, 162, 1 | 32, (void *)0, 0);
                goto err;
            }
        }
    }

    /* Give the list to the caller's place as well. */
    if (skp != ((void *)0)) {
        *skp = sk;
    }
    return sk;
/* On a failure, free a list made here. */
err:
    if ((skp == ((void *)0)) || ((*skp) == ((void *)0))) {
        sk_free(sk);
    }

    return (void *)0;
}
