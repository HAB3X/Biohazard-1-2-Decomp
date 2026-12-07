#include "common.h"
#include "object.h"
#include "game.h"

void Char_RunKindStep(DrawObjFull *o);
f32 Char_GetDistance(DrawObjFull *o, f32 *p);
void tick_FB7_five_substate_10_approach_until_full_distance_below_fifty_candidate(DrawObjFull *o);

void tick_FB7_five_substate_10_approach_until_full_distance_below_fifty_candidate(DrawObjFull *o) {
    switch (*(u8 *)((s32)o + 0xFD4)) {   /* match: integer address arithmetic, so that the later reads of 0xFB8 do not share its address */
    case 0:
        FIELD(o, u8, 0xFD4)++;
    case 1:
        FIELD(o, u8, 0xFD4)++;
        if (o->act[1] == 0x10) {
            break;
        }
        o->act[0] = 1;
        o->act[1] = 0x10;
        o->act[3] = 0;
        o->act[2] = 0;
    case 2:
        Char_RunKindStep(o);
        if (Char_GetDistance(o, (f32 *)((u8 *)o + 0xFFC)) < 50.0f) {
            FIELD(o, u8, 0xFE8) = 0;
            FIELD(o, u8, 0xFD4)++;
        }
        break;
    case 3:
        Char_RunKindStep(o);
        break;
    }
}
