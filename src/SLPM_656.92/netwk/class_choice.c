/* NETWK.BIN, File 2: the character choice list (the shared file's version is File 1's: File 2 has more unlock
   bits per character and an unlocked-by-class mask). */
#include "common.h"
#include "mh1/types.h"
#include "netwk_front.h"

typedef struct { u16 id; u8 val; u8 pad[9]; } IdEntry;
typedef struct { u8 unk0[8]; u8 unk8[8]; u32 unk10[4]; } F2Unlocks; /* D_00301D60 as this list reads it */

extern IdEntry D_00358F00[];
extern F2Unlocks D_00301D60;
extern u8 ClassInfo_by39[];
void *memset(void *, int, unsigned int);
u8 func_00552270();
u8 *func_005522B0();

#ifdef NON_MATCHING   /* about 24 instructions differ: one pointer into D_00301D60 is formed early in the original */
void build_character_choice_descriptors_from_eight_base_ids_and_unlock_bits(u8 *w) {
    NetListView *v;
    s32 n;
    s32 i;
    s32 j;
    u8 mask;
    u8 *bits;

    v = (NetListView *)w;
    n = 0;
    memset(v->e, 0, 0x400);
    mask = func_00552270((ClassInfo_by39[0] - 1) & 0xFFFF);
    for (i = 0; i < 8; i++) {
        if (mask & (1 << i)) {
            v->e[n].kind = 0;
            v->e[n].sub = 0;
            v->e[n].id = i;
            n++;
            for (j = 0; j < 4; j++) {
                if (D_00301D60.unk8[i] & (1 << j)) {
                    v->e[n].kind = 0;
                    v->e[n].id = i;
                    v->e[n].sub = j + 1;
                    n++;
                }
            }
        }
    }
    bits = func_005522B0((ClassInfo_by39[0] - 1) & 0xFFFF, 1);
    for (i = 0; i < 0x80; i++) {
        if (D_00301D60.unk10[i >> 5] & (1 << (i % 32))) {
            if (bits[i >> 3] & (1 << (i % 8))) {
                v->e[n].kind = 1;
                v->e[n].sub = 0;
                v->e[n].id = D_00358F00[i].id + 1;
                n++;
            }
        }
    }
    v->count = n;
}
#endif
