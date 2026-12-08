/* GAME.BIN (File 1 only): actor state steps and script helpers from 0x656F60 to 0x6C4DB0. */

#include "common.h"
#include "thing.h"
#include "object.h"

/* The actor's step counter, the stage it plays and the delay it waits. */
typedef struct {
    u8 pad0[0xBAF];
    u8 stage; /* 0xBAF */
    u8 padBB0[0xD58 - 0xBB0];
    s8 steps; /* 0xD58 */
    u8 padD59[0xD5C - 0xD59];
    s32 delay; /* 0xD5C */
} StepPlanView;

/* The held object and the motion step of an actor that picks something up. */
typedef struct {
    u8 pad0[0x11C];
    DrawObjFull *held; /* 0x11C */
    u8 pad120[0xB1F - 0x120];
    u8 unkB1F; /* 0xB1F */
    u8 padB20[0xD27 - 0xB20];
    u8 unkD27; /* 0xD27 */
} HoldView;

/* The thresholds a thing compares with, and its contact timer. */
typedef struct {
    u8 pad0[0xBF8];
    s16 value[1]; /* 0xBF8 */
    u8 padBFA[0xD50 - 0xBFA];
    s16 timer; /* 0xD50 */
} ContactView;

extern u8 *D_0023AD58[2];
extern s32 D_006E5160[];
extern s32 D_006E5180[];
extern u8 D_0071A069[];
extern DrawObjFull *D_0023BF24;
extern s16 D_0023BF30;
extern u8 D_0023ACD8[8];
extern u8 D_0023ACE0[8];
extern Thing *D_0023BFF4;
extern u8 D_0023BF7C;

s32 is_idle(s32 a, u8 b);
void func_006651B0(Thing *t);
void func_00665240(Thing *t);
DrawObjFull *Thing_GetHeldObject(Thing *t);
s8 tick_actor_animation_tracks_candidate(Thing *t, f32 speed);
void func_00658760(Thing *t, s32 motion, u8 set, f32 start, f32 blend);
void func_00659BF0(Thing *t);
void func_00658520(Thing *t);
s8 func_006C4850(u16 scenario, f32 *pos);
u16 func_001ADEF0(s32 n);
s32 query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(Thing *t, f32 *off, s16 ang, f32 *hit, f32 *normal);
void save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(Thing *t, s32 act, s32 step);
void func_006782F0(Thing *t);
void publish_actor_category_dependent_c36_event_selector_candidate(Thing *t, s32 a);

/* Held-object step: picks up the object, plays the motion the pick-up counter selects, then runs the animation and
   hands over once it ends. */
void func_00656F60(Thing *t) {
    HoldView *v = (HoldView *)t;
    s32 motion;

    switch (t->act[2]) {
    case 0xFF:
        v->unkD27 = v->unkD27 + 1;
        v->unkD27 = v->unkD27 & 7;
        t->unkC36 = 0x11;
    case 0:
        D_0023BF24 = Thing_GetHeldObject(t);
        v->held = D_0023BF24;
        func_00659BF0(t);
        t->act[2] = 1;
        if (v->unkB1F == 1) {
            motion = D_0023ACD8[v->unkD27];
        } else {
            motion = D_0023ACE0[v->unkD27];
        }
        func_00658760(t, motion, 0, 0.0f, 0.0f);
        return;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            func_00658520(t);
        }
        break;
    }
}

/* Held-object step that clears the per-part flags of the animation tracks and plays motion 0xF or 0x10 at once. */
void func_00657070(Thing *t) {
    HoldView *v = (HoldView *)t;

    switch (t->act[2]) {
    case 0xFF:
        t->unkC36 = 0x11;
    case 0:
        D_0023BF24 = Thing_GetHeldObject(t);
        v->held = D_0023BF24;
        func_00659BF0(t);
        t->act[2] = 1;
        for (D_0023BF30 = 0; D_0023BF30 < t->anims->per; D_0023BF30++) {
            t->layers[D_0023BF30].unk10[0xB] = 0;
        }
        if (v->unkB1F == 1) {
            func_00658760(t, 0xF, 0, 0.0f, 0.0f);
        } else {
            func_00658760(t, 0x10, 0, 0.0f, 0.0f);
        }
        break;
    case 1:
        if (tick_actor_animation_tracks_candidate(t, 1.0f) > 0) {
            func_00658520(t);
        }
        break;
    }
}

/* Takes the next pattern step of the actor's stage: reads its delay from the idle or the session table, runs the
   step once for each entry of its set and starts the first one. */
