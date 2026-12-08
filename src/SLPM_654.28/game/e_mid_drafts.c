/* GAME.BIN (File 1): drafts that behave like the original but do not rebuild its bytes yet; each is guarded by NON_MATCHING and says how far off it is. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "effect.h"
#include "game.h"
#include "item.h"
#include "options.h"

typedef struct {
    u8 pad0[4];
    u32 count;
    u8 pad8[0x98 - 8];
} ChannelBlock;

typedef struct {
    u8 pad0[0x808];
    ChannelBlock *blocks;
    u8 pad80C[0x1024 - 0x80C];
    s16 map[1];
} ChannelBank;

typedef struct {
    u8 pad0[0x18];
    ChannelBank *bank;
} ChannelModel;

typedef struct {
    u8 pad0[1];
    u8 unk1;
    u16 unk2;
    u8 pad4[0x50 - 4];
    f32 channel[1];
} ChannelPart;

/* The members of an actor's motion state that object.h does not name yet. */
typedef struct {
    u8 pad0[0x20C];
    f32 unk20C;
    u8 pad210;
    s8 unk211;
} MotionView;

/* The members of an actor's variant state that object.h does not name yet. */
typedef struct {
    u8 pad0[VER(0xBD4, 0xBEC)];
    f32 unkBD4;
    u8 padBD8[VER(0xD0C, 0xD28) - VER(0xBD8, 0xBF0)];
    u8 unkD0C;
    u8 unkD0D;
} VariantView;

/* A scene actor's record: its slot in the roster table and the actor behind it. */
typedef struct {
    s8 active;
    s8 index;
    s8 reused;
    s8 owner;
    DrawObjFull *obj;
} SceneActorSlot;

/* The members of a scene actor that object.h does not name yet. */
typedef struct {
    u8 pad0[0xB38];
    s8 unkB38;
    u8 padB39[0xB3C - 0xB39];
    u8 work[0x50];
} SceneActorView;

/* The members of an actor's orientation state that object.h does not name yet. */
typedef struct {
    u8 pad0[VER(0xBA3, 0xBBB)];
    u8 mode;
    u8 padBA4[VER(0xD18, 0xD30) - VER(0xBA4, 0xBBC)];
    f32 quat[4];
} HeadingView;

extern u8 D_0048AEB0[];
extern u8 D_00476890[];
extern u8 D_00476888[];
extern u8 D_00476DD0[];
extern u16 D_003967D6[];
extern u16 D_0038968E[];
extern u16 D_00389690[];
extern u8 D_0035FFD0[];
extern u8 D_003600C0[];
extern f32 D_00239D30;
extern Vec3 D_006DBDA0;
extern f32 D_00239E18;
extern Vec3 D_006DE7B0;

void AdxDelete__Fv(void);
s32 animation_event_crosses_frame_candidate_00543460(DrawObjFull *o, u8 layer, f32 frame, f32 speed);
s8 Char_UseItem(DrawObjFull *o, u8 mode, u8 item, u8 other, u8 holder);
void clear_resident_text_queue_work_only(void);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 mask);
void configure_stream_channel_level_ramp(s32 stream, s32 a, s32 frames);
void finalize_room_loading_and_recreate_actor_resource_instances_candidate(void);
void flCompact(void);
void flQuatCnv(f32 *q, f32 *m);
void flSndAllStop(void);
void flvecApplyMat33_2(f32 *v, f32 *m);
f32 flvecCalcLength(const f32 *v);
void flvecRotY(f32 angle, f32 *v);
u16 func_001ADEF0(s32 n);
void func_00345480(void);
void func_0034B7D0(s32 a, s32 b, s32 c);
void func_006290E0(DrawObjFull *o, s32 act, s32 step);
void func_006ABBA0(void);
void func_006ABD70(u8 a, u8 b, s32 c, s32 d);
void func_3404F0(f32 *out, f32 *a, f32 *b);
void func_3405D0(f32 *out, f32 *v, f32 scale);
s16 func_346C50(f32 *from, f32 *to);
void hide_roster_and_teardown_room_resources_by_transition_flags_candidate(void);
s32 is_locally_controlled_actor(DrawObjFull *o);
ItemInfo *ItemSlot_GetInfo(u8 i);
void *memcpy(void *d, const void *s, u32 n);
void *memset(void *p, s32 c, u32 n);
void pause_ADXT_channel(s32 n);
void release_actor_model_resource_slot_candidate(s32 slot, DrawObjFull *obj);
void reload_current_scene_and_reinitialize_roster_actor_bindings_candidate(void);
void request_room_sound_variants_clear_pool(void);
void reset_model_slot_bindings_styles_and_sixteen_interaction_records_candidate(void);
void select_bank1_sound_by_health(s32 n);
void select_font6_reset_text_workspace(void);
void set_palette_entry_opaque(s32 i);
void set_scenario_primary_and_clear_three_subphases_and_timer_candidate(s8 state);
s32 shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
s32 start_float_overlay_fall(s16 frames, u32 color);
s32 start_float_overlay_rise(s16 frames, u32 color);
s32 test_float_overlay_status_equals_63(void);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);
void zero_scene_auxiliary_sixteen_record_pool(void);

