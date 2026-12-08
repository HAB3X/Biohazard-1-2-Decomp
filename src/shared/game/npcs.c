/* The room's NPCs (survivors and such): 0x1170-byte objects from the pool D_003E8230, placed
   from the 64 NPC records D_003614F0. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "enemy.h"
#include "model.h"
#include "item.h"
#include "gamedecl.h"

typedef struct {
    u8 active;          /* 0x00 */
    u8 scenario;        /* 0x01 */
    u8 unk2[2];
    u16 model;          /* 0x04: its NPC model (D_006E2490) */
    u8 mark;            /* 0x06: put a map mark on it */
    u8 flags;           /* 0x07: 1 placed, 8 ..., 0x10 ... */
    f32 pos[3];         /* 0x08 */
    u16 heading;        /* 0x14 */
    s16 hp;             /* 0x16 */
    u8 unk18[0x1E - 0x18];
    u8 state;           /* 0x1E: 1, 2 ... */
    s8 only;            /* 0x1F: only in this random variant (+1; 0: always) */
    u8 unk20;
    u8 unk21;           /* 0x21 */
    u16 flags2;         /* 0x22: 0x10 ..., 0x20 ... */
    s8 unk24;           /* 0x24 */
    u8 unk25[3];
    s32 unk28;          /* 0x28 */
    u8 unk2C[4];
    s32 unk30;          /* 0x30 */
    s8 variant;         /* 0x34 */
    u8 unk35[3];
    s32 unk38[3];       /* 0x38 */
    u8 unk44[4];
    u8 unk48[4];        /* 0x48 */
    u8 unk4C[4];        /* 0x4C */
    u8 item;            /* 0x50: the item it holds */
    u8 unk51[0x78 - 0x51];
} NpcRecord;            /* 0x78 */

#ifdef VERSION_F2
typedef struct {
    u8 unk0[0x1180];
} Obj1170;
#else
typedef struct {
    u8 unk0[0x1170];
} Obj1170;
#endif

typedef struct {
    u8 unk0[2];
    u8 shared;          /* 0x02: uses the shared motions */
    u8 unk3;            /* 0x03 */
    u8 unk4;            /* 0x04: D_006E2480 */
    u8 unk5;
    s16 hp;             /* 0x06 */
    f32 scale;          /* 0x08 */
    f32 unkC;           /* 0x0C */
    u8 unk10[4];
} NpcModelInfo;         /* 0x14 */

/* Placement fields, each through its own symbol (stride 0x78 like D_003614F0). */
typedef struct {
    s8 v;
    u8 pad[0x77];
} NpcPlaceS8;

typedef struct {
    f32 v[3];
    u8 pad[0x6C];
} NpcPlaceVec;
typedef struct {
    u16 v;
    u8 pad[0x76];
} NpcPlaceU16;
typedef struct {
    u8 v;
    u8 pad[0x77];
} NpcPlaceU8;
typedef struct {
    s32 v;
    u8 pad[0x74];
} NpcPlaceS32;

/* An NPC's turn in a conversation (at 0x10A4). */
typedef struct {
    s8 state;           /* 0x0 */
    u8 unk1[7];
    s16 timer;          /* 0x8 */
    u8 unkA[2];
    s16 wait;           /* 0xC */
} NpcCycle;

typedef struct {
    Vec3 p[3];
} NpcSpots;

/* Unless held (0xBA0 & 0x80000): its mode 0xFB7 becomes m (restarting its actions if it changes),
   and it's shown. */
#define NPC_MODE(n, m)                      \
    if (!((n)->unkBA0 & 0x80000)) {         \
        if ((n)->unkFB7 != (m)) {           \
            (n)->act[0] = 0;                \
            (n)->act[1] = 0;                \
            (n)->act[2] = 0;                \
            (n)->act[3] = 0;                \
            (n)->unkFB8[0] = 0;             \
        }                                   \
        (n)->unkFB7 = (m);                  \
        (n)->visible = 1;                   \
    }

#define NPC_WAKE(n) NPC_MODE(n, 0)

extern NpcRecord D_003614F0[0x40];
extern Obj1170 D_003E8230[10];
extern Npc *D_00386BA0[10];         /* the free ones */
extern Npc *D_0023BE00;             /* the list's last */
extern Npc *D_0023BE04;             /* the list */
extern NpcModelInfo D_006E2490[];
extern s32 D_006E2480[];
extern s32 D_006E7C30[];
extern f32 **D_006E7C50[];
extern u8 D_003F3090[][0x1468];     /* the NPC models */
extern u8 D_004948D0[];

/* Puts item slot in an NPC's hand. */
extern u8 D_003967D2[][0x3C];

extern u8 D_003967F8[][0x3C];
extern DrawObjFull D_00476DD0[];
extern NpcPlaceS8 D_003614F1[0x40];     /* .scenario */
extern NpcPlaceVec D_003614F8[0x40];    /* .pos */
extern NpcPlaceU16 D_00361504[0x40];    /* .heading */
extern NpcPlaceU8 D_0036150E[0x40];     /* .state */
extern NpcPlaceS32 D_00361518[0x40];    /* .unk28 */
extern u32 D_0048AD90[];
extern NpcSpots D_006FB650;     /* the spots Npc_IsNearSpot checks */
extern DrawObjFull *D_0023BDF4;     /* the things */

void *memset(void *p, s32 c, u32 n);
void Player_Step(Npc *n);
void compact_resource_heap_around_two_parameterized_load_calls_candidate(u8 slot, u8 model, u8 a, u8 b);
void refresh_actor_b9b_class_from_flags_and_percentage_candidate(void *o);
s8 select_actor_collision_numeric_mask_by_category_and_session_mode_candidate(void *o);
Npc *construct_auxiliary_actor_from_owned_template_and_standard_callbacks(u16 model);
s32 ItemSlot_TestFlags(s16 id, s32 a);
void *ItemSlot_ShowInHand(u8 slot);
s16 Char_GetHeldWeaponKind(void *o);
void enqueue_four_byte_entity_payload_for_matching_registry_owner(s32 type, u8 id, u8 *b, u8 player);   /* (marks.c: s32s) */
void flMemcpy(void *dst, const void *src, s32 n);
void load_s01_npc00_sound_bank_into_slot_thirteen_candidate(s32 a);
s32 func_00347340(void *o, s32 a, s32 b);
void dispatch_6c45d0_eight_command_states_and_common_post_steps_candidate(Npc *n);
void dispatch_actor_eight_command_states_and_run_common_post_steps_candidate(Npc *n);
void dispatch_actor_6bda50_eight_command_states_and_common_post_steps_candidate(Npc *n);
void dispatch_actor_6ed9c0_numeric_command_then_shared_updates_candidate(Npc *n);
void update_actor_6d6de0_primary_command_dispatch_candidate(Npc *n);
void dispatch_6c52a0_eight_command_states_and_common_post_steps_candidate(Npc *n);
void dispatch_6c2bb0_eight_command_states_and_common_post_steps_candidate(Npc *n);
void dispatch_6c20b0_eight_command_states_and_common_post_steps_candidate(Npc *n);
s32 instantiate_enabled_auxiliary_actor_descriptors_for_room_policy(void);
void Zone_CheckFloorSwitches(Npc *n);
void Char_UpdateHeldItem(Npc *n);
void remap_actor_substate_after_surface_type_change_candidate(Npc *n);
void Char_UpdateFace(Npc *n);
void Char_LinkFace(Npc *n);
void func_00346B90(void *o);
void func_00652910(Npc *n);
void Zone_Trigger(f32 r, f32 *pos, void *o, s32 a);