void func_00664DF0(Thing *t) {
    StepPlanView *v = (StepPlanView *)t;
    u8 pattern;
    u8 count;
    s8 i;

    v->steps++;
    pattern = D_0023AD58[v->stage][t->scenario];
    if (is_idle(v->stage * 4, v->stage) == 1) {
        v->delay = D_006E5180[pattern];
    } else {
        v->delay = D_006E5160[pattern];
    }
    count = D_0071A069[t->set * 0x60];
    for (i = 0; i < count; i++) {
        func_00665240(t);
    }
    t->unkD7B = count - 1;
    func_006651B0(t);
}

/* Chooses the first step of an actor that has not started: a ray check decides between the entry step and a random
   pick (standing still, or walking up or down the slope it stands on). */
void choose_actor_probe_or_b9a_dependent_random_initial_state_candidate(Thing *t) {
    f32 hit[4];
    f32 normal[4];
    f32 probe[4];
    s8 incline;

    probe[1] = 110.0f;
    probe[0] = 0.0f;
    probe[2] = 120.0f;
    if (query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(t, probe, t->rot[1], hit, normal) == 1) {
        save_previous_actor_state_enter_requested_state_and_initialize_parameters_candidate_00678180(t, 1, 0x12);
        return;
    }
    if (t->unkB9A != 0) {
        if (func_001ADEF0(1) & 1) {
            t->unkBA0 = 0;
        } else {
            t->unkBA0 = 0x20;
        }
    } else if (func_001ADEF0(1) & 1) {
        incline = t->unkD45;
        if (incline == 1) {
            t->unkBA0 = 2;
        } else if (incline == -1) {
            t->unkBA0 = 3;
        } else {
            t->unkBA0 = 1;
        }
    } else {
        t->unkBA0 = 0;
    }
    t->act[0] = 1;
    t->act[1] = t->unkBA0;
    func_006782F0(t);
    publish_actor_category_dependent_c36_event_selector_candidate(t, 0);
}

/* Counts up how long the two sides have stood in different zones of the room (scenarios 0x50 and 0x56 only) and
   clamps the count to three seconds. */
void func_006C4DB0(Thing *t, u8 slot) {
    ContactView *v = (ContactView *)t;
    s8 mine;
    s8 theirs;
    s32 limit;
    s16 count;

    if (t->scenario != 0x50 && t->scenario != 0x56) {
        v->timer = 0;
        return;
    }
    if (v->value[slot] < 0xFA) {
        v->timer = 0;
        return;
    }
    mine = func_006C4850(t->scenario, t->pos);
    theirs = func_006C4850(D_0023BFF4->scenario, D_0023BFF4->pos);
    if (mine == theirs) {
        v->timer = 0;
        return;
    }
    if (t->scenario == 0x50 && ((mine == 1 && theirs == 2) || (mine == 2 && theirs == 1))) {
        v->timer = 0;
        return;
    }
    limit = 0x12C / D_0023BF7C;
    count = v->timer + 1;
    v->timer = count;
    if (count >= limit) {
        v->timer = limit;
    }
}

typedef struct {
    u8 pad0[0x140];
    u8 unk140; /* 0x140 */
} V6795C0;

void func_00679490(Thing *t);
void func_00679510(Thing *t);

/* Enters the response state of an actor that was hit while in primary state 3: the response depends on the actor's
   type and its mode byte; mode 2 also reports that the hit was handled. */
s32 enter_actor_primary_three_response_from_type_and_byte140_candidate(Thing *t) {
    V6795C0 *v = (V6795C0 *)t;
    s32 handled = 0;

    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->unk4 == 6) {
        t->act[1] = 5;
    } else if (t->unk4 == 9) {
        t->act[1] = 7;
    } else {
        switch (v->unk140) {
        case 0:
            func_00679490(t);
            if (t->unk520 == 5 || t->unk520 == 8 || t->unk520 == 0x66 || t->unk520 == 0x67) {
                if (func_001ADEF0(1) % 100 > 0x14) {
                    t->act[3] |= 0x10;
                }
            }
            break;
        case 1:
            t->act[1] = 1;
            break;
        case 2:
            func_00679510(t);
            if (t->act[3] != 0) {
                t->unkBA3 = 1;
            } else {
                t->unkBA3 = 2;
            }
            handled = 1;
            break;
        }
    }
    return handled;
}

typedef struct {
    u8 pad0[0xC0];
    f32 dir[3]; /* 0xC0 */
} V6A10D0;
extern u16 D_003065AA[];
s32 shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
void func_003404F0(f32 *out, f32 *a, f32 *b);
void func_003405D0(f32 *out, const f32 *v, f32 s);
f32 flvecCalcLength(const f32 *v);