#ifdef NON_MATCHING   /* 27 words (register allocation of the loop pointers); next: read the block count through a struct view */
/* Adds the delta to every scalar channel of the effect's parts and clamps each into 0..1. */
void add_delta_clamped_to_channels(Obj250L *e, f32 delta) {
    s32 i;
    u32 j;
    ChannelPart *part;
    ChannelBank *bank;
    s32 block;
    u8 *base = (u8 *)e->partIds;

    for (i = 0; i < e->nparts; i++) {
        part = *(ChannelPart **)(base + (i << 2) + 0x20);
        bank = ((ChannelModel *)e->unk1F4)->bank;
        block = *(s16 *)((u8 *)bank + (part->unk2 << 5) + part->unk1 * 2 + 0x1024);
        for (j = 0; j < bank->blocks[block].count; j++) {
            part->channel[j] += delta;
            if (part->channel[j] < 0.0f) {
                part->channel[j] = 0.0f;
            } else if (part->channel[j] > 1.0f) {
                part->channel[j] = 1.0f;
            }
        }
    }
}
#endif

#ifdef NON_MATCHING   /* 6 words (delay slot and one hoisted lui); next: try a nested if for the local-owner test */
/* Uses the held item when the use animation reaches its event frame, then ends the action early once the item stack is full or its use is done. */
void advance_item_use_phase_a(DrawObjFull *o, ItemSlot *it, s8 nextAct) {
    MotionView *v = (MotionView *)o;

    if (animation_event_crosses_frame_candidate_00543460(o, 1, v->unk20C, 1.0f) != 0) {
        switch (Char_UseItem(o, 0, it->index, o->unkC84[o->unkC83], 1)) {
        case 3:
            o->act[3] = 0xFF;
            break;
        }
    }
    tick_actor_animation_tracks_candidate(o, o->unkBA8);
    if (v->unk211 & 0x40) {
        if (it->unk24 == ItemSlot_GetInfo(it->index)->max || o->act[3] == 0xFF) {
            o->act[3] = 0xFF;
            o->act[2] = nextAct;
        } else if (o->kind == D_0048BF60.unk1D && !(o->ctrl.cur & 0x800)) {
            o->act[3] = 0xFF;
            o->act[2] = nextAct;
        }
    }
}
#endif

#ifdef NON_MATCHING   /* 20 words (compare chain and epilogue layout); next: try nested ifs on act[0] and act[1] */
/* Picks the motion variant byte (act[3]) for the actor's current action and step: random bits, a threshold on a float, or two packed nibbles. */
void seed_actor_variant(DrawObjFull *o) {
    VariantView *v = (VariantView *)o;

    if (o->act[0] == 1) {
        if (o->act[1] == 6) {
            o->act[3] = func_001ADEF0(1) & 1;
        } else {
            return;
        }
    } else if (o->act[0] == 2) {
        if (o->act[1] == 0) {
            if (v->unkBD4 < 100.0f) {
                o->act[3] = 0;
            } else if (v->unkBD4 < 200.0f) {
                o->act[3] = 1;
            } else {
                o->act[3] = 2;
            }
        } else if (o->act[1] == 1) {
            o->act[3] = ((v->unkD0C & 0xF) << 4) | (v->unkD0D & 0xF);
        }
    } else if (o->act[0] == 4) {
        if (o->act[1] == 3 || o->act[1] == 7) {
            o->act[3] = func_001ADEF0(1) & 7;
        }
    }
}
#endif