/* The NPCs' update: by state, then the common parts. */
s32 is_session_submode_1_or_2(void);

s32 test_registry_entity_owned_by_current_local_actor(s32 a, s32 slot);
void Char_SetUpPush(Npc *n);
void Char_UpdateMatrix(void *o);
void build_rotated_actor_displacement_candidate_0062CA30(void *o);
void Char_StepCollSphere(void *o);
void enqueue_actor_tag1_with_class_and_locality_selected_tag0_or3_candidate(void *o);
s32 RoomObj_FindUnder(s8 *area, f32 *pos);
s32 Npc_FindRecord(s32 model, s32 hp, u32 flags);
s32 set_inactive_auxiliary_descriptor_room_position_and_heading(s32 model, s8 scenario, f32 *pos, u16 heading);
void func_001D50F0(u8 slot, u8 model, u8 a);
void send_room_member_op(u8 slot, u8 model, u8 a, u8 b);
void pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(Npc *n, s32 a);
void *Talk_FindTalker(s32 a, u16 model, s32 b);
s32 Talk_IsSpeaker(s32 a, u16 model);
void advance_actor_phase_1150_and_clear_fd0_fd2_fd3(Npc *n);
f32 Char_GetDistance(Npc *n, f32 *pos);
s32 test_script_position_or_global_flag8_without_flag20000_candidate(Npc *n);
void steer_actor_toward_indexed_fixed_script_position_candidate(Npc *n, s32 a);
void start_fcc_script_motion_and_idle_when_finished_candidate(Npc *n, s32 a);
s32 test_script_position_below_100_or_global_bit8_clear_candidate(Npc *n);
s32 test_actor_within_20_of_script_position_1124_candidate(Npc *n, s32 a);
s32 test_actor_signed_fcc_equals_zero(Npc *n);
s32 test_script_position_or_global_flag20000_candidate(Npc *n);
void tail_follow_script_roster_target_6bcba0(Npc *n);
s32 complete_script_phase_near_fixed_position_or_publish_when_bit8_clear_candidate(Npc *n);
s32 test_active_roster_record_id_one_in_same_room_without_ba0_1f0_candidate(Npc *n);
void EvFlag_PutAsOurs(s32 a, s32 b);
s32 admit_script_target_portal_or_stage_transition_points_candidate(Npc *n);
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);

/* The next point on the way from b to a through the room's route nodes (navnodes.c). */
s8 Nav_NextPoint(f32 *out, f32 *a, f32 *b);

void service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(Npc *n);
void initialize_actor_command_state_one_and_mark_slot_record_candidate(Npc *n);
void admit_and_publish_actor_command_state_two_then_route_motion_candidate(Npc *n);
void set_actor_selector_32_ff_and_tail_enter_command_625930_candidate(Npc *n);
void tail_enter_actor_command_625c50_candidate(Npc *n);
void tail_enter_actor_command_625670_candidate(Npc *n);
void tail_route_actor_motion_from_field_10a4_candidate(Npc *n);
void actor_command_state_four_noop(Npc *n);
void classify_actor_command_admission_or_tick_6bc590_candidate(Npc *n);
void tick_actor_saved_transform_restore_sequence_candidate(Npc *n);
void tick_actor_route_endpoint_and_room_transfer_sequence_candidate(Npc *n);
void poll_actor_command_transition_and_route_primary_state_candidate(Npc *n);

/* A free NPC (keeping its kind), put first in the list (last with back). */
Npc *Npc_Alloc(s32 back) {
    Npc *n;
    u8 kind;

    if (D_0023BDFC == 0) {
        return NULL;
    }
    D_0023BDFC--;
    n = D_00386BA0[D_0023BDFC];
    kind = n->kind;
    memset(n, 0, sizeof(Obj1170));
    n->kind = kind;
    n->unk6 = (u32)((u8 *)n - (u8 *)D_003E8230) / sizeof(Obj1170);
    if (D_0023BE04 == NULL) {
        D_0023BE00 = n;
        D_0023BE04 = n;
        n->prev = NULL;
        n->next = NULL;
    } else if (back == 0) {
        n->next = D_0023BE04;
        n->prev = NULL;
        D_0023BE04->prev = n;
        D_0023BE04 = n;
    } else {
        n->next = NULL;
        n->prev = D_0023BE00;
        D_0023BE00->next = n;
        D_0023BE00 = n;
    }
    return n;
}

/* A new NPC of model. */
#ifdef NON_MATCHING /* first draft; 50 instructions differ (original: 193) */
Npc *construct_auxiliary_actor_from_owned_template_and_standard_callbacks(u16 model) {
    Npc *n = Npc_Alloc(1);
    NpcModelInfo *info;
    f32 *m;
    u8 i;

    if (n == NULL) {
        return NULL;
    }
    info = &D_006E2490[model];
    n->active = 1;
    n->unkB98 = info->shared != 0 ? 5 : 3;
    n->unkBB4 = model;
    n->unk4[0] = info->shared != 0 ? 5 : 3;
    n->type = 1;
    n->update = Player_Step;
    n->draw = (void *)D_00341EB0;
    n->model = (ObjModel *)D_003F3090[n->kind];
    n->unk54D = 0;
    n->held = 0xFF;
    compact_resource_heap_around_two_parameterized_load_calls_candidate(n->kind, n->unkBB4, n->unk54D, n->held);
    n->unkB99 = info->shared;
#ifndef VERSION_F2 /* File 2 has no unkB9A */
    n->unkB9A = info->unk3;
#endif
    n->unk544 = info->hp;
    n->unk546 = n->unk544;
    refresh_actor_b9b_class_from_flags_and_percentage_candidate(n);
    n->unkB9C = n->unkB9B;
    n->unkAA8 = info->unkC;
    n->unkBC4 = 1.0f;
    n->unkBC0 = 1.0f;
    n->unk199 = select_actor_collision_numeric_mask_by_category_and_session_mode_candidate(n);
    n->unk38[2] = 0.0f;
    n->unk38[1] = 0.0f;
    n->unk38[0] = 0.0f;
    n->unk94 = 0;
    n->unk92 = 0;
    n->unk90 = 0;
    n->unkB4[2] = n->unkB4[1] = n->unkB4[0] = info->scale;
    n->unkD8[2] = 0;
    n->unkD8[1] = 0;
    n->unkD8[0] = 0;
    n->unkE4[2] = 0;
    n->unkE4[1] = 0;
    n->unkE4[0] = 0;
    n->unkF0 = 1.0f;
    n->unk1A8 = D_006E7C30[0];
    m = *D_006E7C50[0];
    n->unk1AC[0] = m[0];
    n->unk1AC[1] = m[1];
    n->unk1B4[0] = m[2];
    n->unk1B4[1] = m[3];
    n->unk1BC[0] = n->unk1AC[0];
    n->unk1BC[1] = n->unk1AC[1];
    n->unk1C4[0] = n->unk1B4[0];
    n->unk1C4[1] = n->unk1B4[1];
    n->unkCB8 = (s32)*D_006E7C50[0];
    n->unkAB0 = D_0023AE88;
    n->unk1D8 = D_006E2480[info->unk4];
    n->unk1DC = n->unkAEC;
    n->unkBA4 |= 2;
    n->motions[0] = D_004BBA40;
    n->motions[1] = n->unkB99 != 0 ? D_004B7BA0 : D_004B9AF0;
    n->motions[2] = D_004948D0;
    n->motions2[0] = D_004948D0;
    n->motions2[1] = n->unkB99 != 0 ? D_004B7BA0 : D_004B9AF0;
    n->motions2[2] = n->motions2[1];
    n->unk524 = 5;
    for (i = 0; i < ((Slot1468 *)n->model)->nparts; i++) {
        n->unkF4[i] = 1;
    }
    if (n->unk54D != 1) {
        n->unkF4[1] = 0;
    }
    n->unk1E2 = D_00306590.unk1C;
    n->unkFD7 = 0;
    n->unkBB0 = 0;
    n->unkBAC = 0;
    n->unkBB6 = 0;
    n->unkBB8 = 0;
    n->unkCE8 = -1;
    return n;
}
#endif

