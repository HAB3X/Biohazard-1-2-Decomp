/* GAME.BIN: script ops over the zone list: the kind 0, 2, 3 and 4 zones. */

#include "common.h"
#include "zonerec.h"


s32 script_op_set_type_zero_two_word6c(u32 *args) {
    ZoneRec *a;
    s32 v;
    s32 id;
    s32 sub;

    id = args[0];
    v = args[1];
    sub = args[2];
    if (D_0023BD88 == 0x80) {
        return 0;
    }
    for (a = D_0023BD90; a != NULL;) {
        if (a->kind == 0) {
            if (a->id == id) {
                a->unk6C = v;
                a->unk72 = 0;
            }
            a = a->prev;
        } else if (a->kind == 2) {
            if (a->id == id && a->unk50 == sub) {
                a->unk6C = v;
            }
            a = a->prev;
        } else {
            a = a->prev;
        }
    }
    return 0;
}

s32 func_0065C8F0(u32 *args) {
    ZoneRec *a;
    s32 id = args[0];

    if (D_0023BD88 == 0x80) {
        return 0;
    }
    for (a = D_0023BD90; a != NULL;) {
        if (a->kind == 3 && (a->at44.id2 == 0 || a->at44.id2 == 2)) {
            if (a->id == id) {
                a->enabled = 0;
            }
            a = a->prev;
        } else if (a->kind == 4 && FIELD(a, s32, 0x64) == 0) {
            if (a->id == id) {
                a->enabled = 0;
            }
            a = a->prev;
        } else {
            a = a->prev;
        }
    }
    return 0;
}

s32 script_op_disable_type_three_four_odd_modes(u32 *args) {
    ZoneRec *a;
    s32 id = args[0];

    if (D_0023BD88 == 0x80) {
        return 0;
    }
    for (a = D_0023BD90; a != NULL;) {
        if (a->kind == 3 && (a->at44.id2 == 1 || a->at44.id2 == 3)) {
            if (a->id == id) {
                a->enabled = 0;
            }
            a = a->prev;
        } else if (a->kind == 4 && FIELD(a, s32, 0x64) == 1) {
            if (a->id == id) {
                a->enabled = 0;
            }
            a = a->prev;
        } else {
            a = a->prev;
        }
    }
    return 0;
}
