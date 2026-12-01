// cc: ee-gcc2.9-991111 -O2 -G0
/* From Pro Evolution Soccer 6's decomp (Subarasheese/pes6decomp, used with the author's permission): src/overlays/https/func_00BA1638.c.
   The functions below compile to the same bytes as Outbreak's. Their names stay in the code; the game's
   symbol lists give the asm the same names; a #define below maps a name to the one the asm uses.
   Everything else of the file is a
   declaration here. */
#define func_00BA1638 BER_ITEM_set_header
#include "pes6/types.h"
typedef struct {
    u8 reserved00[0x10];
    int tag;
    u8 tagClass;
    u8 reserved15[0x1];
    u8 flags;
} Asn1Tag;

// src: PES6 src/overlays/https/func_00BA1638.c func_00BA1638
void func_00BA1638(Asn1Tag *record, int tagClass, int tag, int flags) {
    u8 tagBits = ((u8)(tagClass & 0xc0U)) | (((u8)flags) & 0x2f);
    record->tagClass = tagBits;
    record->flags = record->flags | 8;
    if (((tagClass & 0xc0U) == 0) && ((tag - 0x10U) < 2)) {
        record->tagClass = tagBits | 0x20;
    }
    record->tag = tag;
}