void select_actor_attached_resource_candidate(DrawObjFull *o, s32 slot) {
    s32 owner;

    if (slot == 0) {
        return;
    }
    if (ItemSlot_TestFlags(D_003967D2[(u8)slot][0], 1) == 0) {
        return;
    }
    o->unkC7C = slot;
    if (o->type == 0) {
        owner = o->kind + 1;
    } else {
        owner = o->unkBB4 + 5;
    }
    *(s16 *)D_003967F8[o->unkC7C] = owner;
    ItemSlot_ShowInHand(o->unkC7C);
    o->unkCA8 = Char_GetHeldWeaponKind(o);
}

void func_005E91A0(Npc *n) {
    s16 i;
    s16 j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 2; j++) {
            n->unkE58[i][j][0] = 0;
            n->unkE58[i][j][1] = 0;
            n->unkE58[i][j][2] = 0;
        }
    }
}

void publish_zero_actor_transition_payload_candidate(u8 slot) {
    u8 b[4];

    b[0] = 0;
    b[1] = 0;
    b[2] = 0;
    b[3] = 0;
    enqueue_four_byte_entity_payload_for_matching_registry_owner(1, slot, b, D_0048BF60.unk1D);
}

/* Starts NPC n's next step: unkFD0 cleared, the step count up. */
void advance_actor_phase_1150_and_clear_fd0_fd2_fd3(Npc *n) {
    n->unkFD0[0] = 0;
    n->unk1150++;
    n->unkFD0[2] = 0;
    n->unkFD0[3] = 0;
}

/* Whether NPC record i's model is one the scenario loads (1) or not (-1). */
s32 func_00652AC0(s32 i, s32 scenario) {
    NpcRecord *r = &D_003614F0[i];
    s32 k;

    for (k = 0; k < 4; k++) {
        if (r->model == D_0048A010[scenario][k].model) {
            return 1;
        }
    }
    return -1;
}

/* Places the scenario's NPCs from their records. */
#ifdef NON_MATCHING /* first draft; 184 instructions differ (original: 282) */
s32 instantiate_enabled_auxiliary_actor_descriptors_for_room_policy(void) {
    NpcRecord *r;
    Npc *n;
    s32 i;
    s32 k;

    for (r = D_003614F0, i = 0, k = 0; i < 0x40; i++, r++) {
        if (r->active == 0 || !(r->flags & 1) || func_00652AC0(i, D_00306590.unk1C) < 0) {
            continue;
        }
        n = construct_auxiliary_actor_from_owned_template_and_standard_callbacks(r->model);
        if (r->model == 0x64) {
            if (D_00306590.unk1A != 1 && r->mark != 0) {
                register_unique_room_entity_kind_and_id_in_first_free_slot(1, i);
            }
        } else if (r->mark != 0) {
            register_unique_room_entity_kind_and_id_in_first_free_slot(1, i);
        }
        n->slot = i;
        n->unk38[0] = r->pos[0];
        n->unk38[1] = r->pos[1];
        n->unk38[2] = r->pos[2];
        n->unk92 = r->heading;
        n->unk544 = r->hp;
        *(s8 *)&n->unk31[2] = r->variant;
        refresh_actor_b9b_class_from_flags_and_percentage_candidate(n);
        n->unkB9C = n->unkB9B;
        n->unkFB7 = 0x10;
        flMemcpy(n->unkC84, r->unk4C, 4);
        select_actor_attached_resource_candidate((DrawObjFull *)n, r->item);
        n->unk1162 = 0;
        if (r->flags2 & 0x10) {
            r->flags |= 0x10;
        }
        if (r->flags & 8) {
            n->unkBA0 |= 0x1000000;
        }
        if (r->unk30 < 0) {
            n->unkFCF = 0;
        } else {
            n->unkFCF = r->unk30;
        }
        n->unk1150 = r->unk28;
        n->unk1E2 = r->scenario;
        n->unk102C = 0;
        n->unkFD6 = 0xFF;
        n->unk1040[0] = r->unk38[0];
        n->unk1040[1] = r->unk38[1];
        n->unk1040[2] = r->unk38[2];
        n->unk1134[0] = r->unk48[0];
        n->unk1134[1] = r->unk48[1];
        n->unk1134[2] = r->unk48[2];
        n->unk1134[3] = r->unk48[3];
        n->unk1020 = r->unk24;
        n->unk1154 = r->unk21;
        if (n->unk1E2 == D_00306590.unk1C) {
            n->visible = 1;
        } else {
            n->visible = 0;
        }
        switch (n->unkBB4) {
        default:
            n->update = NULL;
            break;
        case 0xC:
            n->update = dispatch_6c45d0_eight_command_states_and_common_post_steps_candidate;
            break;
        case 0x1D:
            n->update = dispatch_actor_eight_command_states_and_run_common_post_steps_candidate;
            break;
        case 0x64:
            n->update = dispatch_actor_6bda50_eight_command_states_and_common_post_steps_candidate;
            if (r->unk38[0] == 9) {
                n->unk1150 = 0x28;
            } else if (r->unk38[0] == 6) {
                n->unk1150 = 0x14;
            } else {
                n->unk1150 = 0;
            }
            break;
        case 0x6A:
            n->update = dispatch_actor_6bda50_eight_command_states_and_common_post_steps_candidate;
            break;
        case 0x65:
            n->update = dispatch_actor_6ed9c0_numeric_command_then_shared_updates_candidate;
            break;
        case 0x67:
            n->update = update_actor_6d6de0_primary_command_dispatch_candidate;
            break;
        case 0x26:
        case 0x79:
        case 0x7C:
        case 0x84:
            n->update = dispatch_6c52a0_eight_command_states_and_common_post_steps_candidate;
            break;
        case 0xCB:
            n->update = dispatch_6c2bb0_eight_command_states_and_common_post_steps_candidate;
            break;
        case 0xCE:
            n->update = dispatch_6c20b0_eight_command_states_and_common_post_steps_candidate;
            break;
        }
        n->unkFD0[0] = 0;
        n->unkFD0[1] = 0;
        n->unkFD0[2] = 0;
        n->unkFD0[3] = 0;
        if (n->unk544 > 0) {
            if (r->state == 2) {
                n->unk1154 = r->unk21;
                n->visible = 0;
                n->unkFCF = 5;
            } else if (r->state == 1) {
                n->visible = 0;
                n->unkFD0[0] = 0xA;
            }
        } else if (r->flags2 & 0x20) {
            r->unk30 = 4;
            n->unkFCF = 4;
        } else {
            n->unkFCF = 2;
        }
        n->unkFB8[0] = 0;
        n->unkFB8[1] = 0;
        n->unkFB8[2] = 0;
        n->unkFB8[3] = 0;
        func_005E91A0(n);
        publish_zero_actor_transition_payload_candidate(n->slot);
        func_00347340(n, 0, k);
        k++;
    }
    load_s01_npc00_sound_bank_into_slot_thirteen_candidate(0);
    return 0;
}
#endif

