/* GAME.BIN (File 1 only): the per-frame routines of enemy kinds 10, 27 and 17, which File 2 has no code for. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"

typedef struct {
    s16 v[4];
} Rot4;
typedef struct {
    s16 v[4];
} Angles;

extern Thing *D_0023BE64;
f32 Thing_GetPlayerDistance(Thing *t, s8 p);
void func_00604750(Thing *t, f32 c, s32 a, f32 d, s32 b);
void func_00658630(Thing *t);
void *memset(void *, int, int);
void enqueue_work_pointer_with_tags2_7(void *t);
void Thing_UpdateTargetRelation(DrawObjFull *o, void *target);
void decrement_actor_c2e_timer(DrawObjFull *o);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(DrawObjFull *o, s32 a);
void build_rotated_actor_displacement_candidate_0062CA30(DrawObjFull *o);
void func_00577870(DrawObjFull *o, void *defs, void *ks);
u16 func_001ADEF0(s32 n);

extern void (*D_006D7470[])(Thing *t);
void func_005A3550(Thing *t);
void forward_actor_6f18a0_transition_code_in_session_mode_one_candidate_005A37B0(Thing *t);

/* The per-frame update of an enemy of kind 10: clears its frame state, remembers last frame's position and angles, finds the
   distance to its target, runs the state function of its action and queues its draw work. */
void update_category_nine_actor(Thing *t) {
    t->unk54A = 0x14;
    t->unk32 = 0;
    t->unkC82 = 0;
    t->unkC36 = 0;
    t->unkC94 &= ~0x201;
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->unk4E4[2] = 0;
    t->unk4E4[1] = 0;
    t->unk4E4[0] = 0;
    if ((D_0023BE64 = t->target) != NULL) {
        t->unkBD4 = Thing_GetPlayerDistance(t, FIELD(D_0023BE64, s8, 3));
    }
    if (t->act[0] == 1 || t->act[0] == 5) {
        func_00604750(t, t->unkBCC, t->unkC8C, t->unkBD0, 0);
    }
    if (FIELD(t, u8, 0x13F) != 0) {
        func_005A3550(t);
    }
    D_006D7470[t->act[0]](t);
    if (t->unkC82 == 0) {
        func_00658630(t);
    } else {
        memset((u8 *)t + 0xC0, 0, 0xC);
    }
    enqueue_work_pointer_with_tags2_7(t);
    forward_actor_6f18a0_transition_code_in_session_mode_one_candidate_005A37B0(t);
}

#ifdef NON_MATCHING
/* The members of an actor that object.h does not name yet: the alignment mode at 0xBA3, the pose copy at 0xC70, the state byte at 0xC29, the flags at 0xC94, the previous position at 0xD24 and the slot bank at 0xCD8. */
typedef struct {
    u8 pad0[0x13F];
    u8 unk13F;
    u8 pad140[0xBA3 - 0x140];
    u8 alignMode;
    u8 padBA4;
    s8 unkBA5;
    u8 padBA6[0xC29 - 0xBA6];
    u8 unkC29;
    u8 padC2A[0xC36 - 0xC2A];
    s8 unkC36;
    u8 padC37[0xC70 - 0xC37];
    Vec4f unkC70;
    u8 padC80[0xC94 - 0xC80];
    u32 flags;
    u8 padC98[0xCD8 - 0xC98];
    u8 slots[0xD24 - 0xCD8];
    f32 prevPos[3];
} UpdateView;
typedef struct {
    u8 pad0[0x22];
    u8 room;
    u8 pad23[0x60 - 0x23];
} SlotRoom60;
extern SlotRoom60 D_0071A030[];
extern void (*D_006D6F20[])(DrawObjFull *o);
extern u8 D_006D6FC8[];
s32 func_0059F390(DrawObjFull *o);
void func_0059F200(DrawObjFull *o);
void update_actor_peer_flag_mask_and_last_new_flagged_slot(DrawObjFull *o);
void send_once_actor_event_from_four_scenario_tables_candidate(DrawObjFull *o, s32 a);
s32 is_session_submode_1_or_2(void);
#endif

