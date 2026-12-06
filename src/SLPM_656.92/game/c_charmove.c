// cc: mwcps2-3.0b38-030307 -O3 -str readonly
#include "common.h"
#include "doormot.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "model.h"
#include "vu0.h"
#include "thing.h"
#include "relation.h"
#include "zone.h"
#include "item.h"
#include "gamedecl.h"

extern u8 D_00470090[0x6D40];
s32 func_00340940(Zone *z, s32 *xz, s32 n);
void dispatch_linked_collision_proxy_callback_from_type_high_bit_candidate(Zone *z);

void Zone_CheckFloorSwitches(DrawObjFull *o) {
    s32 hit;
    s32 xz[2];
    f32 y;
    f32 top;
    Zone *z;

    if (D_0023BD88 == 0x80) {
        return;
    }
    z = D_0023BD90;
    xz[0] = o->unk38[0];
    xz[1] = o->unk38[2];
    while (z != NULL) {
        if (z->kind == 0x85) {
            if (D_00470090[0x4F41 + z->u.def[0x10] * 0x60] == 2 && func_00340940(z, xz, 4) == 1) {
                top = z->top;
                y = o->unk38[1];
                hit = 0;
                if (!(top <= y)) {
                    if (top <= y + 200.0f) {
                        hit = 1;
                    }
                } else if (top < y) {
                    if (!(z->bottom < y)) {
                        hit = 1;
                    }
                } else {
                    hit = 1;
                }
                if (hit) {
                    z->who = o;
                    dispatch_linked_collision_proxy_callback_from_type_high_bit_candidate(z);
                }
            }
            z = z->next;
        } else {
            z = z->next;
        }
    }
}