/* The NPCs in our scenario when the room starts. */
void func_00651660(void) {
    Npc *n = D_0023BE04;

    while (n != NULL) {
        if (n->active == 0) {
            continue;
        }
        if (n->unk1E2 != D_00476DD0[D_0048BF60.unk1D].unk1E2) {
            n = n->next;
            continue;
        }
        Zone_CheckFloorSwitches(n);
        n->unkBA4 &= ~0x80;
        if (n->unkBA0 & 0x80000000) {
            Char_UpdateHeldItem(n);
        }
        remap_actor_substate_after_surface_type_change_candidate(n);
        Char_UpdateFace(n);
        n = n->next;
    }
}

/* An NPC being pushed (0xD80 a frame for 0xD90 frames, ending at 0xD74): 2 while it lasts, 1
   on its last frame, 0 when there's none (or it can't be pushed now, which cancels it). */
s32 apply_nonlocal_class_one_actor_position_correction_until_D90_expires_candidate(Npc *n) {
    f32 *vy;
    f32 *vz;

    if (!is_session_submode_1_or_2()) {
        return 0;
    }
    if (n->type != 1) {
        return 0;
    }
    if (test_registry_entity_owned_by_current_local_actor(1, n->slot) || (n->unk54A & 0x4000)) {
        n->unkD90 = 0;
        n->unkD80[0] = 0.0f;
        n->unkD80[1] = 0.0f;
        n->unkD80[2] = 0.0f;
        n->unkD8E = 0;
        return 0;
    }
    Char_SetUpPush(n);
    vy = &n->unkD80[1];
    vz = &n->unkD80[2];
    n->unkD80[1] = 0.0f;
    n->unk38[0] += n->unkD80[0];
    n->unk38[1] += *vy;
    n->unk38[2] += *vz;
    if (n->unkD90 == 0) {
        return 0;
    }
    if (--n->unkD90 != 0) {
        n->unk54A |= 1;
        return 2;
    }
    *(Vec3 *)n->unk38 = *(Vec3 *)n->unkD74;
    if (n->unkD90 == 0) {
        n->unkD80[0] = 0.0f;
        *vy = 0.0f;
        *vz = 0.0f;
        n->unkD8E = 0;
    }
    return 1;
}

/* Once a frame: the NPCs (only those in our scenario do anything). */
#ifdef NON_MATCHING /* first draft; File 1: 68 instructions differ (original: 198), File 2: 108 instructions differ (original: 214) */
void func_00651340(void) {
    NpcRecord *r;
    Npc *n = D_0023BE04;
    s8 area;

    while (n != NULL) {
        if (n->active == 0) {
            continue;
        }
        if (n->unk1E2 != D_00476DD0[D_0048BF60.unk1D].unk1E2) {
            n->visible = 0;
            n = n->next;
            continue;
        }
        Char_LinkFace(n);
        FIELD(n, s32, 0x190) = 0x1FFFF;
        FIELD(n, s32, 0x194) = 0;
        FIELD(n, s8, 0xC82) = 0;
        FIELD(n, s16, 0xD92) = 0;
        FIELD(n, s8, 0xB9E) = 0;
        n->unk54A = 0;
        FIELD(n, s16, 0xBDC) = 0;
        FIELD(n, s16, 0xBDE) = 0;
        n->unkBA0 &= 0xDDBDFFFF;
        n->unkBA4 &= ~0x40;
        n->unk553 = 1;
        if (n->unk31[1] == 0xFF) {
            n->unk31[1] = 0;
        }
        r = &D_003614F0[n->slot];
        if (!(r->flags2 & 1)) {
            n->unk54A |= 1;
        }
        if (!(r->flags2 & 2)) {
            n->unk54A |= 4;
        }
        if (r->flags2 & 8) {
            n->unkBA0 |= 0x400000;
        }
        if (r->flags2 & 0x10) {
            n->unk31[1] = 0xFF;
        }
        FIELD(n, f32, 0x44) = n->unk38[0];
        FIELD(n, f32, 0x48) = n->unk38[1];
        FIELD(n, f32, 0x4C) = n->unk38[2];
        FIELD(n, s16, 0xA0) = n->unk90;
        FIELD(n, s16, 0xA2) = n->unk92;
        FIELD(n, s16, 0xA4) = n->unk94;
        FIELD(n, s16, 0xA6) = FIELD(n, s16, 0x96);
        func_00346B90(n);
        if (n->update != NULL) {
            ((void (*)(Npc *))n->update)(n);
        } else {
            func_00652910(n);
        }
        Zone_Trigger(50.0f, n->unk38, n, 1);
        if (apply_nonlocal_class_one_actor_position_correction_until_D90_expires_candidate(n) != 0) {
            Char_UpdateMatrix(n);
            n->unk54A |= 4;
        } else {
            build_rotated_actor_displacement_candidate_0062CA30(n);
            Char_UpdateMatrix(n);
        }
        Char_StepCollSphere(n);
        enqueue_actor_tag1_with_class_and_locality_selected_tag0_or3_candidate(n);
        if (n->unkBA4 & 0x08000000) {
            n->unkBA4 &= ~0x08000000;
            func_00346B90(n);
        }
        if (RoomObj_FindUnder(&area, n->unk38) != 0) {
            n->unkBA0 |= 0x4000;
            if (FIELD(n, u8, 0xCB0) != area) {
                RoomObj_MoveChar(area, FIELD(n, s8, 0xCB0));
                FIELD(n, u8, 0xCB0) = area;
            }
            FIELD(n, f32, 0x170) += RoomObj_GetLift(FIELD(n, u8, 0xCB0));
            n->unk54A |= 1;
        } else {
            if ((n->unkBA0 & 0x4000) && !(n->unk54A & 2)) {
                RoomObj_MoveChar(-1, FIELD(n, s8, 0xCB0));
                FIELD(n, u8, 0xCB0) = 0;
            }
            n->unkBA0 &= ~0x4000;
        }
        FIELD(n, s8, 0x102A) = 0;
        FIELD(n, s8, 0x1112) = 0;
        FIELD(n, s8, 0x1113) = 0;
        FIELD(n, s8, 0xC53) = 0;
        n = n->next;
    }
}
#endif

/* Script op: the NPCs of model args[0] hold item args[1] (if they carry it). */
s32 script_op_select_object_resource_candidate(u32 *args) {
    s8 model = *(s8 *)&args[0];
    s32 i;
    s32 k;
    u8 s;
    s16 id = *(s16 *)&args[1];
    NpcRecord *r;

    if (model < 0 || id < 0) {
        return 0;
    }
    for (r = D_003614F0, i = 0; i < 0x40; i++, r++) {
        if (r->active != 0 && r->model == model) {
            for (k = 0; k < 4; k++) {
                s = r->unk4C[k];
                if (s != 0 && id == D_003967D0[s].unk6) {
                    r->item = s;
                    return 0;
                }
            }
        }
    }
    return 0;
}

#pragma push

#pragma optimization_level 4

/* The (first unplaced) NPC record of a model: its hp (if >= 0) and its flags (top bits: 0x80000000
   clear, 0x40000000 set, 0x20000000 assign the low byte); flags2 follows flags 0x10 and 0x40. */
