/* GAME.BIN (File 1 only): the first phase body of the actor 0x6761F0 state (the stat reset of a roster slot) */

#include "common.h"
#include "thing.h"

typedef struct {
    u8 v;
    u8 pad[0x5F];
} B60;

typedef struct {
    s16 v;
    u8 pad[0x5E];
} S60;

extern B60 D_0071A054[];
extern B60 D_0071A073[];
extern S60 D_0071A06E[];
extern B60 D_0071A071[];
extern B60 D_0071A069[];

void func_00679370(Thing *t, s32 motion, s8 mode);
void activate_actor_animation_track_banks(Thing *t);
void clear_actor_c2b_and_publish_position_dependent_action_record_candidate(Thing *t, s32 a);
void reset_actor_four_target_selection_bytes_to_ff_candidate_0067A880(Thing *t);

typedef struct {
    u8 pad[0xB98];
    u8 idx;
} IdxView;

void func_006761F0(Thing *t) {
    IdxView *v = (IdxView *)t;

    t->unk54A = 5;
    FIELD(t, u8, 0xBA5) = 1;
    t->unk32 = 0xFF;
    FIELD(t, s32, 0xC94) |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        FIELD(t, u8, 0xBA3) = 0;
        t->visible = 0;
        D_0071A054[v->idx].v = D_0071A073[v->idx].v;
        D_0071A06E[v->idx].v = D_0071A071[v->idx].v % 8;
        t->unkE = 0xA;
        func_00679370(t, 0, 0);
        activate_actor_animation_track_banks(t);
        clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 1);
        if (t->unk4 == 1) {
            FIELD(t, u8, 0xD58) = 0;
            D_0071A069[v->idx].v = 0;
        }
        reset_actor_four_target_selection_bytes_to_ff_candidate_0067A880(t);
        break;
    case 1:
        t->visible = 0;
        if (--t->unkE <= 0) {
            t->act[0] = 7;
            t->act[1] = 6;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        break;
    }
}
