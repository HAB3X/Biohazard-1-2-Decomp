// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9DB88.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9DB88 i2d_ASN1_INTEGER
#define func_00B9F1A0 ASN1_put_object
#define func_00B9F348 ASN1_object_size

#include "pes6/https/ssleay_091b_types.h"

extern void *memcpy(void *, const void *, size_t);
extern void func_00B9F1A0(unsigned char **pp, int constructed, int length, int tag, int xclass);
extern int func_00B9F348(int constructed, int length, int tag);


// src: PES6 src/overlays/https/func_00B9DB88.c func_00B9DB88
int func_00B9DB88(ASN1_STRING *a, unsigned char **pp) {
    int pad = 0;
    int ret;
    int r;
    int i;
    int t;
    unsigned char *p;
    unsigned char *pt;
    unsigned char *n;
    unsigned char pb = 0;
    if ((a == 0) || (a->data == 0))
        return 0;
    t = a->type;
    if (a->length == 0)
        ret = 1;
    else {
        ret = a->length;
        i = a->data[0];
        if ((t == 2) && (i > 127)) {
            pad = 1;
            pb = 0;
        } else if ((t == (2 + 0x100)) && (i > 128)) {
            pad = 1;
            pb = 0xFF;
        }
        ret += pad;
    }
    r = func_00B9F348(0, ret, 2);
    if (pp == 0)
        return r;
    p = *pp;
    func_00B9F1A0(&p, 0, ret, 2, 0x00);
    if (pad)
        *(p++) = pb;
    if (a->length == 0)
        *(p++) = 0;
    else if (t == 2) {
        memcpy(p, a->data, (unsigned int)a->length);
        p += a->length;
    } else {
        n = a->data;
        pt = p;
        for (i = a->length; i > 0; i--)
            *(p++) = ((*(n++)) ^ 0xFF) + 1;

        if (!pad)
            *pt |= 0x80;
    }
    *pp = p;
    return r;
}
