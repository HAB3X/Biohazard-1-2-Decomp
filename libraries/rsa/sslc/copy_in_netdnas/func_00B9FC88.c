// cc: ee-gcc2.9-991111 -O2 -G0 -fno-strict-aliasing
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > copy in netdnas > func_00B9FC88.c */
/* netdnas: decodes a DER X.509 name (a SEQUENCE of SETs of name entries), numbering each entry with the SET it came
   from, and keeps a copy of the encoded bytes. RCOM 1.1.0, the crypto library under the overlay's SSL-C.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9FC88.c.
   It runs during the DNAS check (Sony's online disc check, which runs before the game goes online).
   The words these comments use are explained in libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */
#ifdef VERSION_F2
/* File 2's lists name these after File 2's addresses. */
#define func_006E3848 func_006D2F80
#define D_006D0218 func_006BF950
#define func_006CF900 func_006BF038
#define func_006CFD68 func_006BF4A0
#define func_006CFDE8 func_006BF520
#define func_006D00D8 func_006BF810
#define func_006D08D8 func_006C0010
#define func_006D0970 func_006C00A8
#define func_006D0C00 func_006C0338
#define func_006DAAA8 func_006CA1E0
#define func_00709B20 func_006F9258
#define D_006D0A28 func_006C0160
#endif

#include "ssl/netdnas_sslc.h"

/* SSLeay's names for these calls (same call sites in its x_name.c): likely, not proven */
extern int func_006CF900(unsigned char **p, long length);          /* ASN1_check_infinite_end */
extern int func_006CFD68(ASN1_CTX *c);                             /* asn1_Finish */
extern int func_006CFDE8(ASN1_CTX *c, long *length);               /* asn1_GetSequence */
extern void func_006D00D8(unsigned char *address, int offset);     /* asn1_add_error */
extern X509_NAME_ENTRY *D_006D0218(X509_NAME_ENTRY **a, unsigned char **pp, long length); /* d2i_X509_NAME_ENTRY */
extern void func_006D0970(X509_NAME *a);                           /* X509_NAME_free */
extern void D_006D0A28(X509_NAME_ENTRY *a);                        /* X509_NAME_ENTRY_free */
extern STACK *func_006D0C00(STACK **a, unsigned char **pp, long length, char *(*d2i)(), void (*release)(), int tag,
                            int xclass);                           /* d2i_ASN1_SET */
extern int func_006DAAA8(BUF_MEM *buffer, int length);             /* BUF_MEM_grow */
extern void *memcpy(void *to, const void *from, size_t length);

/* An error is reported as library 13 (0xD, the packing library), function 167 (0xA7, this one); c.line notes which
   step failed, as SSLeay does. */
/* Reads a packed name (as in a certificate: country, organisation, common name and so on) into a name record, part by
   part. Out: the record, or 0 with an error noted. SSL-C's d2i_X509_NAME: the disc check's list of names it shares with
   the secure web program (netdnas.lib.txt) gives d2i_X509_NAME this address. That list already holds the name, so the C
   keeps the address name.
   Runs during the DNAS check.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00B9FC88.c func_00B9FC88
X509_NAME *func_006D0620(X509_NAME **a, unsigned char **pp, long length) {
    int set = 0;
    int i;
    int idx = 0;
    unsigned char *orig;
    ASN1_CTX c;
    X509_NAME *ret = NULL;
    c.pp = pp;
    c.q = *pp;
    c.error = 4;
    if ((a == NULL) || ((*a) == NULL)) {
        if ((ret = (X509_NAME *)func_006D08D8()) == NULL) {
            c.line = 176;
            goto err;
        }
    } else {
        ret = *a;
    }

    orig = *pp;
    if (ret->entries->num > 0) {
        while (ret->entries->num > 0) {
            D_006D0A28((X509_NAME_ENTRY *)func_00709B20(ret->entries));
        }
    }
    c.p = *pp;
    c.max = (length == 0) ? (0) : (c.p + length);

    if (!func_006CFDE8(&c, &length)) {
        c.line = 187;
        goto err;
    }

    for (;;) {
        if (((c.inf & 1) == 0) ? (c.slen <= 0) : (c.eos = func_006CF900(&c.p, c.slen))) {
            break;
        }
        c.q = c.p;
        if (func_006D0C00(&ret->entries, &c.p, c.slen, (char *(*)())D_006D0218, (void (*)())D_006D0A28, 17, 0x00) ==
            NULL) {
            c.line = 192;
            goto err;
        }
        c.slen -= c.p - c.q;

        for (; idx < ret->entries->num; idx++) {
            ((X509_NAME_ENTRY *)ret->entries->data[idx])->set = set;
        }

        set++;
    }

    i = (int)(c.p - orig);
    if (!func_006DAAA8(ret->bytes, i)) {
        goto err;
    }
    memcpy(ret->bytes->data, orig, i);
    ret->bytes->length = i;
    ret->modified = 0;
    if (!func_006CFD68(&c)) {
        c.line = 207;
        goto err;
    }
    *pp = c.p;
    if (a != NULL) {
        *a = ret;
    }
    return ret;

err:
    func_006E3848(13, 167, c.error, NULL, 0);

    func_006D00D8(*pp, (int)(c.q - (*pp)));
    if ((ret != NULL) && ((a == NULL) || ((*a) != ret))) {
        func_006D0970(ret);
    }
    return NULL;
}