#ifdef NON_MATCHING   /* 4 words (the height stays in a float register in the original); next: try an array element address kept in a local */
/* Looks 60 units ahead along the actor's velocity and classifies the floor there: 2 for a special floor, 1 for a height change over 5 units, 0 for flat ground or no movement. */
s8 classify_floor_ahead(DrawObjFull *o) {
    u8 kind;
    f32 ahead[3];
    f32 dir[3];
    f32 len;
    f32 floorHeight;
    f32 diff;

    if ((len = flvecCalcLength(o->unkC0)) <= 0.0f) {
        return 0;
    }
    floorHeight = Coll_GetFloorHeight(o->unk38, &kind, 0xFF);
    func_3405D0(dir, o->unkC0, 60.0f / len);
    func_3404F0(ahead, dir, o->unk38);
    ahead[1] = Coll_GetFloorHeight(ahead, &kind, 0xFF);
    if (kind == 1 || o->unk174 == 1) {
        return 2;
    }
    diff = floorHeight - ahead[1];
    if (!(ahead[1] <= floorHeight)) {
        diff = ahead[1] - floorHeight;
    }
    return diff > 5.0f;
}
#endif

#ifdef NON_MATCHING   /* 2 words (the original keeps the argument move out of the branch delay slot); next: try a macro-like helper for the palette call */
/* Runs one step of the room-change transition between two scenario rooms: fades out, stops sound, tears down and reloads the room and its actors, then fades back in and returns to scenario state 2. */
void run_room_transition_step(void) {
    GameState *game = &D_0048BF60;

    switch (D_0048BF60.step) {
    case 0:
        clear_resident_text_queue_work_only();
        zero_scene_auxiliary_sixteen_record_pool();
        start_float_overlay_rise(0x20, 0xFF000000);
        game->step++;
        configure_stream_channel_level_ramp(0, 0, 10);
        configure_stream_channel_level_ramp(1, 0, 10);
    case 1:
        if (test_float_overlay_status_equals_63() != 0) {
            set_palette_entry_opaque(0);
            game->step++;
            D_00306590.unk10[2] = 1;
        }
        break;
    case 2:
        pause_ADXT_channel(0);
        pause_ADXT_channel(1);
        flSndAllStop();
        request_room_sound_variants_clear_pool();
        select_bank1_sound_by_health(0);
        hide_roster_and_teardown_room_resources_by_transition_flags_candidate();
        D_00306590.unk1A = D_00306590.unk20;
        D_00306590.unk1C = D_00306590.unk22;
        D_00306590.unk1E = D_0048AEB0[D_00306590.unk22];
        game->step++;
        break;
    case 3:
        func_006ABD70(D_00306590.unk1C, 0, 0, 1);
        reset_model_slot_bindings_styles_and_sixteen_interaction_records_candidate();
        reload_current_scene_and_reinitialize_roster_actor_bindings_candidate();
        game->step++;
        break;
    case 4:
        finalize_room_loading_and_recreate_actor_resource_instances_candidate();
        func_00345480();
        flCompact();
        game->step++;
        D_00306590.unk10[2] = 0;
        break;
    case 5:
        game->step++;
    case 6:
        game->step++;
        break;
    case 7:
        select_bank1_sound_by_health(1);
        start_float_overlay_fall(0x78, 0xFF000000);
        set_scenario_primary_and_clear_three_subphases_and_timer_candidate(2);
        D_00306590.unk18 = 0;
        AdxDelete__Fv();
        func_006ABBA0();
        select_font6_reset_text_workspace();
        break;
    }
}
#endif

#ifdef NON_MATCHING   /* 2 words (order of the two argument loads before the call); next: try the item record as a struct view */
/* Counts an acquisition for statistics: when the owner is not in the excluded states, the local machine reports the item taken from it and the item given to the actor. */
void report_item_transfer(DrawObjFull *o, s32 owner, s32 item) {
    s32 index;

    if (owner != 0) {
        index = (u8)owner;
        if (!(*(s32 *)(D_00476890 + index * 0x10E0) & 0x5E4)) {
            if (is_locally_controlled_actor(o) == 1) {
                D_00389690[0]++;
                func_0034B7D0(0xB, D_003967D6[(u8)item * 30], D_00476888[index * 0x10E0]);
            }
            if (is_locally_controlled_actor((DrawObjFull *)(D_00476DD0 + (index - 1) * 0x10E0)) == 1) {
                D_0038968E[0]++;
                func_0034B7D0(0xA, D_003967D6[(u8)item * 30], o->unkB98);
            }
        }
    } else if (is_locally_controlled_actor(o) == 1) {
        func_0034B7D0(0x20, D_003967D6[(u8)item * 30], 0);
    }
}
#endif

