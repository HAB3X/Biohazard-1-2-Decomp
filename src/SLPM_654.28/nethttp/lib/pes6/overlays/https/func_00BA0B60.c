// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA0B60.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9E938 ASN1_OBJECT_free
#define func_00B9F690 ASN1_STRING_free
#define func_00BA0B60 ASN1_TYPE_component_free

#include "pes6/https/ssleay_091b_types.h"

extern void func_00B9E938(ASN1_OBJECT *a);
extern void func_00B9F690(ASN1_STRING *a);


// src: PES6 src/overlays/https/func_00BA0B60.c func_00BA0B60
void func_00BA0B60(ASN1_TYPE *a) {
    if (a == 0)
        return;
    if (a->value.ptr != 0) {
        switch (a->type) {
        case 6:
            func_00B9E938(a->value.object);
            break;

        case 2:

        case 2 + 0x100:

        case 3:

        case 4:

        case 16:

        case 17:

        case 18:

        case 19:

        case 20:

        case 21:

        case 22:

        case 23:

        case 24:

        case 25:

        case 26:

        case 27:

        case 28:

        case 30:
            func_00B9F690((ASN1_STRING *)a->value.ptr);
            break;

        default:
            break;
        }

        a->type = 0;
        a->value.ptr = (void *)0;
    }
}