/* Tests whether the 6D actor, looking along its forward vector 130 units while the scenario is 0x29 and it is in
   alignment mode 2, would stand on open floor at the end of that line. */
s32 test_actor_6d_forward_trace_in_selector29_alignment_mode_two_candidate(Thing *t) {
    f32 normal[4];
    f32 end[4];
    f32 dir[4];
    f32 hit[3];
    s32 kind;
    V6A10D0 *v = (V6A10D0 *)t;
    f32 len;

    if (D_003065AA[0] != 0x29) {
        return 0;
    }
    if (t->unkC39 != 0) {
        return 0;
    }
    if (t->unkBA3 != 2) {
        return 0;
    }
    len = flvecCalcLength(v->dir);
    if (len <= 0.0f) {
        return 0;
    }
    func_003405D0(dir, v->dir, 130.0f / len);
    func_003404F0(end, dir, t->pos);
    if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(t->pos, end, hit, normal, -1, 0, &kind) != 0) {
        if (kind & 1) {
            if (!(kind & 0x100000)) {
                return 1;
            }
        }
    }
    return 0;
}

extern DrawObjFull D_00476DD0[];
extern u16 D_003065AC[];
void Char_SaveStart(DrawObjFull *o);
void Char_StartReaction(DrawObjFull *o);
void set_single_actor_goal_and_clear_nested_state_candidate(DrawObjFull *o, u16 a);
void set_single_actor_action_and_clear_substates(DrawObjFull *o, u16 a);

/* Script op 0x1A3: sets a player character's scripted action and heading, restarts its state and, for another room's
   character, plays the reaction when the action is 0x25. */
s32 script_op_1a3_set_single_actor_script_action_and_yaw_candidate(s32 *args) {
    DrawObjFull *o;
    s32 who = args[0];
    s32 reaction = args[1];
    s16 heading = *(s16 *)&args[2];

    o = &D_00476DD0[who];

    if (o->active == 0 || o->isNpc == 0) {
        return 0;
    }
    o->unkAD4 = 1;
    o->unkAD5 = reaction;
    o->unk92 = heading;
    if (o->unk1E2 != D_003065AC[0]) {
        o->visible = 0;
        o->unkBA4 &= 0xFFFF3FFF;
        o->unkCEC = 0;
        o->unkCF0 = 0;
        o->unkCE8 = -1;
    }
    o->unk54F = 0;
    o->act[0] = 1;
    o->act[1] = 0;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o);
    if (who != 0) {
        if (D_003065AC[0] != o->unk1E2) {
            switch (reaction) {
            case 0x25:
                Char_StartReaction(o);
                break;
            }
        }
    }
    set_single_actor_goal_and_clear_nested_state_candidate(o, 0);
    set_single_actor_action_and_clear_substates(o, 0);
    return 0;
}

void refresh_single_actor_active_room_transition_candidate(DrawObjFull *p, s32 a);
void copy_single_room_node_xyz(f32 *out, s32 room, s32 place);
s32 func_00829690(s32 room, s32 place);
s32 func_00829830(DrawObjFull *o, s32 a);

/* Script op 0x1A2: moves a player character to a room and place, restarts its state and binds the route to it (or
   refreshes its room transition). */
s32 script_op_1a2_warp_single_actor_room_and_bind_navigation_candidate(s32 *args) {
    DrawObjFull *o;
    s32 room;
    s32 place;
    s32 move;

    room = args[1];
    place = args[2];
    o = &D_00476DD0[args[0]];
    if (o->active == 0 || o->isNpc == 0) {
        return 0;
    }
    o->unk1E2 = room;
    o->unk100C = place;
    copy_single_room_node_xyz(o->unk38, room, place);
    set_single_actor_goal_and_clear_nested_state_candidate(o, 0);
    set_single_actor_action_and_clear_substates(o, 0);
    if (o->unk1E2 != D_003065AC[0]) {
        o->visible = 0;
        o->unkBA4 &= 0xFFFF3FFF;
        o->unkCEC = 0;
        o->unkCF0 = 0;
        o->unkCE8 = -1;
    }
    o->unk54F = 0;
    o->act[0] = 1;
    o->act[1] = 0;
    o->act[2] = 0;
    o->act[3] = 0;
    Char_SaveStart(o);
    move = func_00829690(room, place);
    if (move != -1) {
        o->unk1054 = move;
        o->unk100D = place;
        o->unk1058 = room;
        if (func_00829830(o, 1) == -1) {
            return 0;
        }
    }
    refresh_single_actor_active_room_transition_candidate(o, 1);
    return 0;
}