#ifdef NON_MATCHING   /* 41 words (the original loop is a bottom-tested for with a jump into the test); next: try the loop as do-while */
/* Fills a scene actor from the roster entry whose character matches (copying the whole actor but keeping its kind), or sets it up fresh when none does, and starts it in action 6; an entry taken over from a roster slot of owner 1 frees that slot's model. */
void configure_scene_actor(DrawObjFull *o, SceneActorSlot *slot, s8 owner) {
    SceneActorView *v = (SceneActorView *)o;
    s32 i;
    s32 found;
    u8 kind;
    u8 savedKind;
    s32 index;

    found = -1;
    kind = o->unkB98;
    for (i = 0; i < 8; i++) {
        if (D_0035FFD0[i + 0xF0] == kind) {
            slot->reused = 0;
            savedKind = o->kind;
            memcpy(o, D_00476DD0 + i * 0x10E0, 0x10E0);
            o->kind = savedKind;
            found = (s8)i;
            break;
        }
    }
    if (i >= 8) {
        slot->reused = 1;
    }
    o->active = 1;
    o->visible = 0;
    o->act[0] = 6;
    o->act[3] = 0;
    o->act[2] = 0;
    o->act[1] = 0;
    v->unkB38 = 0;
    o->unkBB4 = 0;
    o->unkB98 = kind;
    o->unk1E2 = D_00306590.unk1C;
    memset(v->work, 0, 0x50);
    slot->active = 0;
    slot->obj = o;
    slot->owner = owner;
    o->unk54D = owner;
    slot->index = found;
    index = (s8)found;
    if (index != -1 && slot->owner == 1) {
        slot->reused = 1;
        release_actor_model_resource_slot_candidate(index, (DrawObjFull *)(D_00476DD0 + index * 0x10E0));
        D_003600C0[index] = 0xFF;
    }
}
#endif

#ifdef NON_MATCHING   /* 20 words (the actor pointer stays in a saved register from the first instruction); next: try an explicit self pointer */
/* Returns the actor's heading; in mode 2 it is the angle of a fixed direction turned by the actor's yaw and orientation quaternion. */
s16 get_oriented_heading(DrawObjFull *o) {
    HeadingView *v = (HeadingView *)o;
    Vec3 dir = D_006DBDA0;
    f32 zero[3] = {0.0f, 0.0f, 0.0f};
    f32 mat[16];

    if (v->mode != 2) {
        return o->unk92;
    }
    flvecRotY(D_00239D30 * (f32)(s32)(u16)o->unk92 / 65536.0f, (f32 *)&dir);
    flQuatCnv(v->quat, mat);
    flvecApplyMat33_2((f32 *)&dir, mat);
    return func_346C50(zero, (f32 *)&dir);
}
#endif

#ifdef NON_MATCHING   /* 20 words (the saved registers of the actor and the yaw are swapped); next: try the yaw and side as locals read from the arguments late */
/* Probes sideways along the actor's heading plus or minus a quarter turn, to the distance stored in its speed; on a hit enters state 8 (when in step 4 to 8) or state 3, remembering the side. Returns 1 on a hit. */
s32 probe_sideways_and_turn(DrawObjFull *o, s32 yaw, s32 side) {
    s32 kind;
    Vec3 dir = D_006DE7B0;
    f32 hit[3];
    f32 normal[3];
    s16 angle;

    func_3405D0((f32 *)&dir, (f32 *)&dir, o->unkB4[2]);
    side = (s8)side;
    if (side == 0) {
        angle = (s16)yaw + 0x4000;
    } else {
        angle = (s16)yaw - 0x4000;
    }
    flvecRotY(D_00239E18 * (f32)(s32)(u16)angle / 65536.0f, (f32 *)&dir);
    func_3404F0((f32 *)&dir, (f32 *)&dir, o->unk38);
    if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(o->unk38, (f32 *)&dir, hit, normal, 0x20FFFF, 0, &kind) != 0) {
        if (o->act[1] >= 4 && o->act[1] < 9) {
            func_006290E0(o, 1, 8);
        } else {
            func_006290E0(o, 1, 3);
            o->act[3] = side ^ 1;
        }
        return 1;
    }
    return 0;
}
#endif