#ifdef NON_MATCHING
/* 1 word off: a dead `li v1, 1` follows the last call in the original. */
/* The per-frame update of an enemy of kind 27: remembers last frame's position and angles, counts its timers down, hands
   the actor to its waiting state when it is not in its own room, runs the state function of its action and publishes its
   state to the other players. */
void update_secondary_actor(DrawObjFull *o) {
    UpdateView *v = (UpdateView *)o;
    s32 r;

    *(Vec3 *)o->unk44 = *(Vec3 *)o->unk38;
    *(Angles *)o->unkA0 = *(Angles *)&o->unk90;
    o->unk54A = 0x10;
    v->unkBA5 = 0;
    o->unkC82 = 0;
    o->unk31[1] = 0;
    v->unkC36 = 0;
    v->flags &= ~0x100;
    Thing_UpdateTargetRelation(o, (void *)o->unk24);
    decrement_actor_c2e_timer(o);
    if (o->unkC > 0) {
        o->unkC--;
    }
    if (v->unk13F != 0) {
        r = func_0059F390(o) & 0xFF;
        if (r != 0) {
            if (r == 1) {
                func_0059F200(o);
            }
            conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 2);
        }
    }
    if (o->unk544 <= 0) {
        v->flags |= 0x201;
    } else {
        v->flags &= ~0x201;
    }
    if (o->unk1E2 != D_0071A030[o->unkB98].room && o->act[0] != 5 && o->act[1] != 0) {
        o->act[0] = 5;
        o->act[1] = 0;
        o->act[3] = 0;
        o->act[2] = 0;
    }
    D_006D6F20[o->act[0]](o);
    if (o->unkC82 == 0) {
        build_rotated_actor_displacement_candidate_0062CA30(o);
    }
    update_actor_peer_flag_mask_and_last_new_flagged_slot(o);
    enqueue_work_pointer_with_tags2_7(o);
    func_00577870(o, D_006D6FC8, v->slots);
    conditionally_encode_actor_action_and_flush_changed_record_candidate(o, v->unkC36);
    send_once_actor_event_from_four_scenario_tables_candidate(o, 3);
    is_session_submode_1_or_2();
}
#endif

#ifdef NON_MATCHING
typedef struct {
    s8 type;
    u8 unk1;
    s8 phase;
    u8 pad3;
    f32 pos[3];
} SwayPart;
typedef struct {
    f32 pos[3];
    u16 unkC;
    u16 period;
} SwayPlace;
extern SwayPlace D_006E3F30[][4];
extern f32 D_00710A80[][3];
extern s8 D_0023AD20[];
extern s8 D_0023AD18;
SwayPart *func_00663240(s8 kind);
void tick_simple_component_sinusoidal_x_displacements(Thing *t);
#endif

#ifdef NON_MATCHING
/* 71 words off: the original keeps the loop's counter in two registers and uses one saved register less. */
/* The per-frame routine of an enemy of kind 17 (a prop made of swaying parts): the first frame places its parts from the
   room's table and hands them their start phases; after that it runs the sway tick. */
void tick_table_sway_actor(Thing *t) {
    SwayPart *c;
    SwayPlace *place;
    s32 n;
    s32 k;

    switch (t->act[0]) {
    case 0:
        n = 0;
        t->act[0]++;
        FIELD(t, s8, 1) = 1;
        t->unk54A = 7;
        FIELD(t, s32, 0x1D8) = 0;
        t->unkC94 |= 1;
        FIELD(t, s8, 0xCD8) = D_0023AD18;
        while ((s8)n < D_0023AD20[FIELD(t, u8, 0xBA7)]) {
            k = (s8)n;
            c = func_00663240(FIELD(t, u8, 0xBA7));
            if (c == NULL) {
                break;
            }
            place = &D_006E3F30[c->type][k];
            *(Vec3 *)c->pos = *(Vec3 *)place->pos;
            if (place->period != 0) {
                c->phase = (func_001ADEF0(1) & 0xFFFF) % D_006E3F30[c->type][k].period;
            }
            n = (s8)(n + 1);
            *(Vec3 *)D_00710A80[FIELD(t, s8, 0xCD8) + k] = *(Vec3 *)c->pos;
        }
        FIELD(t, s8, 0xCD9) = n;
        break;
    case 1:
        tick_simple_component_sinusoidal_x_displacements(t);
        break;
    }
}
#endif
