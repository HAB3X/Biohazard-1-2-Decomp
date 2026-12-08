#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"
#include "effect.h"
#include "item.h"
#include "options.h"
#include "message.h"

extern DrawObjFull D_00476DD0[];
void *func_005B2910(s32 id, void *m, f32 *ofs, s32 counter);
f32 func_0063BCD0(DrawObjFull *o);

void *memset(void *p, s32 c, u32 n);
extern u8 D_00755BA0[0x80];
void Char_SaveStart(DrawObjFull *o);
typedef struct {
    u16 s[12];
} StepSet;
extern StepSet D_006DD930[];
void func_0057CC60(void *t, s16 id, f32 a, f32 b);
void func_005B7E40(void *t);
extern f32 D_00306338[3];
void func_00340410(f32 *out, f32 *a, f32 *b);
typedef struct {
    u8 pad[0x24];
    Vec3 v;
} ChildV;

typedef struct {
    u8 pad[0xC0];
} ObjC4;

extern ObjC4 D_003B2290[0x80];
extern ObjC4 *D_00386410[0x80];
extern u8 *D_003937A0[0x40];
extern u8 D_00306659[];
extern s32 D_0023BD8C;
extern s32 D_0023BD90;

s32 func_00611900(Thing *t, void *p, s32 a, s32 b, f32 c);
s32 test_actor_room_owner_authority_when_session_submode_requires_it_candidate(Thing *t);
void func_005BA2B0(void);
void clear_two_scene_state_blocks(void);
void initialize_model_part_record_arena(s32 n);
void clear_float_overlay_state_and_status(void);
void route_session_op_8101D0_or_811BB0(s32 a);
void set_callback_slot_cleanup(s32 slot, void *fn);
void func_005CE9A0(void);
void func_1AC0D0(void);
extern f32 D_006D6CF0[];
extern s8 D_0048BF88[];
typedef struct {
    u8 pad[0x1180];
} NpcSlot;
typedef struct {
    u8 pad[0xDB0];
} ThingSlot;
typedef struct {
    u8 pad0;
    u8 thing;
    u8 pad2[0x60 - 2];
} SetRec;
extern NpcSlot D_003E8230[];
extern ThingSlot D_003FFCA0[];
extern SetRec D_0071A030[];
s32 ItemSlot_TestFlags(u8 slot, u32 flags);

Obj250L *allocate_actor_owned_surface_effect_from_mode_table_candidate(Thing *t, s32 kind, f32 *pos);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
extern s32 D_0071A350[];
extern u8 D_006DE480[];
void update_effect_with_random_yaw(void);
Obj250L *create_child_render_work_and_optional_parent_matrix_candidate(Mat44 *m, f32 *ofs, s32 a, s32 id, s32 b, s32 c, void *update);
void func_005BA250(Obj250L *p);
void Char_SaveStart(DrawObjFull *o);
s32 Char_TakeMotionChange(DrawObjFull *o);
void request_room_owner_by_session_mode(u8 player);
void request_class0_actor_sound(DrawObjFull *o, s32 a);
void func_0057D780(Thing *t);
void dispatch_actor_secondary_action_immediately_candidate(DrawObjFull *o);
s32 test_actor_flags_and_mode_specific_resource_action_blocking_candidate(DrawObjFull *o, s32 a);
s32 test_selected_resource_template_flag_one_is_absent_candidate(DrawObjFull *o, u8 id);
s32 serialize_actor_state_message_candidate(void *, s32);
void DemoCameraRequest(s32 a, s32 b);
extern u8 D_0023BF7C;
extern u8 D_0071A05A[];
extern u8 D_0071A05E[];
extern u8 D_0071A071[];
extern u8 D_0048BF7D[];
s32 get_first_room_owner(u16 room);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(DrawObjFull *o, s32 a);
void save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(DrawObjFull *o, s32 a, s32 b);
s32 Char_CheckTurn(DrawObjFull *o, u8 set);
void Player_StepHeldStill(DrawObjFull *o);
void Npc_StepWay(DrawObjFull *o);
void Char_TakePendingHit(DrawObjFull *o);
s32 disabled_feature_query_zero(s32 flag);
s32 Char_DropHeldItems(DrawObjFull *o, s32 a);
extern s8 D_0070E650[];
s8 *find_route_graph_node_list_by_signed_id_candidate(s8 id, s8 *tbl);
extern DrawObjFull *D_0023BE04;
void func_00637630(DrawObjFull *o);
void walk_secondary_actor_list_apply_collision_and_surface_state_candidate(void);
extern void *D_0074ECF0[];
extern void *D_00750ED0[];
extern void *D_0074FDC0[];
extern void *D_00750440[];
extern void *D_24A628[];
extern void *D_0076AE20[];
s32 Char_TouchZones(DrawObjFull *o, s32 a, s32 b);
s32 Char_DoZoneAction(DrawObjFull *o, u8 b);
void clear_gameplay_ui_owner_gate_and_close_candidate(void);
void clear_actor_action_latches_and_send_compact_sequenced_event_candidate(void *p, s32 a, u8 b);

