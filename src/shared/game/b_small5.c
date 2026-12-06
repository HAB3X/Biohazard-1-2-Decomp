/* GAME.BIN: small functions of the actors and the zone script ops (fifth pass) */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "zonerec.h"

extern f32 D_0023BF20;

void func_00658760(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void func_00658520(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);

void func_00656E60(Thing *t) {
    switch (t->act[2]) {
    case 0xFF:
        FIELD(t, s8, VER(0xC36, 0xC54)) = 0x41;
    case 0:
        t->act[2] = 1;
        func_00658760(t, 6, 0, 0.0f, 7.0f);
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, D_0023BF20) > 0) {
            func_00658520(t);
        }
        break;
    }
}

s32 script_op_enable_type_three_four_odd_modes(s32 *args) {
    ZoneRec *a;
    s32 id;
    u16 v;
    s32 mode;

    id = args[0];
    v = *(u16 *)((u8 *)args + 4);

    if (D_0023BD88 == 0x80) {
        return 0;
    }
    a = D_0023BD90;
    while (a != NULL) {
        if (a->kind == 3 && ((mode = a->at44.id2) == 1 || mode == 3)) {
            if (a->id == id) {
                a->enabled = 1;
                if (a->at44.id2 == 3) {
                    FIELD(a, u16, 0x58) = v;
                }
            }
            a = a->prev;
        } else if (a->kind == 4 && FIELD(a, s32, 0x64) == 1) {
            if (a->id == id) {
                a->enabled = 1;
            }
            a = a->prev;
        } else {
            a = a->prev;
        }
    }
    return 0;
}

s32 func_0065C830(s32 *args) {
    ZoneRec *a;
    s32 id;
    u16 v;
    s32 mode;

    id = args[0];
    v = *(u16 *)((u8 *)args + 4);

    if (D_0023BD88 == 0x80) {
        return 0;
    }
    a = D_0023BD90;
    while (a != NULL) {
        if (a->kind == 3 && ((mode = a->at44.id2) == 0 || mode == 2)) {
            if (a->id == id) {
                a->enabled = 1;
                if (a->at44.id2 == 2) {
                    FIELD(a, u16, 0x58) = v;
                }
            }
            a = a->prev;
        } else if (a->kind == 4 && FIELD(a, s32, 0x64) == 0) {
            if (a->id == id) {
                a->enabled = 1;
            }
            a = a->prev;
        } else {
            a = a->prev;
        }
    }
    return 0;
}
