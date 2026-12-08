#include "common.h"
#include "ver.h"
#include "actorf2.h"
#include "gamedecl.h"

/* One of the 0x40 NPC records (0x78 bytes each) as File 2 lays it out. */
typedef struct NpcSlot {
    u8 pad00[3];
    u8 unk3; /* 0x03 */
    u16 model; /* 0x04 */
    u8 pad06;
    u8 flags; /* 0x07 */
    u8 pad08[0x78 - 0x08];
} NpcSlot;

/* A room object as File 2 lays it out. */
typedef struct RoomObjF2 {
    u8 pad00[3];
    u8 unk3; /* 0x03 */
    u8 type; /* 0x04 */
    u8 pad05;
    u8 index; /* 0x06 */
    u8 pad07[0x14 - 0x07];
    u16 unk14; /* 0x14 */
    u8 pad16[0x20 - 0x16];
    u32 flags; /* 0x20 */
    u8 pad24[0x2C - 0x24];
    void *thing; /* 0x2C */
} RoomObjF2;

/* The thing a room object makes. */
typedef struct RoomThingF2 {
    u8 pad00;
    s8 visible; /* 0x01 */
    u8 pad02[0x1C0 - 0x02];
    f32 mat[16]; /* 0x1C0 */
    u8 pad200[0x21E - 0x200];
    s16 rotY; /* 0x21E */
    u8 pad220[0x23C - 0x220];
    u32 flags; /* 0x23C */
    u8 unk240; /* 0x240 */
    u8 pad241;
    s16 model; /* 0x242 */
} RoomThingF2;

/* The map screen state. */
typedef struct ScreenState {
    u8 pad0[4];
    u8 open; /* 0x04 */
} ScreenState;

extern NpcSlot D_003614F0[];
extern ScreenState D_00720BE0[];
extern u8 D_00720BE4[];
extern u8 D_00723F94[];
extern u32 D_47C8EC[];
extern u8 D_47C9BA[];
extern u8 D_475080[];
extern u8 D_00476DD0[];
extern u8 *D_24B22C;
extern ActorFlagsF2 *D_24AFBC;

u16 func_001ADEF0(s32 n);
void initialize_actor_6d_action_wait_timers_and_random_phase_candidate(ActorF2 *a);
RoomThingF2 *func_00688EF0(s32 a, u8 type, u8 index);
s32 resolve_resource_byte_id_table32(u8 id);
void bind_model_slot_to_external_pose_and_copy_current_pose(u8 k, void *m);
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
void func_00688950(RoomObjF2 *r);
void clear_actor_action_latches_and_send_compact_sequenced_event_candidate(u8 *a, s32 x, u8 y);
void clear_scene_text_counter_and_first_byte_candidate(void);
void request_bank_zero_sound_event_one_candidate(void);
void disable_shared_ui_render_callback_when_registered_flag_one_candidate(void);
void set_item_message_cache_control_word_when_allocated_candidate(s32 x);
void reset_ui_aux_flags_and_callback(void);
s32 func_006B6A80(void);
void Zone_CheckFloorSwitches(void *a);
void dispatch_current_resource_use_by_actor_class_locality_and_eligibility_candidate(void *a);
void func_00639F40(void *a);
void Char_UpdateHeadLook(void *a, u8 mode);
void Char_UpdateFace(void *a);

/* The NPC of a model is no longer placed (File 2 skips records that are in use). */
s32 Npc_UnplaceModel(u32 model) {
    u8 i;

    for (i = 0; i < 0x40; i++) {
        if (model == D_003614F0[i].model) {
            if (D_003614F0[i].unk3 == 0) {
                D_003614F0[i].flags &= 0xFE;
                break;
            }
        }
    }
    return 0;
}

/* Switches the actor to action 1, remembering the previous action and step, and picks its step at random (0 or 1 from a step-2 start, 0 to 2 otherwise). */
void choose_actor_6d_random_primary_one_substate_candidate(ActorF2 *a) {
    a->unkBFC = a->act[0];
    a->unkBFD = a->act[1];
    a->act[0] = 1;
    a->act[2] = 0;
    a->act[3] = 0;
    if (a->act[0] == 1 && a->act[1] == 2) {
        a->act[1] = func_001ADEF0(1) & 1;
    } else {
        a->act[1] = func_001ADEF0(1) % 3;
    }
    initialize_actor_6d_action_wait_timers_and_random_phase_candidate(a);
    a->unkC54 = 7;
}

/* Makes room object r's thing, turned and set up. */
RoomThingF2 *RoomObj_MakeThing(RoomObjF2 *r) {
    RoomThingF2 *o;
    u8 k;

    if (r->flags & 4) {
        return NULL;
    }
    o = func_00688EF0(0, r->type, r->index);
    if (o == NULL) {
        return NULL;
    }
    r->thing = o;
    o->rotY = r->unk14 << 14;
    o->flags = r->flags;
    o->unk240 = r->unk3;
    if ((o->flags & 8) && o->model != 0xFF) {
        o->visible = 0;
        k = resolve_resource_byte_id_table32(o->model);
        D_475080[k] = 1;
        if (k != 0xFF) {
            bind_model_slot_to_external_pose_and_copy_current_pose(k, o->mat);
        }
    }
    func_00340310(0, o->rotY, 0, o->mat);
    func_00688950(r);
    return o;
}

/* Closes the map screen. */
void func_006AE930(void) {
    ScreenState *m = D_00720BE0;
    s32 k = *(u8 *)0x4912BD;

    *(u32 *)((u8 *)D_47C8EC + k * 0x1100) &= 0xBFFFFFFF;
    switch (D_00720BE4[0]) {
    case 0:
        return;
    case 1:
        if (D_24B22C[0x310D] != 0) {
            clear_actor_action_latches_and_send_compact_sequenced_event_candidate(D_00476DD0 + k * 0x1100, 2, D_47C9BA[k * 0x1100]);
        }
        D_00723F94[0] = 0;
        clear_scene_text_counter_and_first_byte_candidate();
        request_bank_zero_sound_event_one_candidate();
        *(u8 *)0x491350 = 0;
        break;
    case 2:
        if (func_006B6A80() == 0) {
            request_bank_zero_sound_event_one_candidate();
        }
        break;
    }
    m->open = 0;
    disable_shared_ui_render_callback_when_registered_flag_one_candidate();
    *(u8 *)0x4912BE = 0;
    set_item_message_cache_control_word_when_allocated_candidate(0);
    reset_ui_aux_flags_and_callback();
}

/* Runs the per-frame update of every active actor in the list that is in the local player's room. */
void func_00651660(void) {
    ActorFlagsF2 *n = D_24AFBC;

    while (n != NULL) {
        if (n->active == 0) {
            continue;
        }
        if (n->unk1E2 != ((ActorFlagsF2 *)(D_00476DD0 + *(u8 *)0x4912BD * 0x1100))->unk1E2) {
            n = n->next;
            continue;
        }
        Zone_CheckFloorSwitches(n);
        n->unkBBC &= ~0x80;
        if (n->unkBB8 & 0x80000000) {
            dispatch_current_resource_use_by_actor_class_locality_and_eligibility_candidate(n);
        }
        func_00639F40(n);
        Char_UpdateHeadLook(n, 6);
        n->unkFBB = 0;
        Char_UpdateFace(n);
        n = n->next;
    }
}