/* Spawns an effect by id with the given palette, offset and counter. */
void *spawn_effect_by_id_palette_with_optional_vector_and_counter_candidate(s32 id, void *m, f32 *ofs, s32 counter) {
    return func_005B2910(id, m, ofs, counter);
}

/* Clears the camera notification's duration and override mode. */
void reset_camera_notification_duration(void) {
    *(u16 *)0x3B31D6 = 0;
    *(u8 *)0x3B31F5 = 0;
    *(u8 *)0x3B31F7 = 0;
}

/* Returns the current player's virus percentage. */
f32 Player_GetVirusPercent(void) {
    return func_0063BCD0(&D_00476DD0[D_0048BF60.unk1D]);
}

/* Clears the actor's transient command flag and resets its pad state so that no button reads as pressed. */
void clear_actor_transient_command_and_restore_saved_word_candidate(DrawObjFull *o) {
    *(u8 *)0x490108 = 0;
    o->unkBA0 &= ~0x1000;
    if (o->unkBD0) {
        o->unkBD0 = 0;
        o->ctrl.prev[0] = o->ctrl.cur;
        o->ctrl.repeat = 0;
        o->ctrl.released = 0;
        o->ctrl.pressed = 0;
    }
}

/* Returns 2 when the NPC is dead (flag 0x40), 1 when it is knocked down in a late action, and 0 otherwise. */
s32 Npc_GetLifeState(DrawObjFull *n) {
    s32 f = n->unkBA0;

    if (f & 0x40) {
        return 2;
    }
    if (f & 0x400) {
        if (n->act[0] < 3) {
            return 0;
        }
        n->unkFCC = 0;
        return 1;
    }
    return 0;
}

/* Clears the cutscene transition tables and their counts. */
void clear_cutscene_transition_tables_and_counts_candidate(void) {
    D_0023BD78 = 0;
    D_0023BD7C = 0;
    memset(D_003839B0, 0, sizeof(D_003839B0));
    memset(&D_0035FFD0, 0, sizeof(D_0035FFD0));
    memset(D_00755BA0, 0, sizeof(D_00755BA0));
}

