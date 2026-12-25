// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BDE398.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   X509_NAME_oneline: formats a name as /type=value pairs, escaping unprintable bytes, into buf or a new buffer.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDE398.c.
   Words: certificate (X.509): a signed file in the standard X.509 layout that proves a server is who it says it is;
   stack (sk_): SSL-C's growable list of pointers; object number (NID): SSL-C's own number for one standard name, such
   as an algorithm or a certificate field; error report a/b/c: a note kept in a list for a developer (no player sees
   it); a is the library part, b the function, c the fault, and a fault of 2048 or more is one passed up from another
   part (2048 plus that part's number). Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

#include "nethttp/sslc/err.h"
#include "nethttp/sslc/mem.h"

extern char D_0071FA30[];

typedef unsigned int size_t;

/* match: the calls go through labels so that gcc cannot use its built-in functions */
size_t strlen_call(const char *) __asm__("strlen");

extern char D_00719AC0[17];

extern void *memcpy(void *, const void *, size_t);

extern size_t strlen_call(const char *);

typedef struct stack_st {
    int num;
    char **data;
    unsigned char reserved_08[12];
} STACK;

typedef struct buf_mem_st {
    unsigned char reserved_00[4];
    char *data;
    unsigned char reserved_08[4];
} BUF_MEM;

extern BUF_MEM *BUF_MEM_new(void);

extern void BUF_MEM_free(BUF_MEM *a);

extern int BUF_MEM_grow(BUF_MEM *str, int len);

typedef struct asn1_object_st ASN1_OBJECT;

typedef struct asn1_string_st {
    int length;
    int type;
    unsigned char *data;
    unsigned char reserved_0c[12];
} ASN1_STRING;

extern int i2t_ASN1_OBJECT(char *buf, int buf_len, ASN1_OBJECT *a);

extern char *OBJ_nid2sn(int n);

extern int OBJ_obj2nid(ASN1_OBJECT *o);

typedef struct X509_name_entry_st {
    unsigned char reserved_0000[4];
    ASN1_OBJECT *object;
    ASN1_STRING *value;
    unsigned char reserved_000c[4];
} X509_NAME_ENTRY;

typedef struct X509_name_st {
    unsigned char reserved_0000[4];
    STACK *entries;
    unsigned char reserved_0008[16];
} X509_NAME;

/* Writes a certificate name on one line, as "/C=JP/O=.../CN=...", into the caller's memory or fresh memory.
   Characters that cannot be shown are written as a backslash,
   the letter x and two hexadecimal digits. Out: the text, or nothing with an error noted.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Called by d2i_X509 and print_name_info.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BDE398.c func_00BDE398
char *X509_NAME_oneline(X509_NAME *a, char *buf, int len) {
    X509_NAME_ENTRY *ne;
    unsigned int i;
    int n;
    int lold;
    int l;
    int l1;
    int l2;
    int num;
    int j;
    int type;
    char *s;
    char *p;
    unsigned char *q;
    BUF_MEM *b = (void *)0;

    int gs_doit[4];
    char tmp_buf[80];
    /* No name: give the stock text D_0071FA30. */
    if (a == ((void *)0)) {
        return D_0071FA30;
    }
    /* No space given: make a growing one, 200 bytes to start. */
    if (buf == ((void *)0)) {
        if ((b = BUF_MEM_new()) == ((void *)0)) {
            goto err;
        }
        if (!BUF_MEM_grow(b, 200)) {
            goto err;
        }
        b->data[0] = '\0';
        len = 200;
    }
    len--;
    l = 0;
    /* Each part of the name becomes "/kind=text". The kind is its short name ("CN", "O" and so on), or its dotted
       numbers when it has none. */
    for (i = 0; ((int)i) < a->entries->num; i++) {
        ne = (X509_NAME_ENTRY *)a->entries->data[i];
        n = OBJ_obj2nid(ne->object);
        if ((n == 0) || ((s = OBJ_nid2sn(n)) == ((void *)0))) {
            i2t_ASN1_OBJECT(tmp_buf, sizeof(tmp_buf), ne->object);
            s = tmp_buf;
        }
        l1 = strlen_call(s);
        type = ne->value->type;
        num = ne->value->length;
        q = ne->value->data;
        /* Text of packed kind 27 (a general string) whose length is a multiple of 4 may be 4 bytes per letter. When
           only every fourth byte is ever used, write just those; otherwise write every byte. */
        if ((type == 27) && ((num % 4) == 0)) {
            gs_doit[0] = (gs_doit[1] = (gs_doit[2] = (gs_doit[3] = 0)));
            for (j = 0; j < num; j++) {
                if (q[j] != 0) {
                    gs_doit[j & 3] = 1;
                }
            }

            if ((gs_doit[0] | gs_doit[1]) | gs_doit[2]) {
                gs_doit[0] = (gs_doit[1] = (gs_doit[2] = (gs_doit[3] = 1)));
            } else {
                gs_doit[0] = (gs_doit[1] = (gs_doit[2] = 0));
                gs_doit[3] = 1;
            }
        } else {
            gs_doit[0] = (gs_doit[1] = (gs_doit[2] = (gs_doit[3] = 1)));
        }
        /* Count the characters the text will take: a byte outside the printable range (space to "~") is written as 4
           characters, a backslash, x and two hexadecimal digits. */
        for (l2 = (j = 0); j < num; j++) {
            if (!gs_doit[j & 3]) {
                continue;
            }
            l2++;
            if ((q[j] < ' ') || (q[j] > '~')) {
                l2 += 3;
            }
        }

        /* Make room: grow the made space, or stop at the end of the caller's space (the text is cut off there). */
        lold = l;
        l += ((1 + l1) + 1) + l2;
        if (b != ((void *)0)) {
            if (!BUF_MEM_grow(b, l + 1)) {
                goto err;
            }
            p = &b->data[lold];
        } else if (l > len) {
            break;
        } else {
            p = &buf[lold];
        }
        /* Write "/", the kind, "=", then the text, each byte that needs it written as backslash, x and two hexadecimal
           digits. */
        *(p++) = '/';
        memcpy(p, s, (unsigned int)l1);
        p += l1;
        *(p++) = '=';
        q = ne->value->data;
        for (j = 0; j < num; j++) {
            if (!gs_doit[j & 3]) {
                continue;
            }
            n = q[j];
            if ((n < ' ') || (n > '~')) {
                *(p++) = '\\';
                *(p++) = 'x';
                *(p++) = D_00719AC0[(n >> 4) & 0x0f];
                *(p++) = D_00719AC0[n & 0x0f];
            } else {
                *(p++) = n;
            }
        }

        *p = '\0';
    }

    /* Give the made text (its record is freed and the text kept) or the caller's space. */
    if (b != ((void *)0)) {
        p = b->data;
        R_free((char *)((char *)b));
    } else {
        p = buf;
    }
    return p;
/* Out of memory: free the made space and give nothing. */
err:
    /* Error report 11/230/33 (certificates): out of memory. */
    ERR_put_error(11, 230, 1 | 32, (void *)0, 0);

    if (b != ((void *)0)) {
        BUF_MEM_free(b);
    }
    return (void *)0;
}
