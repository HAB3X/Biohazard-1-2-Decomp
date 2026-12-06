/* NETWK.BIN, File 1: the character screen's portrait staging. */
#include "common.h"
#include "mh1/types.h"

/* One character in the table D_005ECDD0 (0x14 bytes); the table's first byte is 0xFF for none. */
typedef struct {
    u8 id;                          /* 0x0 */
    u8 unk1[0xB];
    s16 u;                          /* 0xC */
    s16 v;                          /* 0xE */
    u8 unk10[4];
} NetPortrait;

/* The carousel's work: which slot is first, the eight pictures (0x48 bytes each from 0x344) and each one's slot. */
typedef struct {
    u8 unk0[4];
    s32 first;                      /* 0x4 */
    u8 unk8[0x344 - 8];
    u8 pic[8][0x48];                /* 0x344 */
    u8 unk584[0x5FC - 0x584];
    s32 unk5FC;                     /* 0x5FC */
    u8 unk600[0x22A4 - 0x600];
    s32 order[8];                   /* 0x22A4 */
} NetPortraitWork;

extern NetPortrait D_005ECDD0[];
extern u8 D_005ECF38[];

/* Takes each of the eight pictures' texture place (u, v) from the characters in rotated order (starting two before the
   first slot), up to the first empty one, and gives picture i the slot i. */
void stage_eight_rotated_character_portrait_uvs_and_logical_slots(NetPortraitWork *w) {
    u8 *p;
    NetPortrait *c;
    s32 i;
    s32 k;
    s32 n;

    p = w->pic[0];
    k = (w->first - 2) & 7;
    for (i = 9; i < 0x11; i++) {
        c = &D_005ECDD0[k + 9];
        if (c->id == 0xFF) {
            break;
        }
        k = (k + 1) & 7;
        *(s16 *)(p + 0x28) = c->u;
        *(s16 *)(p + 0x2A) = c->v;
        n = i - 9;
        /* match: the slot number is computed twice, once as the index and once as the value */
        w->order[n] = i - 9;
        p += 0x48;
    }
    w->unk5FC = D_005ECF38[0];
}