/* Puts the actor in its walk action when the forward control is held; returns 1 if it did. */
s32 Char_CheckWalk(DrawObjFull *o, u8 set) {
    if (o->ctrl.cur & 1) {
        o->act[0] = 1;
        o->act[1] = D_006DD930[set].s[3];
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* Puts the actor in its run action when run and forward are held; returns 1 if it did. */
s32 Char_CheckRun(DrawObjFull *o, u8 set) {
    u32 c;

    if (o->unkBA0 & 0x28) {
        return 0;
    }
    c = o->ctrl.cur;
    if ((c & 0x10) && (c & 1)) {
        o->act[0] = 1;
        o->act[1] = D_006DD930[set].s[6];
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* Puts the actor in its back-away action when the back control is held; returns 1 if it did. */
s32 Char_CheckBackAway(DrawObjFull *o, u8 set) {
    if ((o->unkBA0 & 0x20) && set == 0) {
        if (o->ctrl.cur & 2) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[set].s[5];
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        return 0;
    }
    if (o->ctrl.cur & 2) {
        o->act[0] = 1;
        o->act[1] = D_006DD930[set].s[9];
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* Starts motion 0x24 in action 4, or the actor's current variant otherwise, and activates the track banks. */
void initialize_actor_primary_four_motion_or_current_action_variant_candidate(Thing *t) {
    if (t->act[0] == 4) {
        func_0057CC60(t, 0x24, 102.0f, 0.0f);
    } else {
        func_0057CC60(t, (s16)(s32)t->act[3], 0.0f, 0.0f);
        activate_actor_animation_track_banks(t);
    }
}

/* Saves the actor's state and moves it to action 1 with a random substate from 0 to 2. */
void choose_variant_f_random_primary_one_state_zero_to_two_candidate(Thing *t) {
    u16 r;

    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = 1;
    r = func_001ADEF0(1);
    t->act[1] = r % 3;
    t->act[2] = 0;
    t->act[3] = 0;
    func_005B7E40(t);
    t->unkC36 = 1;
}

/* Finds an item slot in the character's hand slots (0 to 3) or its pouch (0x80 and up); returns 0xFF when it is
   not there. */
u8 Char_GetItemPlace(DrawObjFull *o, u8 slot) {
    u32 i;

    if (slot == 0) {
        return 0xFF;
    }
    for (i = 0; i < 4; i++) {
        if (o->unkC84[i] == slot) {
            return i;
        }
    }
    for (i = 0; i < 0x20; i++) {
        if (o->unkC88[i] == slot) {
            return i | 0x80;
        }
    }
    return 0xFF;
}

/* Moves a child object's position relative to the camera and stores the result. */
void adjust_child_position_relative_to_camera_candidate(u8 *o, ChildV *e, f32 s) {
    f32 dir[4];

    func_00340410(dir, D_00306338, (f32 *)&e->v);
    func_00340FC0(s, dir, (f32 *)&e->v, (f32 *)(o + 0x1E4));
    e->v = *(Vec3 *)(o + 0x1E4);
}

/* Clears a pool of 128 records and lists each one in its free table. */
void func_00590B60(void) {
    u8 i;

    memset(D_003B2290, 0, sizeof(D_003B2290));
    D_0023BD8C = 0;
    D_0023BD88 = 0x80;
    D_0023BD90 = 0;
    for (i = 0; i < 0x80; i++) {
        D_00386410[i] = &D_003B2290[i];
    }
}

/* Lets a related actor through only when the player owns the room's authority. */
s8 gate_related_actor_admission_by_room_owner_authority_candidate(Thing *t, void *p, s32 a, s32 b, f32 c) {
    if ((u8)test_actor_room_owner_authority_when_session_submode_requires_it_candidate(t) == 0) {
        return 0;
    }
    return func_00611900(t, p, a, b, c);
}

/* Clears the actor's contact results and, once its cooldown has run out, queues its collision shape. */
void reset_actor_contact_result_and_enqueue_collision_shape_with_cooldown_candidate(u8 *o) {
    u8 w;

    *(s32 *)(o + 0x138) = 0;
    *(s16 *)(o + 0x14E) = 0;
    o[0x13C] = 0;
    o[0x13F] = 0;
    o[0x116] = 0;
    o[0x11B] = 0;
    w = o[0x32];
    if (w != 0) {
        if ((w & 0xFF) != 0xFF) {
            o[0x32] = w - 1;
        }
        return;
    }
    if ((u16)D_0023BE08 < 0x40 && *(s32 *)(o + 0x1D8) != 0) {
        D_003937A0[(u16)D_0023BE08] = o;
        (*(u16 *)&D_0023BE08)++;
        return;
    }
}

/* Sets up the scenario's state: clears scene blocks, sets up the model arena and registers its cleanup callback. */
void initialize_scenario_service_state_model_arena_and_cleanup_callback_candidate(void) {
    func_005BA2B0();
    clear_two_scene_state_blocks();
    D_00306590.unk0 = 1;
    D_0023BB94 = 0;
    D_00306590.unkB = 0;
    set_scenario_primary_and_clear_three_subphases_and_timer_candidate(0);
    initialize_model_part_record_arena(0x12C0);
    clear_float_overlay_state_and_status();
    D_00306590.unk10[2] = 0;
    route_session_op_8101D0_or_811BB0(0);
    set_callback_slot_cleanup(4, func_005CE9A0);
    D_00306659[0] = 1;
    func_1AC0D0();
}

/* Tells whether a position is within the range for the given level of the player's position. */
s32 func_005902F0(f32 *pos, s8 range) {
    Vec3 p;

    if (D_0048BF88[0] != 0) {
        return 0;
    }
    p = *(Vec3 *)pos;
    if (range > 0) {
        p.y += 100.0f;
    }
    if (flvecCalcDistance(&p.x, D_00306338) < D_006D6CF0[range]) {
        return 1;
    }
    return 0;
}

/* Returns the character record of a given type (player, auxiliary or listed) and index. */
void *Char_Get(u8 type, u8 n) {
    void *p = NULL;

    switch (type) {
    case 0:
        p = &D_00476DD0[n];
        break;
    case 1:
        p = &D_003E8230[n];
        break;
    case 2:
        p = &D_003FFCA0[D_0071A030[n].thing];
        break;
    }
    return p;
}

/* Returns a byte of an in-use item slot's type, or -1 when the slot is not usable. */
s8 get_resource_template_signed_byte(u8 i) {
    ItemSlot *e = &D_003967D0[i];
    s8 r;

    if (e->active == 0) {
        return -1;
    }
    if (e->type == 0xFF) {
        return -1;
    }
    if (ItemSlot_TestFlags(i, 0x10) == 0) {
        return -1;
    }
    r = (s8)D_00716980[e->type].unkA[0];
    if (e->unk6 == 0x2D1E) {
        r = 0x12;
    }
    return r;
}

/* Starts a surface effect at the floor height under a position when the floor is type 0x81, with an optional
   scale. */
void spawn_surface81_effect_at_query_height_with_optional_scale_candidate(u8 *pos, f32 *scale, s32 kind) {
    Vec3 p;
    u8 floor;
    Obj250L *e;

    p = *(Vec3 *)pos;
    p.y = Coll_GetFloorHeight(&p.x, &floor, 0x81);
    if (floor == 0x81) {
        e = allocate_actor_owned_surface_effect_from_mode_table_candidate(NULL, kind, &p.x);
        if (e != NULL && scale != NULL) {
            *(Vec3 *)e->unkB4 = *(Vec3 *)scale;
            e->unk23E |= 4;
        }
    }
}

/* Creates an effect of the given kind at an offset from its owner, with the matrix and flags the kind table gives. */
Obj250L *allocate_actor_owned_surface_effect_from_mode_table_candidate(Thing *owner, s32 kind, f32 *ofs) {
    Obj250L *p;
    Mat44 *m;
    s32 id;

    id = D_0071A350[kind];
    m = NULL;
    if (owner != NULL) {
        m = (Mat44 *)((u8 *)owner + 0x50);
    }
    p = create_child_render_work_and_optional_parent_matrix_candidate(m, ofs, D_006DE480[id], id, 0, 0x1A193, update_effect_with_random_yaw);
    if (p != NULL) {
        p->unk4 = kind;
        p->unk50.m[3][2] = 0.0f;
        p->unk50.m[3][1] = 0.0f;
        p->unk50.m[3][0] = 0.0f;
        p->unk50.m[3][3] = 1.0f;
        p->unk23E = 0;
        p->owner = (DrawObjFull *)owner;
        func_005BA250(p);
    }
    return p;
}

/* Puts the actor in the substate for a newly pressed left or right control; returns 1 if it did. */
s32 transition_directional_substate_from_f78_edge_bits_candidate(DrawObjFull *o, u8 set) {
    if (o->ctrl.pressed & 8) {
        o->act[0] = 1;
        o->act[1] = D_006DD930[set].s[1];
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (o->ctrl.pressed & 4) {
        o->act[0] = 1;
        o->act[1] = D_006DD930[set].s[2];
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* Sets the actor's variant byte to a random 0 or 1 in a few selected states. */
void randomize_actor_family_secondary_variant_for_selected_states_candidate(DrawObjFull *o) {
    if (o->act[0] == 1) {
        switch (o->act[1]) {
        case 0:
            o->act[3] = (u16)func_001ADEF0(1) & 1;
            break;
        case 6:
            o->act[3] = (u16)func_001ADEF0(1) & 1;
            break;
        case 2:
            o->act[3] = (u16)func_001ADEF0(1) & 1;
            break;
        }
    } else if (o->act[0] == 3) {
        if (o->act[1] == 0) {
            o->act[3] = (u16)func_001ADEF0(1) & 1;
        }
    }
}

/* Sets up an actor whose health is gone: flags it, requests its room owner and plays its death sound. */
void enter_zero_health_action_four_and_publish_authority_event_zero_once_candidate(DrawObjFull *o) {
    o->unk54A |= 0x1F;
    o->unk31[1] = 0xFF;
    if (Char_TakeMotionChange(o)) {
        o->act[2] = 0;
    }
    if (o->visible != 0) {
        switch (o->act[2]) {
        case 0:
            o->act[2]++;
            o->unk54F = 0xA0;
            o->unkBA0 |= 0x140;
            FIELD(o, u8, 0xD14) = 1;
            o->unk544 = 0;
            Char_SaveStart(o);
            o->unk4E4[0] = 0;
            o->unk4E4[1] = 0;
            o->unk4E4[2] = 0;
            if (o->type == 0) {
                request_room_owner_by_session_mode(o->kind);
            }
            if (is_locally_controlled_actor(o) == 1) {
                D_0048BF60.unkA7 = 1;
                request_class0_actor_sound(o, 0);
            }
            break;
        case 1:
            break;
        }
    }
}

/* Saves the actor's state and moves it to action 1, picking its idle substate at random. */
void reset_actor_family_to_primary_one_with_random_idle_choice_candidate(Thing *t) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = 1;
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->act[0] == 1 && t->act[1] == 0) {
        if (FIELD(t, u8, 0x188) != 0) {
            if (func_001ADEF0(1) % 10 < 3) {
                t->act[1] = 0;
            } else {
                t->act[1] = 1;
            }
        } else {
            if (func_001ADEF0(1) % 10 <= 0) {
                t->act[1] = 0;
            } else {
                t->act[1] = 1;
            }
        }
    } else {
        t->act[1] = 0;
    }
    func_0057D780(t);
    t->unkC36 = 1;
}

/* Puts the actor in the substate for a held left or right control, when its flag is set; returns 1 if it did. */
s32 transition_directional_substate_phase_one_for_flag2000(DrawObjFull *o, u8 dir) {
    u32 f;

    if (!(o->unkBA0 & 0x800000)) {
        return 0;
    }
    f = o->ctrl.cur;
    if (f & 8) {
        o->act[0] = 1;
        o->act[1] = D_006DD930[dir].s[1];
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    if (f & 4) {
        o->act[0] = 1;
        o->act[1] = D_006DD930[dir].s[2];
        o->act[2] = 1;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

/* Starts the item action 0x2F for the selected item when the actor's flags allow it and tells the others; returns
   1. */
s32 start_selected_resource_action_two_f_when_template_and_actor_flags_admit_candidate(DrawObjFull *o, u8 *m) {
    if (test_actor_flags_and_mode_specific_resource_action_blocking_candidate(o, 1)) {
        return 1;
    }
    switch ((u8)test_selected_resource_template_flag_one_is_absent_candidate(o, m[0])) {
    case 0:
        if ((o->unkBA0 & 0x168) == 0 && o->act[1] != 0x2F) {
            *(u8 *)((s32)o + 0xC8F) = m[0];
            o->unkD92 |= 0x40;
            o->act[0] = 1;
            o->act[1] = 0x2F;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            serialize_actor_state_message_candidate(o, 1);
            if (o->unkC7C != o->unkC7F) {
                DemoCameraRequest(6, 0);
            }
        }
        break;
    case 1:
    case 2:
        break;
    }
    return 1;
}

/* Keeps the actor hidden until its room's owner is this player and its record is active, then moves it on after a
   timer. */
void func_005D74E0(DrawObjFull *o) {
    o->unk54A |= 5;
    FIELD(o, u8, 0xBBD) = 1;
    FIELD(o, u8, 0xC9E) = 1;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->visible = 0;
        break;
    case 1:
        if (D_0048BF7D[0] == get_first_room_owner(o->unk1E2)) {
            if (D_0071A05E[o->unkB98 * 0x60] != 0) {
                o->act[2]++;
                o->unkE = (s16)D_0071A071[o->unkB98 * 0x60] * 60 / D_0023BF7C;
            }
        }
        break;
    case 2:
        if (--o->unkE < 0) {
            FIELD(o, u8, 0xC48) = 4;
            D_0071A05A[o->unkB98 * 0x60] = 4;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x32);
            save_previous_primary_secondary_and_reset_actor_state_then_seed_timers_candidate(o, 5, 3);
        }
        break;
    }
}

s32 Char_CheckStopTurn(DrawObjFull *o) {
    u32 c = o->ctrl.cur;
    u8 k;

    if (!(c & 1)) {
        switch (o->unk54F) {
        case 3:
        case 1:
        case 2:
            k = 0;
            break;
        case 0x2E:
        case 0x2F:
            k = 2;
            break;
        case 0x22:
        case 0x24:
        case 0x23:
            k = 1;
            break;
        default:
            k = 0;
            break;
        }
        if (c & 8) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[k].s[1];
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        if (c & 4) {
            o->act[0] = 1;
            o->act[1] = D_006DD930[k].s[2];
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        } else {
            o->act[2] = 0xFF;
            return 1;
        }
    } else if (!(c & 0x10)) {
        o->act[0] = 1;
        o->act[1] = 3;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}

s32 Char_CheckWalkTurn(DrawObjFull *o) {
    u8 k;
    u32 c = o->ctrl.cur;

    if (!(c & 1)) {
        switch (o->unk54F) {
        case 3:
        case 1:
        case 2:
            k = 0;
            break;
        case 0x2E:
        case 0x2F:
            k = 2;
            break;
        case 0x22:
        case 0x24:
        case 0x23:
            k = 1;
            break;
        default:
            k = 0;
            break;
        }
        if (!(o->unkBA0 & 0x800000)) {
            if (c & 8) {
                o->act[0] = 1;
                o->act[1] = D_006DD930[k].s[1];
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                return 1;
            }
            if (c & 4) {
                o->act[0] = 1;
                o->act[1] = D_006DD930[k].s[2];
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
                return 1;
            }
        } else if (o->type == 0 && Char_CheckTurn(o, 0)) {
            return 1;
        }
        o->act[2] = 0xFF;
        return 1;
    }
    return 0;
}

void update_command_actor_terminal_flags_then_secondary_or_FB7_dispatch_candidate(DrawObjFull *o) {
    if (o->unk544 == 0) {
        switch (o->act[0]) {
        case 3:
        case 4:
        case 5:
            break;
        default:
            if (o->unkBA4 & 2) {
                o->unkBA0 |= 0xC0;
                Char_DropHeldItems(o, 0);
                o->unk54F = 0xA0;
                o->act[0] = 4;
                o->act[1] = 1;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
            } else {
                Char_DropHeldItems(o, 0);
                o->unk54F = 0xA0;
                o->act[0] = 4;
                o->act[1] = 0;
                o->act[2] = 0;
                o->act[3] = 0;
                Char_SaveStart(o);
            }
            break;
        }
    }
    Player_StepHeldStill(o);
    if (disabled_feature_query_zero(8)) {
        o->unkBA0 |= 0x10000000;
    }
    Char_TakePendingHit(o);
    if (o->act[0] >= 3) {
        dispatch_actor_secondary_action_immediately_candidate(o);
        if (o->act[0] < 3) {
            o->wayStep = 0;
            o->unkFB9[0] = 0;
            o->unkFB9[1] = 0;
            o->unkFB9[2] = 0;
        }
        return;
    } else {
        if (o->unkBA0 & 0x8000000) {
            dispatch_actor_secondary_action_immediately_candidate(o);
        } else {
            Npc_StepWay(o);
        }
    }
}

/* Searches the route graph for the way from one node to another; returns the first node of the way and sets the
   step count. */
s8 func_005CCF30(s8 from, s8 to, s8 *tbl, s32 depth, s32 *steps) {
    s32 i;
    s8 *p;

    for (i = 0; i < depth; i++) {
        if (D_0070E650[i] == from) {
            return -1;
        }
    }
    if (depth >= 0x80) {
        return -1;
    }
    D_0070E650[depth] = from;
    if ((p = find_route_graph_node_list_by_signed_id_candidate(from, tbl)) != NULL) {
        for (; p[0] != -1 && *steps == 0; p += 3) {
            if (to == p[0]) {
                *steps = p[1] + 1;
            } else if (depth + 1 < 0x80) {
                func_005CCF30(p[0], to, tbl, depth + 1, steps);
            }
        }
        if (*steps != 0) {
            *steps = p[-1] + 1;
            return p[-3];
        }
    }
    return -1;
}

/* Runs the collision step on the eight primary actors and every secondary actor, then applies surface state to
   them. */
void func_005A9D20(void) {
    DrawObjFull *n;
    u32 i;

    for (i = 0; i < 8; i++) {
        func_00637630(&D_00476DD0[i]);
    }
    for (n = D_0023BE04; n != NULL; n = n->next) {
        func_00637630(n);
    }
    walk_secondary_actor_list_apply_collision_and_surface_state_candidate();
}

/* Sends the actor to its dying state or to a recovery state by its flags, drops what it holds and tells the
   others. */
void select_terminal_or_recovery_action_from_ba0_and_actor143_flags_candidate(DrawObjFull *o, s32 step) {
    if ((o->unkBA0 & 0x200000) || (FIELD(o, u8, 0x143) & 8)) {
        o->unk544 = 0;
        o->unkBA0 |= 0x210000;
        Char_DropHeldItems(o, 0);
        o->unk54F = 0xA0;
        o->act[0] = 4;
        o->act[1] = 0;
        o->act[2] = step;
        o->act[3] = 0;
        Char_SaveStart(o);
        serialize_actor_state_message_candidate(o, 1);
        Char_DropHeldItems(o, 0);
    } else {
        o->unk544 = 0;
        o->unkBA0 &= ~0x68;
        o->unkBA0 |= 0x8;
        o->act[0] = 1;
        o->act[1] = 0x60;
        o->act[2] = step;
        o->act[3] = 0;
        Char_SaveStart(o);
        serialize_actor_state_message_candidate(o, 1);
    }
}

/* Tells whether the actor is hidden, flagged out, or in one of the action 1 states that must not be broken off. */
s32 test_actor_inactive_flagged_or_selected_action_one_response_states_candidate(DrawObjFull *o) {
    if (o->visible == 0) {
        return 1;
    }
    if (o->unkBA0 & 0x1C8) {
        return 1;
    }
    if (o->act[0] != 1) {
        return 0;
    }
    switch (o->unk54F) {
    case 8:
    case 0xA:
    case 0xB:
    case 0xD:
    case 0x1A:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x27:
    case 0x2B:
    case 0x30:
    case 0x31:
    case 7:
    case 0x44:
    case 0x46:
        return 1;
    }
    return 0;
}

/* Returns the entry of the current scenario's callback table for the given index, or NULL for a scenario without a
   table. */
void *resolve_scenario_callback_pointer(u8 idx) {
    switch (D_00306590.unk1A) {
    case 6:
        return D_0074ECF0[idx];
    case 0xA:
        return D_00750ED0[idx];
    case 0xF:
        return D_0074FDC0[idx];
    case 0x1A:
        return D_00750440[idx];
    case 0x1E:
        return D_24A628[idx];
    case 0x28:
        return D_0076AE20[idx];
    }
    return NULL;
}

s32 Char_CheckZonesAndIdle(DrawObjFull *o) {
    u8 old = o->unkBBD;

    Char_TouchZones(o, 3, 7);
    Char_TouchZones(o, 3, 8);
    if (o->unkAD4) {
        o->unkAB8 = 0;
        return 1;
    }
    if (o->unkAB8) {
        if (o->type == 0 && !o->isNpc) {
            clear_gameplay_ui_owner_gate_and_close_candidate();
        }
        switch (o->unk54F) {
        case 0x16:
            o->unkAB8 = 0;
            if (!o->unkAB9) {
                return 0;
            }
            o->act[0] = 1;
            o->act[1] = 0xDD;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
    }
    if (Char_DoZoneAction(o, 0)) {
        serialize_actor_state_message_candidate(o, 3);
        return 1;
    }
    if (o->unkBBD == old) {
        o->unkBBD = 0;
    }
    if (!(o->unkBA0 & 0x28) && o->unkBBD >= (D_00306590.unkC ? 20 : 40)) {
        switch (o->unk54F) {
        case 1:
        case 3:
            o->unkC = D_00306590.unkC ? 900 : 1800;
            o->act[0] = 1;
            o->act[1] = 0xAE;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            clear_actor_action_latches_and_send_compact_sequenced_event_candidate(o, 3, o->unkCB0);
            return 1;
        }
    }
    return 0;
}
