#include "common.h"
#include "ver.h"
#include "thing.h"

s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
s32 unpack_linked_interaction_proxy_endpoint_bank_and_id_candidate(u8 id, u8 *bank, u8 *out, u8 *unused);
void func_005E90D0(Thing *t, s32 act, s32 step);
void func_005E8D90(Thing *t);
void func_005E9730(Thing *t, u8 a, u8 b);
void func_00687650(Thing *t, u8 a, u8 b);
typedef struct {
    u8 pad0[0xAD0];
    u8 link;
} LinkView;
void func_005E7B80(Thing *t);
void func_00682E20(Thing *t);

/* Ticks the actor's animation and, when its wait ends, sends it on by the endpoint of its linked proxy. */
void func_005E7B80(Thing *t) {
    LinkView *v = (LinkView *)t;
    s16 n;
    u8 bank;
    u8 id;
    u8 unused;

    FIELD(t, s16, 0x546) = 0xF;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    tick_actor_animation_tracks_candidate(t, 1.0f);
    n = t->unkE - 1;
    t->unkE = n;
    if (n <= 0) {
        if (unpack_linked_interaction_proxy_endpoint_bank_and_id_candidate(v->link, &bank, &id, &unused) == 0) {
            func_005E90D0(t, 5, 1);
            return;
        }
        if (bank == 0) {
            func_005E8D90(t);
            return;
        }
        func_005E9730(t, id, v->link);
    }
}

/* Ticks the actor's animation and, when its wait ends, sends it on by the endpoint of its linked proxy. */
void func_00682E20(Thing *t) {
    LinkView *v = (LinkView *)t;
    s16 n;
    u8 bank;
    u8 id;
    u8 unused;

    FIELD(t, s16, 0x546) = 0xF;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    tick_actor_animation_tracks_candidate(t, 1.0f);
    n = t->unkE - 1;
    t->unkE = n;
    if (n <= 0) {
        if (unpack_linked_interaction_proxy_endpoint_bank_and_id_candidate(v->link, &bank, &id, &unused) == 0) {
            save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 7, 2);
            return;
        }
        if (bank == 0) {
            route_actor_authority_to_category_control_handler_or_local_default_state_candidate_00677260(t);
            return;
        }
        func_00687650(t, id, v->link);
    }
}
