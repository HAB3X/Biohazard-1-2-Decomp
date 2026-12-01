// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BB5160.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA2D20 BIO_write
#define func_00BB5160 i2a_ASN1_INTEGER

extern const char *D_00716A00;
typedef struct bio_st BIO;
extern int func_00BA2D20(BIO *b, char *data, int len);
typedef struct asn1_string_st {
    int length;
    unsigned char reserved_04[4];
    unsigned char *data;
    unsigned char reserved_0c[12];
} ASN1_STRING;


extern char D_0071C1F8[];
extern char D_0071C200[];
// src: PES6 src/overlays/https/func_00BB5160.c func_00BB5160
int func_00BB5160(BIO *bp, ASN1_STRING *a) {
    unsigned int i;
    int n = 0;
    char buf[2];
    if (a == 0)
        return 0;
    if (a->length == 0) {
        if (func_00BA2D20(bp, D_0071C1F8 /* "00" */, 2) != 2)
            goto err;
        n = 2;
    } else {
        for (i = 0; i < a->length; i++) {
            if ((i != 0) && ((i % 35) == 0)) {
                if (func_00BA2D20(bp, D_0071C200 /* "\\\n" */, 2) != 2)
                    goto err;
                n += 2;
            }
            buf[0] = D_00716A00[(((unsigned char)a->data[i]) >> 4) & 0x0f];
            buf[1] = D_00716A00[((unsigned char)a->data[i]) & 0x0f];
            if (func_00BA2D20(bp, buf, 2) != 2)
                goto err;
            n += 2;
        }
    }
    return n;
err:
    return -1;
}
