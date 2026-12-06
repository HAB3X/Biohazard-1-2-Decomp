#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"

extern void (*D_00726E00[])(Thing *t);
extern void (*D_00726DD0[])(Thing *t);
s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(Thing *t);
void func_006782F0(Thing *t);
void route_actor_authority_to_alternate_control_bank_or_local_default_candidate(Thing *t);
void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(Thing *t);

void route_actor_authority_to_alternate_control_bank_or_local_default_candidate(Thing *t) {
    if (test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t) == 0) {
        t->unkBE8[0] = t->act[0];
        t->unkBE8[1] = t->act[1];
        t->act[2] = 0;
        t->act[3] = 0;
        if (t->unk4 == 6) {
            t->act[0] = 1;
            t->act[1] = 0x18;
        } else if (t->unk4 == 9) {
            t->act[0] = 1;
            t->act[1] = 0x19;
        } else {
            t->act[0] = 1;
            t->act[1] = 0;
        }
        func_006782F0(t);
    } else {
        D_00726DD0[t->unk4](t);
    }
}

void route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(Thing *t) {
    if (!test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t)) {
        t->unkBE8[0] = t->act[0];
        t->unkBE8[1] = t->act[1];
        t->act[2] = 0;
        t->act[3] = 0;
        if (t->unk4 == 6) {
            t->act[0] = 2;
            t->act[1] = 7;
        } else if (t->unk4 == 9) {
            t->act[0] = 1;
            t->act[1] = 0x19;
        } else {
            t->act[0] = 1;
            t->act[1] = 0;
        }
        func_006782F0(t);
    } else {
        D_00726E00[t->unk4](t);
    }
}