s32 Npc_FindRecord(s32 model, s32 hp, u32 flags) {
    u8 i;
    NpcRecord *r;

    for (i = 0; i < 0x40; i++) {
        r = &D_003614F0[i];
        if (model == r->model && !(r->flags & 1)) {
            if (hp >= 0) {
                D_003614F0[i].hp = hp;
            }
            if (flags & 0x80000000) {
                D_003614F0[i].flags &= ~(flags & 0xFFFFFFF);
            } else if (flags & 0x40000000) {
                D_003614F0[i].flags |= flags & 0xFFFFFFF;
            } else if (flags & 0x20000000) {
                D_003614F0[i].flags = flags;
            }
            if (D_003614F0[i].flags & 0x10) {
                D_003614F0[i].flags2 |= 0x10;
            } else {
                D_003614F0[i].flags2 &= ~0x10;
            }
            D_003614F0[i].state = 0;
            D_003614F0[i].unk28 = 0;
            if (D_003614F0[i].flags & 0x40) {
                D_003614F0[i].flags2 |= 0x20;
            } else {
                D_003614F0[i].flags2 &= ~0x20;
            }
            break;
        }
    }
    return 0;
}

#pragma pop

void func_00652360(void) {
}

#pragma push

#pragma optimization_level 4

/* The NPC of a model (in this variant) is placed at (x, y, z); its map mark shown. */
s32 Npc_PlaceModel(s32 model, s32 x, s32 y, s32 z) {
    u8 i;
    s32 ok;
    NpcRecord *r;

    for (i = 0; i < 0x40; i++) {
        r = &D_003614F0[i];
        ok = 1;
        if (r->only != 0 && (s8)(s32)r->only - 1 != (func_001ADEF0(2) & 3)) {
            ok = 0;
        }
        if (model == r->model && ok) {
            D_003614F0[i].flags |= 1;
            D_003614F0[i].unk38[0] = x;
            D_003614F0[i].unk38[1] = y;
            D_003614F0[i].unk38[2] = z;
            D_003614F0[i].state = 0;
            D_003614F0[i].unk28 = 0;
            if (D_003614F0[i].model == 100) {
                if (D_00306590.unk1A != 1 && D_003614F0[i].mark != 0) {
                    register_unique_room_entity_kind_and_id_in_first_free_slot(1, i);
                }
            } else if (D_003614F0[i].mark != 0) {
                register_unique_room_entity_kind_and_id_in_first_free_slot(1, i);
            }
            break;
        }
    }
    return 0;
}

#pragma pop

#pragma push

#pragma optimization_level 4

/* Where an unplaced NPC of a model will be: its scenario, position and heading. */
s32 set_inactive_auxiliary_descriptor_room_position_and_heading(s32 model, s8 scenario, f32 *pos, u16 heading) {
    u8 i;

    for (i = 0; i < 0x40; i++) {
        if (model == D_003614F0[i].model && !(D_003614F0[i].flags & 1)) {
            D_003614F1[i].v = scenario;
            *(Vec3 *)D_003614F8[i].v = *(Vec3 *)pos;
            D_00361504[i].v = heading;
            D_0036150E[i].v = 0;
            D_00361518[i].v = 0;
            break;
        }
    }
    return 0;
}

#pragma pop

/* The NPC of a model is no longer placed. */
s32 Npc_UnplaceModel(u32 model) {
    u8 i;

    for (i = 0; i < 0x40; i++) {
        if (model == D_003614F0[i].model) {
            D_003614F0[i].flags &= ~1;
            break;
        }
    }
    return 0;
}

/* NPC slot's model (and its held item's). */
void compact_resource_heap_around_two_parameterized_load_calls_candidate(u8 slot, u8 model, u8 a, u8 b) {
    flCompact();
    func_001D50F0(slot, model, a);
    send_room_member_op(slot, model, a, b);
    flCompact();
}

/* Steps NPC n's conversation turn b: waits for a speaker as its model (Talk_FindTalker) and the
   length of its line (0xDBC), asks to talk (0xDA8), holds while Talk_IsSpeaker says so, then
   waits again. */
void tick_actor_related_record_retry_sequence_candidate(Npc *n, NpcCycle *b) {
    void *m;

    switch (b->state) {
    case 0:
        b->timer = 0;
        m = Talk_FindTalker(1, n->unkBB4, 3);
        if (m != NULL) {
            b->timer = FIELD(m, s16, VER(0xDBC, 0xDCC)) / 2 + VER(0x10, 0x1E);
            b->state = 1;
        } else if (b->wait == 0) {
            if (n->visible != 0) {
                FIELD(n, u8, VER(0xDA8, 0xDAC)) = 1;
            }
            b->wait = 8;
        } else {
            b->wait--;
        }
        break;
    case 1:
        if (b->timer == 0) {
            b->timer = 0;
            b->state = 0;
            m = Talk_FindTalker(1, n->unkBB4, 3);
            if (m != NULL) {
                b->timer = FIELD(m, s16, VER(0xDBC, 0xDCC)) + VER(0x10, 0x1E);
                b->state = 2;
            }
        } else {
            b->timer--;
        }
        break;
    case 2:
        b->state = 3;
        FIELD(n, u8, VER(0xDA8, 0xDAC)) = 1;
        break;
    case 3:
        b->timer--;
        if (Talk_IsSpeaker(1, n->unkBB4) == 0) {
            b->state = 4;
        }
        break;
    case 4:
        if (--b->timer < 0) {
            b->state = 0;
            b->timer = 0;
            b->wait = 8;
        }
        break;
    }
}

/* An NPC's life: 2 dead (0xBA0 & 0x20), 1 dying once its action is 3 or later, else 0. */
s32 Npc_GetLifeState(Npc *n) {
    s32 f = n->unkBA0;

    if (f & 0x20) {
        return 2;
    }
    if (f & 0x200) {
        return n->act[0] >= 3;
    }
    return 0;
}

/* Whether the NPC is within 170 of spot i. */
s32 Npc_IsNearSpot(Npc *n, s32 i) {
    NpcSpots t = D_006FB650;

    return 170.0f > Char_GetDistance(n, &t.p[i].x);
}

/* The NPC's state becomes s (0xFCF), its steps from the start. */
void Npc_SetState(Npc *n, s8 s) {
    n->unkFD0[3] = 0;
    n->unkFD0[2] = 0;
    n->unkFD0[1] = 0;
    n->unkFD0[0] = 0;
    n->unkFCF = s;
}

/* Whether player p will do: 2 not (gone, hidden or down: 0xBA0 & 0x1E0), 1 the NPC is held
   (0xBA0 & 0x80000), 0 yes. */
static s32 classify_actor_command_target_active_and_saved_link_policy_candidate(Npc *n, DrawObjFull *p);

static s32 classify_actor_command_target_active_and_saved_link_policy_candidate(Npc *n, DrawObjFull *p) {
    if (p->active && p->visible) {
        if (n->unkBA0 & 0x80000) {
            return 1;
        }
        return (p->unkBA0 & 0x1E0) ? 2 : 0;
    }
    return 2;
}

/* Finds what the NPC looks for (0xFCD's way, 0xFF6) into 0x1024: 0 the player numbered, 1 the
   character, 2 the NPC of that model, 3 the thing of that kind, 4/5 the nearest/farthest player
   in its room (within 0xFD8), 6/7 NPCs and 8/9 things the same way, 10 its target. */
