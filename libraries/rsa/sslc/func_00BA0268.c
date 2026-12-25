// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BA0268.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: d2i_ASN1_SET.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA0268.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - packed item (ASN.1, DER): the standard layout certificates and keys are stored in: each item is a kind number, a
     length and its contents, and items can hold other items. To pack is to write one; to unpack is to read one.
   - error noted: the library writes a fault number to its error list; no player ever sees it.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"
#include "nethttp/sslc/asn1.h"

typedef struct stack_st STACK;

extern void sk_free(STACK *);

extern void sk_pop_free(STACK *st, void (*func)());

extern int sk_push(STACK *st, char *data);

extern int ASN1_get_object(unsigned char **pp, long *plength, int *ptag, int *pclass, long omax);

extern int ASN1_check_infinite_end(unsigned char **p, long len);

/* Reads a packed set (or the kind `ex_tag` names) into a list, each member unpacked by the given function `func`.
   Out: the list, or nothing with an error noted; when the list was made here, the members read so far are freed with
   `free_func`.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BA0268.c func_00BA0268
STACK *d2i_ASN1_SET(STACK **a, unsigned char **pp, long length, char *(*func)(), void (*free_func)(), int ex_tag,
                    int ex_class) {
    ASN1_CTX c;
    STACK *ret = (void *)0;
    if ((a == ((void *)0)) || ((*a) == ((void *)0))) {
        if ((ret = sk_new((void *)0)) == ((void *)0)) {
            goto err;
        }
    } else {
        ret = *a;
    }
    c.p = *pp;
    c.max = (length == 0) ? (0) : (c.p + length);
    c.inf = ASN1_get_object(&c.p, &c.slen, &c.tag, &c.xclass, c.max - c.p);
    if (c.inf & 0x80) {
        goto err;
    }
    if (ex_class != c.xclass) {
        ERR_put_error(13, 132, 100, (void *)0, 0);
        goto err;
    }
    if (ex_tag != c.tag) {
        ERR_put_error(13, 132, 105, (void *)0, 0);
        goto err;
    }
    if ((c.slen + c.p) > c.max) {
        ERR_put_error(13, 132, 125, (void *)0, 0);
        goto err;
    }
    if (c.inf == (0x20 + 1)) {
        c.slen = length + ((*pp) - c.p);
    }
    c.max = c.p + c.slen;
    while (c.p < c.max) {
        char *s;
        if (((c.inf & 1) == 0) ? (c.slen <= 0) : (c.eos = ASN1_check_infinite_end(&c.p, c.slen))) {
            break;
        }
        if ((s = func((void *)0, &c.p, c.slen, c.max - c.p)) == ((void *)0)) {
            ERR_put_error(13, 132, 112, (void *)0, 0);
            asn1_add_error(*pp, (int)(c.q - (*pp)));
            goto err;
        }
        if (!sk_push(ret, s)) {
            goto err;
        }
    }

    if (a != ((void *)0)) {
        *a = ret;
    }
    *pp = c.p;
    return ret;
err:
    if ((ret != ((void *)0)) && ((a == ((void *)0)) || ((*a) != ret))) {
        if (free_func != ((void *)0)) {
            sk_pop_free(ret, free_func);
        } else {
            sk_free(ret);
        }
    }

    return (void *)0;
}