typedef struct {
    u8 v;
    u8 pad[0x5F];
} Row60B;
typedef struct {
    u8 pad0[0xBB1];
    u8 wait; /* 0xBB1 */
} V672B60;
extern Row60B D_0071A05E[];
extern Row60B D_0071A071[];
extern u8 D_0023BF7C;
void func_00678E60(Thing *t, s32 motion, s8 mode);
void activate_actor_animation_track_banks(Thing *t);
void clear_actor_c2b_and_publish_position_dependent_action_record_candidate(Thing *t, s32 a);
void save_actor_prior_state_then_route_initial_authority_bank_candidate(Thing *t);

/* Hidden-wait step of a roster actor: waits for the roster record, counts its delay down, plays motion 0xA and hands
   the actor to its prior state. */
void func_00672B60(Thing *t) {
    V672B60 *v = (V672B60 *)t;
    s16 delay;

    t->unk54A = 5;
    t->unk32 = 0xFF;
    t->unkC94 |= 0x201;
    switch (t->act[2]) {
    case 0:
        t->visible = 0;
        if (D_0071A05E[t->set].v != 0) {
            t->act[2]++;
            delay = D_0071A071[t->set].v;
            t->unkE = delay * 0x3C / D_0023BF7C;
            clear_actor_c2b_and_publish_position_dependent_action_record_candidate(t, 1);
        }
        break;
    case 1:
        if (--t->unkE <= 0) {
            t->act[2]++;
            t->unkE = v->wait * 0x3C / D_0023BF7C;
            t->visible = 1;
            func_00678E60(t, 0xA, 0);
            activate_actor_animation_track_banks(t);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(t, 1.0f);
        if (--t->unkE <= 0) {
            save_actor_prior_state_then_route_initial_authority_bank_candidate(t);
        }
        break;
    }
}


void func_003404F0(f32 *out, f32 *a, f32 *b);
void spawn_scaled_effect_from_signed_halfword_pair_table_candidate(f32 scale, f32 *pos, s32 a);
void construct_dual_pool_white_transient_light_from_point_surface_query_candidate(f32 *pos);
void attach_contact_descriptor_from_three_banks_to_owner_packet(Thing *t, u8 sound, s32 a);
void EvFlag_PutAsOurs(s32 id, s32 on);

typedef struct {
    u8 pad0[0x115];
    u8 unk115; /* 0x115 */
    u8 pad116[0xBAD - 0x116];
    u8 contact; /* 0xBAD */
    u8 padBAE[0xBB5 - 0xBAE];
    u8 flag; /* 0xBB5 */
} V6A5680;

extern u8 D_006E0751[];
extern u8 D_0030659C[16];
extern Vec3 D_006FE4C8;
extern u32 D_0048AD90[];

/* Variant two of the 0x6D75D0 actor: on entry spawns its death effect and light, arms the timer of its contact
   descriptor and sets the event flag; then counts down and returns to state 3. */
void tick_actor_6d75d0_variant_two_response_and_event_flag_candidate(Thing *t) {
    V6A5680 *v = (V6A5680 *)t;
    Vec3 pos;
    s16 half;
    u8 id;
    u32 *word;
    s32 bit;

    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->hp = 0;
        t->visible = 0;
        pos = D_006FE4C8;
        func_003404F0((f32 *)&pos, (f32 *)&pos, t->pos);
        spawn_scaled_effect_from_signed_halfword_pair_table_candidate(2.0f, (f32 *)&pos, 1);
        construct_dual_pool_white_transient_light_from_point_surface_query_candidate((f32 *)&pos);
        if (v->contact > 0) {
            v->unk115 &= 0xFE;
            attach_contact_descriptor_from_three_banks_to_owner_packet(t, v->contact, 1);
            t->unkE = D_006E0751[v->contact << 5];
            if (D_0030659C[0] != 0) {
                half = t->unkE;
                t->unkE = half / 2;
            }
        } else {
            t->unkE = 0;
        }
        id = v->flag;
        if (id != 0) {
            word = &D_0048AD90[id >> 5];
            bit = 1 << (id & 0x1F);
            if (!(*word & bit)) {
                EvFlag_PutAsOurs(id, 1);
            }
        }
        break;
    case 1:
        if (--t->unkE < 0) {
            t->act[0] = 3;
            t->act[3] = 0;
            t->act[2] = 0;
            t->act[1] = 0;
            v->unk115 |= 1;
        }
        break;
    }
}