void func_005F3C90(Npc *n) {
    DrawObjFull *best = NULL;
    s32 i;
    DrawObjFull *p;
    f32 d;
    f32 bd;
    s32 r;

    switch (n->unkFCD) {
    case 0:
        for (i = 0, p = D_00476DD0; i < 8; i++, p++) {
            if (p->active && p->unk1E2 == n->unk1E2 && p->kind == n->unkFF6) {
                best = p;
                break;
            }
        }
        break;
    case 1: {
        DrawObjFull *q;
        s32 j;

        for (j = 0, q = D_00476DD0; j < 8; j++, q++) {
            if (q->active && q->unk1E2 == n->unk1E2 && q->unkB98 == n->unkFF6) {
                best = q;
                break;
            }
        }
        break;
    }
    case 2:
        for (p = (DrawObjFull *)D_0023BE04; p != NULL; p = p->next) {
            if (p->active && p->unkBB4 == n->unkFF6) {
                best = p;
                break;
            }
        }
        break;
    case 3:
        for (p = D_0023BDF4; p != NULL; p = p->next) {
            if (p->active && p->kind == n->unkFF6) {
                best = p;
                break;
            }
        }
        break;
    case 4: {
        DrawObjFull *q;
        s32 j;

        bd = n->unkFD8;
        for (q = D_00476DD0, j = 0; j < 8; j++, q++) {
            if (q->active && q->unk1E2 == n->unk1E2) {
                r = classify_actor_command_target_active_and_saved_link_policy_candidate(n, q);
                if (r == 0) {
                    d = Char_GetDistance(n, q->unk38);
                    if (!(bd <= d)) {
                        bd = d;
                        best = q;
                    }
                } else if (r == 1) {
                    best = &D_00476DD0[(u16)n->unkC66];
                }
            }
        }
        break;
    }
    case 5: {
        DrawObjFull *q;
        s32 j;

        bd = n->unkFD8;
        for (q = D_00476DD0, j = 0; j < 8; j++, q++) {
            if (q->active && q->unk1E2 == n->unk1E2) {
                d = Char_GetDistance(n, q->unk38);
                if (bd < d) {
                    bd = d;
                    best = q;
                }
            }
        }
        break;
    }
    case 8:
        bd = 10000;
        for (p = D_0023BDF4; p != NULL; p = p->next) {
            if (p->active) {
                d = Char_GetDistance(n, p->unk38);
                if (!(bd <= d)) {
                    bd = d;
                    best = p;
                }
            }
        }
        break;
    case 9:
        bd = 0.0f;
        for (p = D_0023BDF4; p != NULL; p = p->next) {
            if (p->active) {
                d = Char_GetDistance(n, p->unk38);
                if (!(bd <= d)) {
                    bd = d;
                    best = p;
                }
            }
        }
        break;
    case 6:
        bd = 10000;
        for (p = (DrawObjFull *)D_0023BE04; p != NULL; p = p->next) {
            if (p->active) {
                d = Char_GetDistance(n, p->unk38);
                if (!(bd <= d)) {
                    bd = d;
                    best = p;
                }
            }
        }
        break;
    case 7:
        bd = 0.0f;
        for (p = (DrawObjFull *)D_0023BE04; p != NULL; p = p->next) {
            if (p->active) {
                d = Char_GetDistance(n, p->unk38);
                if (!(bd <= d)) {
                    bd = d;
                    best = p;
                }
            }
        }
        break;
    case 10:
        best = (DrawObjFull *)n->unk24;
        break;
    }
    n->unk1024 = best;
}

/* Queues a pack_actor_transition_selector_message_and_update_local_record_mirror_candidate request (0x1138, 0x1139). */
void queue_actor_control_publication_mode_candidate(Npc *n, u8 kind) {
    n->unk1138 = 1;
    n->unk1139 = kind;
}

/* Whether it has a player to follow: online only for its owner (test_registry_entity_owned_by_current_local_actor), it looks
   (func_005F3C90) every 8 frames and takes the one found. */
s32 refresh_script_target_from_625230_with_eight_tick_change_cooldown_candidate(Npc *n) {
    s32 p;

    if (test_registry_entity_owned_by_current_local_actor(1, n->slot)) {
        if (n->unkFCA == 0) {
            n->unkFCD = 4;
            func_005F3C90(n);
            if (n->unk1024 == NULL) {
                p = 0;
                NPC_WAKE(n);
            } else {
                p = n->unk1024->kind + 1;
            }
            if (p != n->unk1020) {
                n->unk1020 = p;
                queue_actor_control_publication_mode_candidate(n, 3);
                n->unkFCA = 8;
            }
            if (p == 0) {
                return 0;
            }
        } else {
            n->unkFCA--;
            return 0;
        }
    } else if (n->unk1020 == 0) {
        NPC_WAKE(n);
        return 0;
    }
    return 1;
}

/* The player it follows (0x1020, 1-based; 0 none): while held (0xBA0 & 0x80000) the one holding
   it (0xC66), else it lets go of one that's down (0xBA0 & 0x1E0) unless refresh_script_target_from_625230_with_eight_tick_change_cooldown_candidate says. */
u8 Npc_GetFollowedPlayer(Npc *n) {
    u8 i;

    if (n->unkBA0 & 0x80000) {
        s32 v = (u16)n->unkC66 + 1;

        if (n->unk1020 == v) {
            return n->unk1020;
        }
        n->unk1020 = v;
    } else {
        i = n->unk1020 & 0xFF;
        if (n->unk1020 == 0) {
            if (!refresh_script_target_from_625230_with_eight_tick_change_cooldown_candidate(n)) {
                NPC_WAKE(n);
                n->unk1020 = 0;
            }
        } else if ((D_00476DD0[i - 1].unkBA0 & 0x1E0) && !refresh_script_target_from_625230_with_eight_tick_change_cooldown_candidate(n)) {
            NPC_WAKE(n);
            n->unk1020 = 0;
        }
    }
    return n->unk1020;
}

/* Lets go of its player once they're in different rooms; always 1. */
s32 clear_script_roster_selector_on_room_mismatch_and_return_one_candidate(Npc *n) {
    DrawObjFull *p = &D_00476DD0[n->unk1020 - 1];

    if (n->unk1E2 != p->unk1E2) {
        NPC_WAKE(n);
        n->unk1020 = 0;
    }
    return 1;
}

/* Always 1 (a byte tested against 0x20000000). */
s32 test_unsigned_target_byte_54f_against_unreachable_mask_and_return_one(Npc *n, DrawObjFull *p) {
    return !(p->unk54F & 0x20000000);
}

/* Stops following (telling the others if it's ours) and isn't held any more. */
void Npc_StopFollowing(Npc *n) {
    if (test_registry_entity_owned_by_current_local_actor(1, n->slot)) {
        pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(n, 3);
    }
#ifdef VERSION_F2
    FIELD(n, u8, 0x103E) = 0;
    n->unkBA0 &= ~0x8000000;
#else
    n->unk1020 = 0;
    n->unkBA0 &= ~0x80000;
#endif
}

/* Walking up to player p: aims at where they stand (or, past a wall or with the 0x78th part
   flag, Nav_NextPoint's way round), and stops within 100 or blocked. */
void Npc_WalkToPlayer(Npc *n, DrawObjFull *p) {
    s32 hit;

    switch ((u8)n->unkFD0[3]) {
    case 0:
        *(Vec3 *)n->unkFDC = *(Vec3 *)p->unk38;
        if (Coll_IsBlockedOnGrid0(n->unk38, n->unkFDC, 0x4FFFF, 0, &hit) != 1 && !(n->unkF4[0x16C - 0xF4] & 1)) {
            break;
        }
        n->unkFD0[3] = 1;
        Nav_NextPoint(n->unkFDC, n->unkFDC, n->unk38);
    case 1:
        if (Coll_IsBlockedOnGrid0(n->unk38, n->unkFDC, 0x4FFFF, 0, &hit) == 1 || (n->unkF4[0x16C - 0xF4] & 1)) {
            n->unkFD0[3] = 0;
        }
        if (Char_GetDistance(n, n->unkFDC) < 100.0f) {
            n->unkFD0[3] = 0;
        }
        break;
    }
}

