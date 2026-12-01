// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA04E0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9CB28 i2d_ASN1_BIT_STRING
#define func_00B9D160 i2d_ASN1_bytes
#define func_00B9DB88 i2d_ASN1_INTEGER
#define func_00B9E008 i2d_ASN1_OBJECT
#define func_00B9EBC8 i2d_ASN1_UTCTIME
#define func_00B9F1A0 ASN1_put_object
#define func_00BA00D8 i2d_ASN1_OCTET_STRING
#define func_00BA04E0 i2d_ASN1_TYPE

#include "pes6/https/ssleay_091b_types.h"

extern void *memcpy(void *, const void *, size_t);
extern int func_00B9E008(ASN1_OBJECT *a, unsigned char **pp);
extern int func_00B9CB28(ASN1_STRING *a, unsigned char **pp);
extern int func_00B9DB88(ASN1_STRING *a, unsigned char **pp);
extern int func_00BA00D8(ASN1_STRING *a, unsigned char **pp);
extern int func_00B9EBC8(ASN1_STRING *a, unsigned char **pp);
extern int func_00B9D160(ASN1_STRING *a, unsigned char **pp, int tag, int xclass);
extern void func_00B9F1A0(unsigned char **pp, int constructed, int length, int tag, int xclass);


// src: PES6 src/overlays/https/func_00BA04E0.c func_00BA04E0
int func_00BA04E0(ASN1_TYPE *a, unsigned char **pp) {
    int r = 0;
    if (a == 0)
        return 0;
    switch (a->type) {
    case 5:
        if (pp != 0)
            func_00B9F1A0(pp, 0, 0, 5, 0x00);
        r = 2;
        break;

    case 2:

    case 2 + 0x100:
        r = func_00B9DB88(a->value.integer, pp);
        break;

    case 3:
        r = func_00B9CB28(a->value.bit_string, pp);
        break;

    case 4:
        r = func_00BA00D8(a->value.octet_string, pp);
        break;

    case 6:
        r = func_00B9E008(a->value.object, pp);
        break;

    case 19:
        r = func_00B9D160((ASN1_STRING *)a->value.printablestring, pp, 19, 0x00);
        break;

    case 20:
        r = func_00B9D160((ASN1_STRING *)a->value.t61string, pp, 20, 0x00);
        break;

    case 22:
        r = func_00B9D160((ASN1_STRING *)a->value.ia5string, pp, 22, 0x00);
        break;

    case 27:
        r = func_00B9D160((ASN1_STRING *)a->value.generalstring, pp, 27, 0x00);
        break;

    case 28:
        r = func_00B9D160((ASN1_STRING *)a->value.universalstring, pp, 28, 0x00);
        break;

    case 30:
        r = func_00B9D160((ASN1_STRING *)a->value.bmpstring, pp, 30, 0x00);
        break;

    case 23:
        r = func_00B9EBC8(a->value.utctime, pp);
        break;

    case 17:

    case 16:
        if (a->value.set == 0)
            r = 0;
        else {
            r = a->value.set->length;
            if (pp != 0) {
                memcpy(*pp, a->value.set->data, r);
                *pp += r;
            }
        }
        break;
    }

    return r;
}
