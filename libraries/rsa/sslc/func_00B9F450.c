// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00B9F450.c */
/* NETHTTP.BIN: RSA SSL-C 2.1.0's crypto library: asn1_GetSequence.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9F450.c.
   Words used here:
   - secure connection (SSL, TLS, HTTPS): a link to a server whose data is scrambled, so no one in between can read or
     change it. SSL-C is RSA Security's library for it, grown out of the free SSLeay library.
   - DNAS: Sony's online check that the game disc is genuine, run when you go online.
   - packed item (ASN.1, DER): the standard layout certificates and keys are stored in: each item is a kind number, a
     length and its contents, and items can hold other items. To pack is to write one; to unpack is to read one.
   Longer explanations: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

typedef struct asn1_ctx_st {
    unsigned char *p;
    int eos;
    int error;
    int inf;
    int tag;
    int xclass;
    long slen;
    unsigned char *max;
    unsigned char *q;
    unsigned char **pp;
    int line;
} ASN1_CTX;

extern int ASN1_get_object(unsigned char **pp, long *plength, int *ptag, int *pclass, long omax);

/* Begins the reading of a sequence (kind 16: a packed item holding other items in order): reads its head (kind and
   length), checks the kind is 16, and works out how much is inside. Out: 1, or 0 with the fault kept in the reading
   record `c`: 6 for a bad head, 7 for another kind, 8 when the head runs past the data.
   Name: from Monster Hunter 1's symbols (the library's own name).
   Part of the secure-connection library the game uses online, for the login pages and the DNAS disc check; nothing
   shows on screen.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00B9F450.c func_00B9F450
int asn1_GetSequence(ASN1_CTX *c, long *length) {
    unsigned char *q;
    q = c->p;
    c->inf = ASN1_get_object(&c->p, &c->slen, &c->tag, &c->xclass, *length);
    if (c->inf & 0x80) {
        c->error = 6;
        return 0;
    }
    if (c->tag != 16) {
        c->error = 7;
        return 0;
    }
    *length -= c->p - q;
    if (c->max && ((*length) < 0)) {
        c->error = 8;
        return 0;
    }
    if (c->inf == (1 | 0x20)) {
        c->slen = ((*length) + (*c->pp)) - c->p;
    }
    c->eos = 0;
    return 1;
}
