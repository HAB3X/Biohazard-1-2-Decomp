#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"

void Char_SaveStart(DrawObjFull *o);
extern u16 D_003065AC[];
s32 is_idle(void);
void query_or_execute_single_cross_room_action_candidate(DrawObjFull *o, s32 a);

/* For an auxiliary actor, runs its cross-room action and, when it is in another room, hides it and clears its
   state. */
void execute_admitted_aux_actor_cross_room_action_then_reset_flags_and_state_candidate(DrawObjFull *o) {
    if (is_idle() != 0 && o->unkABA != 0 && o->type == 0 && o->kind != 0) {
        o->unkBD0 = 0;
        query_or_execute_single_cross_room_action_candidate(o, 1);
        if (o->unk1E2 != D_003065AC[0]) {
            o->visible = 0;
            o->unkBA4 &= 0xFFFF3FFF;
            FIELD(o, u32, 0xCF4) = 0;
            FIELD(o, u32, 0xCF8) = 0;
            FIELD(o, s32, 0xCF0) = -1;
        }
        o->unkBA0 &= 0xFDFFFFFF;
        o->act[0] = 1;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
    }
}