/* Walking to `to`: as Npc_WalkToPlayer, stopping within 50. */
void Npc_WalkTo(Npc *n, f32 *to) {
    s32 hit;

    switch ((u8)n->unkFD0[3]) {
    case 0:
        *(Vec3 *)n->unkFDC = *(Vec3 *)to;
        if (Coll_IsBlockedOnGrid0(n->unk38, to, 0x4FFFF, 0, &hit) != 1 && !(n->unkF4[0x16C - 0xF4] & 1)) {
            break;
        }
        n->unkFD0[3] = 1;
        Nav_NextPoint(n->unkFDC, to, n->unk38);
    case 1:
        if (Coll_IsBlockedOnGrid0(n->unk38, n->unkFDC, 0x4FFFF, 0, &hit) == 1 || (n->unkF4[0x16C - 0xF4] & 1)) {
            n->unkFD0[3] = 0;
        }
        if (Char_GetDistance(n, n->unkFDC) < 50.0f) {
            n->unkFD0[3] = 0;
        }
        break;
    }
}

/* Following its player (0x1020): stays put near (100), walks up (Npc_WalkToPlayer) further away,
   and gives up past 300. */
void Npc_FollowPlayer(Npc *n) {
    DrawObjFull *p;
    f32 d;

    n->unkFD8 = 300.0f;
    if (Npc_GetFollowedPlayer(n)) {
        p = &D_00476DD0[n->unk1020 - 1];
        if (clear_script_roster_selector_on_room_mismatch_and_return_one_candidate(n) && test_unsigned_target_byte_54f_against_unreachable_mask_and_return_one(n, p)) {
            d = Char_GetDistance(n, p->unk38);
            if (d > 300.0f) {
                Npc_StopFollowing(n);
                NPC_WAKE(n);
            } else if (!(p->unkBA0 & 0x10000) || !admit_script_target_portal_or_stage_transition_points_candidate(n)) {
                if (d > 100.0f) {
                    NPC_MODE(n, 1);
                    Npc_WalkToPlayer(n, p);
                    return;
                }
                NPC_WAKE(n);
            }
        }
    }
}

/* An NPC's scripted job (0x1150): each step calls advance_actor_phase_1150_and_clear_fd0_fd2_fd3 once it's done. */
void tick_actor_sixteen_phase_fixed_position_command_script_candidate(Npc *n) {
    switch (n->unk1150) {
    case 0:
        Npc_FollowPlayer(n);
        if (Npc_IsNearSpot(n, 0)) {
            advance_actor_phase_1150_and_clear_fd0_fd2_fd3(n);
            return;
        }
        break;
    case 1:
        Npc_FollowPlayer(n);
        if (test_script_position_or_global_flag8_without_flag20000_candidate(n)) {
            advance_actor_phase_1150_and_clear_fd0_fd2_fd3(n);
        }
        break;
    case 2:
        steer_actor_toward_indexed_fixed_script_position_candidate(n, 0);
        if (test_script_position_below_100_or_global_bit8_clear_candidate(n)) {
            advance_actor_phase_1150_and_clear_fd0_fd2_fd3(n);
        } else if (test_actor_within_20_of_script_position_1124_candidate(n, 0)) {
            advance_actor_phase_1150_and_clear_fd0_fd2_fd3(n);
        }
        break;
    case 3:
        start_fcc_script_motion_and_idle_when_finished_candidate(n, 0);
        if (test_script_position_below_100_or_global_bit8_clear_candidate(n)) {
            advance_actor_phase_1150_and_clear_fd0_fd2_fd3(n);
        } else if (test_actor_signed_fcc_equals_zero(n)) {
            advance_actor_phase_1150_and_clear_fd0_fd2_fd3(n);
        }
        break;
    case 4:
        NPC_WAKE(n);
        if (test_script_position_or_global_flag20000_candidate(n)) {
            advance_actor_phase_1150_and_clear_fd0_fd2_fd3(n);
        }
        break;
    case 5:
        tail_follow_script_roster_target_6bcba0(n);
        if (complete_script_phase_near_fixed_position_or_publish_when_bit8_clear_candidate(n)) {
            advance_actor_phase_1150_and_clear_fd0_fd2_fd3(n);
        }
        break;
    case 6:
        steer_actor_toward_indexed_fixed_script_position_candidate(n, 1);
        if (!(D_0048AFB0[5][0] & 8)) {
            pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(n, 1);
            advance_actor_phase_1150_and_clear_fd0_fd2_fd3(n);
        } else if (test_actor_within_20_of_script_position_1124_candidate(n, 1)) {
            advance_actor_phase_1150_and_clear_fd0_fd2_fd3(n);
        }
        break;
    case 7:
        start_fcc_script_motion_and_idle_when_finished_candidate(n, 1);
        if (!(D_0048AFB0[5][0] & 8)) {
            pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(n, 1);
            advance_actor_phase_1150_and_clear_fd0_fd2_fd3(n);
        } else if (test_actor_signed_fcc_equals_zero(n)) {
            EvFlag_PutAsOurs(0x3E, 1);
            advance_actor_phase_1150_and_clear_fd0_fd2_fd3(n);
        }
        break;
    case 8:
        NPC_WAKE(n);
        if (!(D_0048AFB0[5][0] & 8)) {
            advance_actor_phase_1150_and_clear_fd0_fd2_fd3(n);
        }
        break;
    case 9:
        Npc_FollowPlayer(n);
        if (Npc_IsNearSpot(n, 1)) {
            advance_actor_phase_1150_and_clear_fd0_fd2_fd3(n);
        }
        break;
    case 10:
        steer_actor_toward_indexed_fixed_script_position_candidate(n, 2);
        if (D_0048AD90[0] & 0x2000) {
            advance_actor_phase_1150_and_clear_fd0_fd2_fd3(n);
        } else if (test_actor_within_20_of_script_position_1124_candidate(n, 2)) {
            advance_actor_phase_1150_and_clear_fd0_fd2_fd3(n);
        }
        break;
    case 11:
        start_fcc_script_motion_and_idle_when_finished_candidate(n, 2);
        if (D_0048AD90[0] & 0x2000) {
            advance_actor_phase_1150_and_clear_fd0_fd2_fd3(n);
        } else if (test_actor_signed_fcc_equals_zero(n)) {
            advance_actor_phase_1150_and_clear_fd0_fd2_fd3(n);
        }
        break;
    case 12:
        NPC_WAKE(n);
        if (D_0048AD90[0] & 0x2000) {
            advance_actor_phase_1150_and_clear_fd0_fd2_fd3(n);
        }
        break;
    case 13:
        Npc_FollowPlayer(n);
        if (Npc_IsNearSpot(n, 2)) {
            advance_actor_phase_1150_and_clear_fd0_fd2_fd3(n);
        }
        break;
    case 14:
        NPC_WAKE(n);
        if (test_active_roster_record_id_one_in_same_room_without_ba0_1f0_candidate(n)) {
            EvFlag_PutAsOurs(0x35, 1);
            n->unk544 = 0;
            Npc_SetState(n, 4);
            advance_actor_phase_1150_and_clear_fd0_fd2_fd3(n);
        }
        break;
    case 15:
        NPC_WAKE(n);
        break;
    }
}

