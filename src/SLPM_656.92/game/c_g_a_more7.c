#include "common.h"
#include "ver.h"
#include "object.h"
#include "game.h"
#include "zonerec.h"
#include "item.h"
#include "effect.h"
extern u8 D_00387670[];
extern u8 D_00387890[];
void PlayerFlag_Put(s32 id, s32 on, u8 player);
void Job_Clear(void *j);
s32 is_idle(void);
void func_005719B0(u8 *r, DrawObjFull *o);
extern f32 D_00239DAC;
void publish_actor_pending_interaction_code_candidate(void *o, u8 code);
s32 test_other_active_actor_for_primary1_substate_c5_or_c8_candidate(u8 *rec, DrawObjFull *self);
void request_mode0_spk_text_with_explicit_lifetime_priority_and_zero_delay(u16 msg, s32 a, s32 b);
void request_or_release_timed_claim_slot_using_local_session_owner(s32 slot, s32 a, s32 b);
void func_005719B0(u8 *r, DrawObjFull *o);

void route_matching_actor_event_record(u8 *o);
void func_006586C0(DrawObjFull *o);

/* When the actor's record matches (type 3, kind 11), flags it and runs its next step. */
void route_matching_actor_event_record(u8 *o) {
    u8 *r;

    if (is_idle() == 1) {
        r = D_00387670 + o[3] * 0xAA0 + 0x330;
    } else {
        r = D_00387890;
    }
    if (o[3] == r[0x100] && r[0] != 0 && r[1] == 3 && r[2] == 11) {
        r[6] = 1;
        func_005719B0(r, (DrawObjFull *)o);
    }
}

/* Hides the actor, clears its offsets on its first step and keeps it flagged. */
void func_006586C0(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->visible = 0;
    FIELD(o, u8, 0xC9E) = 1;
    if (o->act[2] == 0) {
        o->act[2]++;
        o->unk4E4[2] = 0;
        o->unk4E4[1] = 0;
        o->unk4E4[0] = 0;
    }
}
