/* GAME.BIN (File 1 only): roster tests and the digit template glyphs */

#include "common.h"
#include "ver.h"
#include "thing.h"

extern u8 D_00476DD0[];
extern u32 D_0023BE14;
extern u8 *D_0070E2A4[];
extern u8 D_0023B370[2];

/* Tells whether an active player of kind 1 is in the same room as the actor and has none of the flags 0x1F0. */
s32 test_active_roster_record_id_one_in_same_room_without_ba0_1f0_candidate(Thing *t) {
    u8 *r;
    u32 i;

    r = D_00476DD0;
    i = 0;
    while (i < D_0023BE14) {
        if (*(s8 *)r != 0 && *(u8 *)(r + 0xB98) == 1 && *(u16 *)(r + 0x1E2) == t->scenario && !(*(s32 *)(r + 0xBA0) & 0x1F0)) {
            return 1;
        }
        i++;
        r += 0x10E0;
    }
    return 0;
}

/* match: both arms test the same classes (the original has the two copies) */
s32 test_actor_6f18a0_target_class_is_one(Thing *t) {
    u8 cls = FIELD(t, u8, 0xCC2);

    if (cls == 1) {
        return 1;
    }
    if (t->def != 0) {
        if (cls == 6) {
            return 1;
        }
        if (cls == 5) {
            return 1;
        }
    } else {
        if (cls == 6) {
            return 1;
        }
        if (cls == 5) {
            return 1;
        }
    }
    return 0;
}

/* Builds the four entries of the code menu's table: a mark that shows the selected one and a glyph for each digit. */
void write_four_digit_template_glyphs(Thing *t) {
    s32 i;
    u8 *tbl;
    u8 *e;
    s32 mark;
    u16 base;
    u16 g;

    tbl = D_0070E2A4[0];
    i = 0;
    do {
        mark = 0x37;
        if (i == t->unk12) {
            mark = 0x31;
        }
        e = tbl + i * 6;
        e[8] = mark;
        base = (u16)(D_0023B370[0] << 8) | D_0023B370[1];
        g = base + ((u8 *)t + i * 2)[0x14];
        e[0xA] = g >> 8;
        e[0xB] = g;
        i++;
    } while (i < 4);
}