/* Empty (a debug hook). */
void actor_command_post_update_original_noop(Npc *n) {
}

/* Every 30 (2-frame) ticks, in its kind's slot: the NPC's idle pack_actor_transition_selector_message_and_update_local_record_mirror_candidate requests (3 in the
   slot 15 later; 5 when 0xBA0 has 0x80000, else 7 in action 1 and 0 in most of action 2). */
void schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(Npc *n) {
    s32 f = D_0048BF93[0] >> 1;
    u8 k = n->kind;
    s32 t = f % 30;

    if (t == k + 15) {
        pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(n, 3);
        return;
    }
    if (t == k) {
#ifdef VERSION_F2
        if (n->unkBA0 & 0x8000000) {
#else
        if (n->unkBA0 & 0x80000) {
#endif
            pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(n, 5);
        } else {
            switch (n->act[0]) {
            case 1:
                switch (n->act[1]) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                case 8:
                case 9:
                case 10:
                case 11:
#ifndef VERSION_F2
                case 12:
                case 13:
                case 14:
#endif
                    pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(n, 7);
                    break;
                }
                break;
            case 2:
                switch (n->act[1]) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                case 10:
                    pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(n, 0);
                    break;
                }
                break;
            }
        }
    }
}

/* Plays the NPC's queued pack_actor_transition_selector_message_and_update_local_record_mirror_candidate request (0x1139), once. */
void flush_queued_actor_control_publication_candidate(Npc *n) {
    if (n->unk1138) {
        n->unk1138 = 0;
        pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(n, n->unk1139);
    }
}

void dispatch_actor_eight_command_states_and_run_common_post_steps_candidate(Npc *n) {
    switch (n->unkFCF) {
    case 0:
        initialize_actor_command_state_one_and_mark_slot_record_candidate(n);
        break;
    case 1:
        admit_and_publish_actor_command_state_two_then_route_motion_candidate(n);
        break;
    case 2:
        classify_actor_command_admission_or_tick_6bc590_candidate(n);
        break;
    case 3:
        tail_enter_actor_command_625670_candidate(n);
        break;
    case 5:
        set_actor_selector_32_ff_and_tail_enter_command_625930_candidate(n);
        break;
    case 6:
        tail_enter_actor_command_625c50_candidate(n);
        break;
    case 7:
        tail_route_actor_motion_from_field_10a4_candidate(n);
        break;
    case 4:
        actor_command_state_four_noop(n);
        break;
    }
    service_actor_resource_and_pose_helpers_without_action_dispatch_candidate(n);
    flush_queued_actor_control_publication_candidate(n);
    schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(n);
    actor_command_post_update_original_noop(n);
}

/* State 0: its record marked, everything reset, then state 1 (shown unless it is gone). */
void initialize_actor_command_state_one_and_mark_slot_record_candidate(Npc *n) {
    NpcRecord *r = &D_003614F0[n->slot];

    r->flags2 |= 1;
    n->unkFD0[3] = 0;
    n->unkFD0[2] = 0;
    n->unkFD0[1] = 0;
    n->unkFD0[0] = 0;
    n->act[0] = 0;
    n->act[1] = 0;
    n->act[2] = 0;
    n->act[3] = 0;
    n->unkFB8[0] = 0;
    n->unkFB7 = 0;
    n->unkFCF = 1;
    if (!(n->unkBA0 & VER(0x80000, 0x8000000))) {
        if (n->unkFB7 != 0) {
            n->act[0] = 0;
            n->act[1] = 0;
            n->act[2] = 0;
            n->act[3] = 0;
            n->unkFB8[0] = 0;
        }
        n->unkFB7 = 0;
        n->visible = 1;
    }
    n->unk1150 = 0;
}

/* State 1: on to state 2 (in the network modes once test_registry_entity_owned_by_current_local_actor allows it). */
void admit_and_publish_actor_command_state_two_then_route_motion_candidate(Npc *n) {
    if (is_session_submode_1_or_2() == 1) {
        if (test_registry_entity_owned_by_current_local_actor(1, n->slot)) {
            n->unkFD0[3] = 0;
            n->unkFD0[2] = 0;
            n->unkFD0[1] = 0;
            n->unkFD0[0] = 0;
            n->act[3] = 0;
            n->act[2] = 0;
            n->act[1] = 0;
            n->act[0] = 0;
            n->unkFCF = 2;
            n->visible = 1;
            pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(n, 0);
        }
    } else {
        n->unkFD0[3] = 0;
        n->unkFD0[2] = 0;
        n->unkFD0[1] = 0;
        n->unkFD0[0] = 0;
        n->act[3] = 0;
        n->act[2] = 0;
        n->act[1] = 0;
        n->act[0] = 0;
        n->unkFCF = 2;
        n->visible = 1;
    }
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

void set_actor_selector_32_ff_and_tail_enter_command_625930_candidate(Npc *n) {
    FIELD(n, u8, 0x32) = 0xFF;
    tick_actor_saved_transform_restore_sequence_candidate(n);
}

void tail_enter_actor_command_625c50_candidate(Npc *n) {
    tick_actor_route_endpoint_and_room_transfer_sequence_candidate(n);
}

void tail_enter_actor_command_625670_candidate(Npc *n) {
    poll_actor_command_transition_and_route_primary_state_candidate(n);
}

void tail_route_actor_motion_from_field_10a4_candidate(Npc *n) {
    tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10A4));
}

void actor_command_state_four_noop(Npc *n) {
}

/* State 2: alive (Npc_GetLifeState 0), or on to state 3 (1) or 4 (dead). */
void classify_actor_command_admission_or_tick_6bc590_candidate(Npc *n) {
    s32 r = Npc_GetLifeState(n);

    if (r == 0) {
        tick_actor_sixteen_phase_fixed_position_command_script_candidate(n);
        tick_actor_related_record_retry_sequence_candidate(n, (NpcCycle *)((u8 *)n + 0x10A4));
        return;
    }
    if (r == 1) {
        n->unkFCF = 3;
    } else {
        n->unkFCF = 4;
        n->unk544 = 0;
        publish_zero_actor_transition_payload_candidate(n->slot);
    }
    pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(n, 0);
}

/* The NPC with model id (0xBB4), or NULL. */
Npc *func_00651300(s32 id) {
    Npc *n;

    for (n = D_0023BE04; n != NULL; n = n->next) {
        if (n->active && n->unkBB4 == id) {
            return n;
        }
    }
    return NULL;
}

/* Where the direction ang lies from o's heading: 3 within w either side, 1 behind-left (from
   0xA000), 2 right (below 0x6000), 0x15 straight behind. */
s32 classify_explicit_target_yaw_against_actor_into_four_action_codes_candidate(DrawObjFull *o, s16 ang, s16 w) {
    u16 d = ang - o->unk92;

    if (d >= (u16)-w || d < (u16)w) {
        return 3;
    }
    if (d >= 0xA000) {
        return 1;
    }
    if (d < 0x6000) {
        return 2;
    }
    return 0x15;
}

/* Queues message 1 for id with the bytes 1, 1, b, c for our player. */
void publish_actor_transition_pair_payload_candidate(u8 id, s32 b, s32 c) {
    u8 m[4];

    m[2] = b;
    m[3] = c;
    m[0] = 1;
    m[1] = 1;
    enqueue_four_byte_entity_payload_for_matching_registry_owner(1, id, m, D_0048BF60.unk1D);
}
