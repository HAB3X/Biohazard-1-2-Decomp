// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* FILE 1 JP/US + FILE 2 ONLY | libraries > rsa > sslc > func_00BDCBB0.c */
/* Part of SSL-C 2.1.0, RSA Security's secure-connection library (grown out of the free SSLeay and OpenSSL code), kept
   in NETHTTP.BIN (the game's network program on the disc); this file is from its crypto part (scrambling, fingerprints,
   certificates and keys). The game uses the library for its HTTPS link, the encrypted web link to the online servers.
   Each game's DNAS program (NETDNAS.BIN, Sony's online disc check) holds a copy too.
   X509_NAME_cmp: orders two names by entry count, then entry values and sets, then object identifiers.
   From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BDCBB0.c.
   Words: certificate (X.509): a signed file in the standard X.509 layout that proves a server is who it says it is;
   stack (sk_): SSL-C's growable list of pointers; object number (NID): SSL-C's own number for one standard name, such
   as an algorithm or a certificate field. Other words: libraries/README.md.
   Games: Both games. Versions: Japanese; File 1's USA release also has it. */

typedef unsigned int size_t;

/* match: the calls go through labels so that gcc cannot use its built-in functions */
int memcmp_call(const void *, const void *, size_t) __asm__("memcmp");

extern int memcmp_call(const void *, const void *, size_t);

typedef struct stack_st {
    int num;
    char **data;
    unsigned char reserved_08[12];
} STACK;

typedef struct asn1_object_st ASN1_OBJECT;

typedef struct asn1_string_st {
    int length;
    unsigned char reserved_04[4];
    unsigned char *data;
    unsigned char reserved_0c[12];
} ASN1_STRING;

extern int OBJ_cmp(ASN1_OBJECT *a, ASN1_OBJECT *b);

typedef struct X509_name_entry_st {
    unsigned char reserved_0000[4];
    ASN1_OBJECT *object;
    ASN1_STRING *value;
    int set;
} X509_NAME_ENTRY;

typedef struct X509_name_st {
    unsigned char reserved_0000[4];
    STACK *entries;
    unsigned char reserved_0008[16];
} X509_NAME;

/* Compares two certificate names part by part: number of parts, then each part's text, grouping and kind. Out: 0
   when the same.
   Name: from Monster Hunter 1's symbols (the same library).
   Used when the game's HTTPS link reads or checks a certificate or a key. Called by X509_subject_name_cmp,
   X509_find_by_subject and 4 more.
   Games: Both games.
   Versions: Japanese; File 1's USA release also has it. */
// src: PES6 src/overlays/https/func_00BDCBB0.c func_00BDCBB0
int X509_NAME_cmp(X509_NAME *a, X509_NAME *b) {
    int i;
    int j;
    X509_NAME_ENTRY *na;
    X509_NAME_ENTRY *nb;
    /* Names with a different number of parts differ by that. */
    if (a->entries->num != b->entries->num) {
        return a->entries->num - b->entries->num;
    }
    /* Compare part by part from the last: the text's length, the text itself, which set the part belongs to, then the
       part's kind. The first difference is the answer; 0 when all are the same. */
    /* Then compare the parts' kinds (their object names), again from the last part. */
    for (i = a->entries->num - 1; i >= 0; i--) {
        na = (X509_NAME_ENTRY *)a->entries->data[i];
        nb = (X509_NAME_ENTRY *)b->entries->data[i];
        j = na->value->length - nb->value->length;
        if (j) {
            return j;
        }
        j = memcmp_call(na->value->data, nb->value->data, na->value->length);
        if (j) {
            return j;
        }
        j = na->set - nb->set;
        if (j) {
            return j;
        }
    }

    for (i = a->entries->num - 1; i >= 0; i--) {
        na = (X509_NAME_ENTRY *)a->entries->data[i];
        nb = (X509_NAME_ENTRY *)b->entries->data[i];
        j = OBJ_cmp(na->object, nb->object);
        if (j) {
            return j;
        }
    }

    return 0;
}
