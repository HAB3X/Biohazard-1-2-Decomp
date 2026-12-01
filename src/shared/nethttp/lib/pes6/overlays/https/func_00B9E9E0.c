// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00B9E9E0.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00B9E9E0 ASN1_OBJECT_create
#define func_00BB89C8 OBJ_dup

#include "pes6/https/ssleay_091b_types.h"

extern ASN1_OBJECT *func_00BB89C8(ASN1_OBJECT *o);


// src: PES6 src/overlays/https/func_00B9E9E0.c func_00B9E9E0
ASN1_OBJECT *func_00B9E9E0(int nid, unsigned char *data, int len, char *sn, char *ln) {
    ASN1_OBJECT o;
    o.sn = sn;
    o.ln = ln;
    o.data = data;
    o.nid = nid;
    o.length = len;
    o.flags = (0x01 | 0x04) | 0x08;
    return func_00BB89C8(&o);
}
