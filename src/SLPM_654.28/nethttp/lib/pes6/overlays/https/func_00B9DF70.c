// cc: ee-gcc2.9-991111+as210 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9DF70.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9DF70 ASN1_INTEGER_get

#include "pes6/https/ssleay_091b_types.h"
#define V_ASN1_INTEGER 2
#define V_ASN1_NEG_INTEGER 0x102

// src: PES6 src/overlays/https/func_00B9DF70.c func_00B9DF70
long func_00B9DF70(const ASN1_STRING *value) {
    int negative = 0;
    unsigned int i;
    long result = 0;
    if (!value)
        return 0;
    i = value->type;
    if (i == V_ASN1_NEG_INTEGER)
        negative = 1;
    else if (i != V_ASN1_INTEGER)
        return 0;
    if (value->length > sizeof(long))
        return 0xffffffffL;
    if (!value->data)
        return 0;
    for (i = 0; i < value->length; i++) {
        result <<= 8;
        result |= (unsigned char)value->data[i];
    }
    if (negative)
        result = -result;
    return result;
}
