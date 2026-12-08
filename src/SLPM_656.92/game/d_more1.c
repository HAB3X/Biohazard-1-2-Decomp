/* GAME.BIN, File 2: actor handlers between 0x5C0000 and 0x640000, part 9. */
#include "common.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"
#include "options.h"
#include "rwork.h"
#include "sce.h"

/* The work area that the scene's script buffer is reused for while the scene's images are loaded. */
typedef struct SceneWork {
    u8 mode; /* 0x00: 1 runs the step handlers, 2 the other update */
    u8 step; /* 0x01 */
    u8 unk2[0xA];
    s32 unkC[16];
    u8 *unk4C;
    u8 unk50[0x90 - 0x50];
    s32 unk90;
    u8 unk94[0xB4 - 0x94];
    u8 *unkB4;
    u8 unkB8[0x214 - 0xB8];
    s32 unk214;
} SceneWork;

/* A grid record: whether it is in use and its offsets in tiles and half tiles. */
typedef struct DirRecord {
    s8 active; /* 0x00 */
    u8 unk1[0x15];
    s8 dx; /* 0x16 */
    s8 dz; /* 0x17 */
    u8 unk18[5];
    s8 hx; /* 0x1D */
    u8 unk1E;
    s8 hz; /* 0x1F */
} DirRecord;

/* match: these two take their arguments as the original passes them, with one left in a stale register */

/* Is event flag n set? (The word is read into a local first: that is the original's operand order.) */
static inline s32 FlagTest(u32 *flags, s32 n) {
    u32 w = flags[n >> 5];

    return w & (1 << (n & 0x1F));
}

extern u8 D_00395720[][0x40];
extern u8 D_00395EA0[];
extern s16 D_003967F4[][0x1E];
extern ActorD D_00476DD0[];
extern u32 D_0048AD90[];
extern u8 D_004912BD[];
extern s8 D_004912C8[];
extern Vec3 D_006DBDA0;
extern u8 D_006E5940[][0x44];
extern f32 D_006E6C50[];
extern u32 D_006E6C70[];
extern SnapshotRec D_0071A030[];
extern u8 D_0071A054[];
extern u8 D_0071A05A[];
extern u8 D_0071A05E[];
extern u8 D_0071A069[];
extern u8 D_0071A071[];
extern u8 D_0071A073[];
extern u8 D_0071B8A8[];
extern u8 D_0071C280[];
extern u8 D_0071C28C[];
extern u8 D_0071C390[];
extern u8 D_0071CB80[];
extern u8 D_0071DC78[];
extern u16 D_0071EB32[][12];
extern u16 D_0071EB34[][12];
extern f32 D_00728430[];
extern char D_00751F90[];
extern char D_00752520[];
extern char D_00752550[];
extern char D_00752580[];
extern u8 D_007530B1[][16];
extern s8 D_00753180[];
extern s8 D_00753181[];
extern s8 D_00755BA0[];
extern u8 D_00760670[];
extern f32 D_2491B4;
extern f32 D_24928C;
extern RenderWork *D_24AF90;
extern ActorD *D_24AFBC;
extern s32 D_24AFCC;
extern SceneWork *D_24B0F0;
extern s16 D_24B164;
extern u8 D_24B1D0;
extern u8 D_396E1C[][0x40];
extern void (*D_0071CAF0[])(ActorD *a);
extern u8 func_00343330[];

s32 Char_CheckObstacle(ActorD *a);
s32 Char_CheckTurn(ActorD *a, u8 set);
s32 Char_CheckZonesAndIdle(ActorD *a);
s32 Char_DoZoneAction(ActorD *a, u8 b);
void Char_DropHeldItems(ActorD *a, s32 x);
s32 Char_FindItemSlot(ActorD *a, u16 id);
void Char_RunAction(ActorD *a);
void Char_SaveStart(ActorD *a);
void Char_StartMotion(ActorD *a, s16 id, f32 x, f32 y);
void Char_StartMotionRef(ActorD *a, void *ref, f32 start, f32 blend);
s32 Char_TakeMotionChange(ActorD *a);
void Char_TouchZones(ActorD *a, u8 what, s32 kind);
void Char_UpdateMatrix(ActorD *a);
void ItemSlot_RemoveObj(s32 i);
s16 S16_ClampAbs(s16 v, s16 limit);
s32 Thing_PickTarget(ActorD *a, s32 range);
void Thing_UpdateTargetRelation(ActorD *t, void *target);
void activate_actor_animation_track_banks(ActorD *a);
void advance_record_route_cursor_and_wrap_at_negative_sentinel_candidate(u8 *row, s8 *seq);
void build_rotated_actor_displacement_candidate_0062CA30(ActorD *a);
void clear_gameplay_ui_owner_gate_and_close_candidate(void);
void conditionally_encode_actor_action_and_flush_changed_record_candidate();
void decrement_actor_c2e_timer(ActorD *a);
void emit_textured_sprite_from_desc(void *q);
void enqueue_callback_work_by_camera_distance(void *fn, void *a, void *b);
s8 find_signed_byte(s8 room, s8 *list);
void flQuatCnv(f32 *q, f32 *m);
void flvecRotY(f32 *v, f32 angle);
u16 func_001ADEF0(s32 n);
void func_001B85B0(ActorD *a, s32 id, s32 arg);
void func_001DAC80(void);
f32 func_003400C0(s16 a);
f32 func_00340100(s16 a);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
s32 func_00346C50(const f32 *a, const f32 *b);
void func_0034B7D0(s32 a, s32 b, s32 c);
void func_0034F0B0(s32 x);
void func_00577870(ActorD *a, void *defs, void *ks);
void func_0057B590(ActorD *a, s32 x, s32 y, s32 z);
void load_scene_image_archive(void);
void func_005D1B20(void *s, s32 n, u32 color, s32 opaque);
void func_005D1D60(void);
void func_005D2710(void);
void func_005D2B60(void);
void draw_scene_message(void);
char *decode_scene_message_text(s32 n);
void func_005D9860(ActorD *a, s32 x, s32 y);
void func_005DD730(ActorD *a);
s32 func_005DD8A0(ActorD *a);
void func_005E48F0(ActorD *a);
void func_005E90D0(ActorD *a, s32 act, s32 step);
void func_005E94F0(ActorD *a, s32 x, s32 y);
void func_006050D0();
s32 func_00615C30(f32 *a, f32 *b, f32 range);
void func_00615D30(ActorD *a, u8 x, u8 y);
void func_006290E0(ActorD *a, s32 act, s32 step);
void func_0062DDA0(ActorD *a);
void func_0062E560(ActorD *a);
s32 func_0063A470(ActorD *a, ActorD *e, f32 *p, s32 x);
void func_00640410(ActorD *a);
s32 func_0068B020(s8 x, s8 z);
s32 world_position_to_grid_cell(s32 *out, f32 *pos);
void func_006AB4E0(s32 a);
s32 func_006B4BC0(u16 id, char *name);
s32 func_006BA8B0(void);
void func_006BA8C0(void);
void func_006C8F70(void);
void func_348F60(RenderWork *rw);
s32 func_34A250(f32 *pos);
s32 get_first_room_owner(u16 room);
s32 gfx_decode_image_dispatch(const char *name, void *buf, s32 flags, s32 unused);
void initialize_render_state_if_flag_clear(void);
s32 is_idle(void);
s32 is_locally_controlled_actor(ActorD *a);
s32 is_session_submode_1_or_2(void);
void lz_decompress_halfwords(void *src, void *dst);
void *memset(void *p, s32 c, u32 n);
void or_primary_animation_track_flags_82(ActorD *a);
void publish_combined_render_mode(s32 a, s32 b);
s32 query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(ActorD *a, f32 *off, s16 ang, f32 *hit, f32 *normal);
s8 reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(ActorD *a);
void regroup_active_auxiliary_resource_list_and_return_count_candidate(s8 bank);
s8 remove_resource_id_and_regroup_auxiliary_list_candidate(s8 bank, s8 id);
void rescache_alloc_load_variantA(s32 id, void *buf);
s32 rescache_lookup_current(s32 id);
void save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(ActorD *a, s32 act, s32 step);
s32 select_interaction_response_code_from_actor_policy_and_contact_candidate(ActorD *t, s32 range, s32 a, f32 far);
void send_local_player_actor_full_or_auxiliary_state_event_candidate(ActorD *a, s32 kind);
void serialize_actor_state_message_candidate(ActorD *a, s32 x);
void set_current_asset_registry_key(s32 base);
void set_resource_instance_high_flag(u8 a, s32 b);
void set_palette_entry_opaque(s32 i);
s32 shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);
char *strcpy(char *dst, const char *src);
void admit_texture_palette_residency(s32 n, u32 *tex);
s32 test_registry_entity_owned_by_current_local_actor(s32 a, s32 slot);
s8 tick_actor_animation_tracks_candidate(ActorD *a, f32 speed);

/* Moves the pose of one actor into another, advances the destination's step and stores the position in the actor's snapshot slot (all three
   coordinates come from the x position, as in the original). */
void copy_actor_pose_to_snapshot(ActorD *src, ActorD *dst) {
    SnapshotRec *snap;

    dst->act[1]++;
    *(Vec3 *)dst->pos = *(Vec3 *)src->pos;
    *(Rot4 *)dst->rot = *(Rot4 *)src->rot;
    snap = &D_0071A030[dst->unkBB0];
    snap->pos[0] = (s32)dst->pos[0];
    snap->pos[1] = (s32)dst->pos[0];
    snap->pos[2] = (s32)dst->pos[0];
}

/* The virus gauge's cap for the given percentage of the actor's maximum, plus 5. */
u32 actor_gauge_threshold(ActorD *a, f32 percent) {
    return (u32)(percent / 100.0f * D_006E6C70[a->unkBB0]) + 5;
}

/* Clears the actor's per-frame fields, then runs the start-of-frame helpers (position displacement and matrix). */
void reset_player_frame_and_step(ActorD *a) {
    D_24B164 = 0;
    a->unk190 = 0x1FFFF;
    a->unk194 = 0;
    a->unkC92 = 0;
    a->unkD96 = 0;
    a->unkBB6 = 0;
    a->unk546 = 0;
    a->unkBF4 = 0;
    a->unkBF6 = 0;
    if (D_004912C8[0] == 0) {
        a->unk54F = 1;
    }
    a->unkCBD = 0;
    a->unkFBB = 0;
    if (is_session_submode_1_or_2() == 1) {
        if (a->type == 0 && a->kind != D_004912BD[0]) {
            memset(&a->unkF88, 0, 0x30);
        }
    }
    a->unk32 = 0;
    func_00640410(a);
    build_rotated_actor_displacement_candidate_0062CA30(a);
    Char_UpdateMatrix(a);
}

/* Removes the object held in an item slot for an actor. Mode 0 only works for the local player's actor and mode 1 only for the others (returns -1 otherwise); any other mode, or an
   actor of type 1, always works. Except for mode 1 the slot is then recorded in the actor. */
s32 remove_item_object_for_actor(ActorD *a, u8 mode, s32 slot) {
    if (a->type != 1) {
        switch (mode) {
        case 0:
            if (a->kind != D_004912BD[0]) {
                return -1;
            }
            break;
        case 1:
            if (a->kind == D_004912BD[0]) {
                return -1;
            }
            break;
        }
    }
    ItemSlot_RemoveObj(slot);
    if (mode == 1) {
        return 1;
    }
    a->unkD96 |= 0x800;
    a->unkDA6 = slot;
    return 1;
}

/* Sets or clears flag 0x800000 of the actor's status: for an idle-session actor of type 0 with its 0xBB4 byte set, a random percentage below the actor's table value sets it; every other case sets it. */
void choose_actor_gauge_flag(ActorD *a) {
    if (a->type == 0) {
        if (is_idle() == 1) {
            if (a->unkBB4 != 0) {
                if ((f32)(func_001ADEF0(1) % 100) < D_006E6C50[a->unkBB0]) {
                    a->unkBBC.word |= 0x800000;
                } else {
                    a->unkBBC.word &= ~0x800000;
                }
                return;
            }
        }
    }
    a->unkBBC.word |= 0x800000;
}

/* Unless the actor is within `range` of the target on the ground plane, moves it by the offset turned to face the target. */
void move_actor_by_rotated_offset(ActorD *a, f32 range, f32 *target, f32 *offset) {
    f32 v[3];
    u16 yaw;

    if (func_00615C30(target, a->pos, range) == 0) {
        yaw = (s16)func_00346C50(a->pos, target);
        *(Vec3 *)v = *(Vec3 *)offset;
        flvecRotY(v, D_24928C * (s32)yaw / 65536.0f);
        a->pos[0] += v[0];
        a->pos[2] += v[2];
    }
}

/* Runs func_0063A470 against every actor of another kind in the table and every actor of the linked list, and returns the last non-zero result. */
s32 func_0063A750(ActorD *a, s32 x, f32 range) {
    f32 r = range;
    s32 result = 0;
    u32 i;
    ActorD *e;

    for (i = 0; i < D_24AFCC; i++) {
        e = &D_00476DD0[i];
        if (a->kind != e->kind) {
            s32 hit = func_0063A470(a, e, &r, x);

            if (hit != 0) {
                result = hit;
            }
        }
    }
    for (e = D_24AFBC; e != NULL; e = e->next) {
        s32 hit = func_0063A470(a, e, &r, x);

        if (hit != 0) {
            result = hit;
        }
    }
    return result;
}

/* Handler that ends in action 0x6E: with byte 0xBB4 set it counts down the timer at 0x12 and ends when it reaches zero; otherwise it sets byte 0xD14 from the 0xF88 flags
   and ends when flag 0x20 is set. Returns 1 when it switched the action. */
s32 func_00601D80(ActorD *a) {
    if (a->unkBB4 != 0) {
        if (a->unk12 != 0) {
            a->unk12--;
        }
        if (a->unk12 == 0) {
            a->act[0] = 1;
            a->act[1] = 0x6E;
            a->act[2] = 0;
            a->act[3] = 0;
            Char_SaveStart(a);
            return 1;
        }
        return 0;
    }
    if (a->unkF88 != 0) {
        a->unkD14 = 5;
        func_001B85B0(a, 0, 0);
    } else {
        a->unkD14 = 1;
    }
    if (a->unkF88 & 0x20) {
        a->act[0] = 1;
        a->act[1] = 0x6E;
        a->act[2] = 0;
        a->act[3] = 0;
        Char_SaveStart(a);
        return 1;
    }
    return 0;
}

/* Sets up the scene work area in the script buffer, decodes the scene's two images one after the other into it and runs the scene's start-up calls. */
void init_scene_work(void) {
    s32 size;

    D_24B0F0 = (SceneWork *)D_00306590.script;
    memset(D_24B0F0, 0, 0x540);
    D_24B0F0->unk4C = D_00306590.unk6C;
    size = gfx_decode_image_dispatch(D_00752550, D_24B0F0->unk4C, 1, 0);
    D_24B0F0->unkB4 = D_24B0F0->unk4C + size;
    gfx_decode_image_dispatch(D_00752580, D_24B0F0->unkB4, 1, 0);
    func_001DAC80();
    load_scene_image_archive();
    D_24B0F0->unk90 = func_006BA8B0();
    func_0034F0B0(0);
}

/* Moves `out` to the table position plus the record's offsets (50 units a tile), unless the record is unused. */
static void func_0063E350(Vec3 *out, DirRecord *r) {
    if (r == NULL || r->active == 0) {
        return;
    }
    if (out != NULL) {
        *out = *(Vec3 *)D_00395EA0;
        out->x += 50.0f * r->dx;
        out->z += 50.0f * r->dz;
        out->x += 0.5f * (50.0f * r->hx);
        out->z += 0.5f * (50.0f * r->hz);
    }
}

/* Traces a segment of length `dist` from the actor along its heading turned by `yawOffset`; when it hits something, copies the surface normal and the hit point out and returns 1. */
s32 probe_along_yaw_offset(ActorD *a, f32 *normalOut, f32 *hitOut, s16 yawOffset, f32 dist) {
    s16 yaw;
    s32 kind;
    f32 hit[3];
    f32 normal[3];
    f32 to[3];

    yaw = a->rot[1] + yawOffset;
    to[0] = dist * func_003400C0(yaw);
    to[2] = dist * func_00340100(yaw);
    to[1] = 0.0f;
    func_003404F0(to, to, a->pos);
    if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(a->pos, to, hit, normal, 0x20FFFF, 0, &kind)) {
        *(Vec3 *)normalOut = *(Vec3 *)normal;
        *(Vec3 *)hitOut = *(Vec3 *)hit;
        return 1;
    }
    return 0;
}

/* Queues every child of a render work that is flagged, with its position moved by the position of the record the work follows. */
void queue_render_children(RenderWork *rw) {
    f32 pos[4];
    RenderChild *child;
    RenderChild **list = rw->list;
    s32 i;
    f32 *py = &pos[1];
    f32 *pz = &pos[2];
    f32 *pw = &pos[3];

    for (i = 0; i < rw->count; i++) {
        if (rw->unkF4[i] != 0) {
            child = list[i + 8];
            pos[0] = child->pos[0];
            *py = child->pos[1];
            *pz = child->pos[2];
            *pw = 1.0f;
            if (rw->unk1F0 != NULL) {
                pos[0] += rw->unk1F0->pos[0];
                *py += rw->unk1F0->pos[1];
                *pz += rw->unk1F0->pos[2];
            }
            enqueue_callback_work_by_camera_distance(rw->unk18, child, pos);
        }
    }
}

/* Turns the actor toward `yaw` by a clamped amount, with a sideways yaw bias that swings back and forth: a countdown flips its direction each time it runs out. */
void update_swinging_turn(ActorD *a, s16 yaw, s16 turn) {
    s16 limit = turn / 120 * D_24B1D0 - 1;
    s32 bias;
    s16 left;
    s16 aim;

    left = a->unk10 - 1;
    a->unk10 = left;
    if (left < 0) {
        a->unkC55 ^= 1;
        a->unk10 = 0x78 / D_24B1D0;
    }
    aim = yaw + a->rot[1];
    if (a->unkC55 & 1) {
        bias = limit;
    } else {
        bias = -limit;
    }
    a->unk9A += bias;
    a->rot[1] += S16_ClampAbs(aim + a->unk9A - a->rot[1], limit);
}

/* Finds the point where the actor stands relative to the record it belongs to; when that point is at least one unit from the owner, writes the vector from the owner scaled
   to 51 units (minus the offset) to `out` and returns 0, otherwise returns 1. */
s32 func_0063E440(ActorD *a, Vec3 *out) {
    Vec3 pos;
    Vec3 delta;
    Vec3 dir;

    func_0063E350(&pos, (DirRecord *)a);
    delta.x = pos.x - a->unk2C->unk200[0];
    delta.y = pos.y - a->unk2C->unk200[1];
    delta.z = pos.z - a->unk2C->unk200[2];
    ((f32 *)&delta)[1] = 0.0f; /* match: a plain delta.y store goes through the cached member pointer */
    if (flvecCalcLength(&delta.x) < 1.0f) {
        return 1;
    }
    dir = delta;
    flvecNormalize(&dir.x);
    dir.x *= 51.0f;
    dir.y *= 51.0f;
    dir.z *= 51.0f;
    dir.x -= delta.x;
    dir.y -= delta.y;
    dir.z -= delta.z;
    *out = dir;
    return 0;
}

/* For the local player's actor: sends its full state and, if it carries held-item flags, an item event, while the actor is briefly in action 0x30; then restores the status
   flags, action bytes and motion it had. */
void publish_terminal_state(ActorD *a) {
    u8 savedAct0;
    u8 savedAct1;
    u8 savedAct2;
    u8 savedAct3;
    u32 savedFlags;
    u16 savedMotion;

    if (is_locally_controlled_actor(a)) {
        a->unkBB8.word |= 0x200;
        a->unkBBC.word |= 0x20000000;
        request_room_owner_by_session_mode(a->kind);
        savedFlags = a->unkBB8.word;
        savedAct0 = a->act[0];
        savedAct1 = a->act[1];
        savedAct2 = a->act[2];
        savedAct3 = a->act[3];
        savedMotion = a->unk1E2;
        a->unk1E2 = 0;
        a->act[0] = 1;
        a->act[1] = 0x30;
        a->act[2] = 0;
        a->act[3] = 0;
        Char_SaveStart(a);
        send_local_player_actor_full_or_auxiliary_state_event_candidate(a, 1);
        a->unkD96 = 0;
        Char_DropHeldItems(a, 0);
        if (a->unkD96 != 0) {
            send_local_player_actor_full_or_auxiliary_state_event_candidate(a, 7);
            a->unkD96 = 0;
        }
        a->unkBB8.word = savedFlags;
        a->act[0] = savedAct0;
        a->act[1] = savedAct1;
        a->act[2] = savedAct2;
        a->act[3] = savedAct3;
        a->unk1E2 = savedMotion;
    }
}

/* Reads the scene's image archive into the work buffer and, for each entry, decompresses it and registers it in the resource cache, saving the cache slots in the scene work. */
void load_scene_image_archive(void) {
    char name[0x100];
    s32 *slot;
    s32 i;
    u8 *piece;
    u8 *src;
    u8 *work;
    s32 *entry;
    s32 count;

    set_current_asset_registry_key(0x2600);
    src = (u8 *)D_00306590.unk4C;
    work = (u8 *)(D_00306590.unk4C + 0x100000);
    strcpy(name, D_00752520);
    if (gfx_decode_image_dispatch(name, src, 1, 0) != 0) {
        entry = (s32 *)(src + 8);
        count = *(s32 *)(src + 4);
        slot = &D_24B0F0->unkC[0];
        for (i = 0; i < count; i++) {
            piece = src + *entry;
            entry += 2;
            lz_decompress_halfwords(piece, work);
            rescache_alloc_load_variantA(i + 0x2600, work);
            *slot = rescache_lookup_current(i + 0x2600);
            slot++;
        }
        func_006BA8C0();
        func_006AB4E0(-1);
    }
}

/* Looks up the next step for a route record: finds the table slot whose key equals the record's byte 0x22, starting at its index in byte 0x40 and wrapping at 5, and returns the
   slot's value (the first key when the value is not positive). Returns 5 for a record whose byte 0x20 is 0 and byte 0x22 is 4, and -1 when no slot matches. */
s8 func_005DA7D0(u8 *row) {
    s8 result = -1;
    u8 idx;
    s32 i;
    s32 k;

    if (row[0x40] == 0xFF) {
        row[0x40] = 0;
    }
    if (row[0x20] == 0 && row[0x22] == 4) {
        return 5;
    }
    idx = row[0x40];
    if (idx >= 0 && idx < 5 && D_00753180[idx] == row[0x22]) {
        result = D_00753181[idx];
        if (result <= 0) {
            result = D_00753180[0];
        }
    } else {
        for (i = 0; i < 5; i++) {
            k = (idx + i) % 5;
            if (D_00753180[k] == row[0x22]) {
                result = D_00753181[k];
                if (result <= 0) {
                    result = D_00753180[0];
                }
                break;
            }
        }
    }
    return result;
}

/* Traces a segment through the actor along its surface direction (50 units one way, 100 the other); when it hits a surface of the wanted kind, moves the actor to the hit point
   plus its surface offset and copies the new position to the previous one. */
void snap_actor_to_surface(ActorD *a) {
    s32 kind;
    f32 hit[3];
    f32 normal[3];
    f32 to[3];
    f32 from[3];

    from[0] = a->pos[0] + 50.0f * a->unkD18[0];
    from[1] = a->pos[1] + a->unkD18[1];
    from[2] = a->pos[2] + 50.0f * a->unkD18[2];
    to[0] = a->pos[0] - 100.0f * a->unkD18[0];
    to[1] = a->pos[1] - a->unkD18[1];
    to[2] = a->pos[2] - 100.0f * a->unkD18[2];
    if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(from, to, hit, normal, -1, 0, &kind) != 0 && (kind & 1) && (kind & 0x100000)) {
        func_003404F0(a->pos, hit, a->unkD18);
        *(Vec3 *)a->prevPos = *(Vec3 *)a->pos;
    }
}

/* For an actor whose status byte 0xBBB is 2, turns a fixed direction by the actor's yaw and by its quaternion at 0xD30 and returns the angle from the origin to the result; for
   every other actor returns its yaw. */
s16 get_oriented_heading(ActorD *a) {
    Vec3 dir = D_006DBDA0;
    Vec3 target = {0.0f, 0.0f, 0.0f};
    Mat44 mat;

    switch (a->unkBB8.byte[3]) {
    case 2:
        flvecRotY((f32 *)&dir, D_2491B4 * (s32)(u16)a->rot[1] / 65536.0f);
        flQuatCnv(a->unkD30, (f32 *)&mat);
        flvecApplyMat33_2((f32 *)&dir, (f32 *)&mat);
        return func_00346C50((f32 *)&target, (f32 *)&dir);
    }
    return a->rot[1];
}

/* For an actor owned by the local player: starts its route (at motion 4 of byte 0xBBB being 0) or advances the route cursor, then calls func_0057B590 with the actor's route
   number and clears the pending flag; for any other actor sets the pending flag. */
void func_005DA620(ActorD *a) {
    if (test_registry_entity_owned_by_current_local_actor(2, a->unkBB0)) {
        if (a->unkBB8.byte[3] == 0 && a->unk1E2 == 4) {
            D_00760670[a->unkBB0 * 0x60] = find_signed_byte(D_007530B1[a->unkBC4.byte[1]][0], D_00753180);
        } else {
            advance_record_route_cursor_and_wrap_at_negative_sentinel_candidate((u8 *)&D_0071A030[a->unkBB0], D_00753180);
        }
        func_0057B590(a, D_007530B1[a->unkBC4.byte[1]][0], a->unkBC4.byte[1], 0x23);
        a->unkBC4.byte[3] = 0;
    } else {
        a->unkBC4.byte[3] = 1;
    }
}

/* Scales the actor's two counters (words at 0x138 and 0x14E) by the factor that the current difficulty (the low two bits of the byte at 0x49135A) selects, for a player actor
   during a game. */
void func_0063E180(ActorD *a) {
    if (is_idle() != 0 && a->type == 0 && a->unkBB4 != 0) {
        a->unk138 = (s32)((f32)a->unk138 * D_00728430[*(u8 *)0x49135A & 3]);
        a->unk14E = (u32)((f32)(u32)a->unk14E * D_00728430[*(u8 *)0x49135A & 3]);
    }
}

/* Runs the scene's per-frame update: mode 1 calls the handler of the current step (0 to 2), mode 2 runs the other update; nothing happens without a scene work. */
void update_scene_work(void) {
    SceneWork *w = D_24B0F0;

    if (w != NULL) {
        if (w->mode == 1) {
            switch (w->step) {
            case 0:
                func_005D1D60();
                return;
            case 1:
                func_005D2710();
                return;
            case 2:
                func_005D2B60();
                return;
            default:
                return;
            }
        }
        if (w->mode == 2) {
            draw_scene_message();
        }
    }
}

/* When the actor's target is flagged 0x800 and within 150 units, probes ahead of the actor toward it; if the probe reports state 2, aims the actor's turn (0x9A) at the result
   and enters action 1 step 6. Returns 1 when it did. */
s32 try_probe_turn_to_target(ActorD *a) {
    f32 hit[3];
    f32 normal[3];
    f32 probe[3];
    ActorD *t = a->target;
    Vec3 origin = {0.0f, 0.0f, 0.0f};

    if (t != NULL) {
        if ((t->unkBB8.word & 0x800) && a->unkBEC <= 150.0f) {
            probe[0] = 0.0f;
            probe[1] = 110.0f;
            probe[2] = 120.0f;
            if (query_actor_rotated_probe_and_dynamic_two_bit_state_candidate(a, probe, func_00346C50(a->pos, t->pos), hit, normal) == 2) {
                a->unk9A = func_00346C50(normal, (f32 *)&origin);
                func_005E90D0(a, 1, 6);
                return 1;
            }
        }
    }
    return 0;
}

/* Action-phase handler for steps 0xA and 0xB: turns the actor left or right by 364 units a frame (twice that with the option byte set) while the left or right flag is held, and
   leaves the phase when the button is released. Returns 1 when the zone check ends the action. */
s32 steer_actor_yaw(ActorD *a) {
    s16 step = 0x16C;
    s32 flags;

    if (a->type == 0 && Char_CheckZonesAndIdle(a) != 0) {
        return 1;
    }
    switch (a->act[2]) {
    case 0xA:
    case 0xB:
        step *= (s16)(D_00306590.unkC ? 2 : 1);
        if (a->unkF90 & 8) {
            a->rot[1] -= step;
        }
        if (a->unkF90 & 4) {
            a->rot[1] += step;
        }
        flags = a->unkF90;
        if (!(flags & 0x10) || !(flags & 0x440)) {
            a->act[2] = 0xFF;
        }
        break;
    }
    return 0;
}

/* Action-phase handler: phase 2 moves to phase 3 on flag 0x80 or when the stick value at 0xFB6 is above -0x40, phase 3 ends once the value at 0x204 reaches 10, and phase 4
   restarts the action as action 1 when any direction flag is held (returning 1). Returns 1 as well when the zone check ends the action. */
s32 route_actor_by_stick(ActorD *a) {
    if (a->type == 0 && Char_CheckZonesAndIdle(a) != 0) {
        return 1;
    }
    switch (a->act[2]) {
    case 2:
        if ((a->unkF90 & 0x80) || a->unkFB6 > -0x40) {
            a->act[2] = 3;
        }
        break;
    case 3:
        if (!(a->unk200[1] < 10.0f)) {
            a->act[2] = 0xFF;
        }
        break;
    case 4:
        if (a->unkF90 & 0xF) {
            a->unkCEA |= 0x20;
            a->act[0] = 1;
            a->act[1] = 0;
            a->act[2] = 0;
            a->act[3] = 0;
            Char_SaveStart(a);
            Char_RunAction(a);
            return 1;
        }
        break;
    }
    return 0;
}

/* Action-phase handler: when the actor's gauge (word 0xBC4) has reached its cap, sets its status flags, drops what it holds and switches to action 4 step 9 (returning 1);
   otherwise in phase 0 sets the timer byte at 0xCE5, and in phases below 10 ends the phase once the 0xCDD metric is used up. */
s32 check_virus_gauge_full(ActorD *a) {
    if (a->type == 0 && Char_CheckZonesAndIdle(a) != 0) {
        return 1;
    }
    if (a->unkBC4.word >= D_006E6C70[a->unkBB0]) {
        a->unkBB8.word |= 0x140;
        Char_DropHeldItems(a, 0);
        a->unk54B = 0xA0;
        a->act[0] = 4;
        a->act[1] = 9;
        a->act[2] = 0;
        a->act[3] = 0;
        Char_SaveStart(a);
        a->unk4E4 = 0;
        a->unk4E8 = 0;
        a->unk4EC = 0;
        return 1;
    }
    if (a->act[2] == 0) {
        a->unkCE5 = 0x28;
    } else if (a->act[2] < 0xA) {
        if (reduce_actor_cdd_low_seven_bit_metric_preserving_high_bit_candidate(a) <= 0) {
            a->unkCE5 = 0x28;
            a->act[2] = 0xA;
            serialize_actor_state_message_candidate(a, 1);
            return 1;
        }
    }
    return 0;
}

/* Action-phase handler: a zone action sends state message 3 and returns 1; otherwise, with the 0xBB4 byte set, it touches the zones (unless bit 0 of the word at 0x4912B8 is set)
   and moves to phase 1; flag 0x10 of word 0xF88 restarts the actor as action 1 with motion 0x2050, and flag 0x20 touches the zones and moves to phase 1. */
s32 handle_zone_action_phase(ActorD *a) {
    if (Char_DoZoneAction(a, 0) != 0) {
        serialize_actor_state_message_candidate(a, 3);
        return 1;
    }
    if (a->unkBB4 != 0) {
        if (*(s32 *)0x4912B8 & 1) {
            return 0;
        }
        a->unkC92 = a->unkC8F;
        Char_TouchZones(a, 1, 6);
        a->act[2] = 1;
        return 1;
    }
    if (a->unkF88 & 0x10) {
        a->unk54B = 0;
        a->unk544 &= ~1;
        a->act[0] = 1;
        a->act[1] = 0;
        a->act[2] = 1;
        a->act[3] = 0;
        Char_SaveStart(a);
        Char_StartMotion(a, 0x2050, 0.0f, 10.0f);
        activate_actor_animation_track_banks(a);
        return 1;
    }
    if (a->unkF88 & 0x20) {
        a->unkC92 = a->unkC8F;
        Char_TouchZones(a, 1, 6);
        a->act[2] = 1;
    }
    return 0;
}

/* Action-state handler: marks the actor busy (status flags, byte 0x54B = 0x2B), starts the motion at D_0071DC78 over two steps (0 sets the state up and runs on into 1) and then
   plays it until it ends. */
void func_00605820(ActorD *a) {
    a->unk546 |= 0x1F;
    a->unkBBC.word |= 0x40;
    a->unk32 = 0xFF;
    a->unk54F = 0;
    a->unkBB8.word |= 0x800;
    if (Char_TakeMotionChange(a) != 0) {
        a->act[2] = 0;
    }
    switch (a->act[2]) {
    case 0:
        a->unk54B = 0x2B;
        a->unkD14 = 1;
        Char_SaveStart(a);
        a->act[2]++;
        a->unk4E4 = 0;
        a->unk4E8 = 0;
        a->unk4EC = 0;
        set_resource_instance_high_flag(a->unkC8C, 0);
    case 1:
        a->act[2]++;
        or_primary_animation_track_flags_82(a);
        Char_StartMotionRef(a, D_0071DC78, 0.0f, 0.0f);
        activate_actor_animation_track_banks(a);
        return;
    case 2:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        break;
    }
}

/* Rolls eight times against a percentage (the argument plus the value at 0xBD4, plus 5 when the actor has item 0x1A3, kept between 0 and 100) and returns a byte with a bit set
   for each success; flag 0x800 of the actor's status counts as a free success and is used up by it. */
s32 roll_eight_chances(ActorD *a, f32 base) {
    u32 i;
    s32 mask = 0;
    f32 chance = base;

    if (base == 0.0f) {
        return 0;
    }
    chance += a->unkBD4;
    chance += Char_FindItemSlot(a, 0x1A3) != 0 ? 5.0f : 0.0f;
    if (!(chance < 100.0f)) {
        chance = 100.0f;
    }
    if (chance < 0.0f) {
        chance = 0.0f;
    }
    for (i = 0; i < 8; i++) {
        if (!(a->unkBBC.word & 0x800)) {
            if (!((f32)(func_001ADEF0(1) % 100) < chance)) {
                continue;
            }
        } else {
            a->unkBBC.word &= ~0x800;
        }
        mask = (mask | ((1 << i) & 0xFF)) & 0xFF;
    }
    return mask;
}

/* Hides the actor while the room is 0x15 to 0x17 and the event flag of the room variant is set. */
void func_005FF790(ActorD *a) {
    u16 room = D_00306590.unk1A;

    if (room < 0x15 || room > 0x17) {
        return;
    }
    if (FlagTest(D_0048AD90, D_00306590.unk1C)) {
        a->visible = 0;
    }
}

/* The same room check as func_005FF790, in another part of the original program. */
void func_005E48F0(ActorD *a) {
    u16 room = D_00306590.unk1A;

    if (room < 0x15 || room > 0x17) {
        return;
    }
    if (FlagTest(D_0048AD90, D_00306590.unk1C)) {
        a->visible = 0;
    }
}

/* Picks the step for func_005D9860: a special game state (bit 30 of the word at 0x48FFF8) chooses 0xC or 0xB by the actor's height; otherwise a low slot flag can start step 9,
   and the actor keeps step 9 or 0xB if it is in one, else takes 9 when facing forward and 0xB when not. */
void func_005D9490(ActorD *a) {
    s32 step;

    if (*(s32 *)0x48FFF8 & 0x40000000) {
        if (a->pos[2] < 4000.0f) {
            func_005D9860(a, 1, 0xC);
            return;
        }
        func_005D9860(a, 1, 0xB);
        return;
    }
    if (D_0071A069[a->unkBB0 * 0x60] == 1 && a->pos[2] < (f32)0xD48) {
        func_005D9860(a, 1, 9);
    }
    if (a->act[0] == 1) {
        step = a->act[1];
        if (step == 9 || step == 0xB) {
            func_005D9860(a, 1, step);
            return;
        }
    }
    if (a->rot[1] > -0x4000 && a->rot[1] < 0x4000) {
        func_005D9860(a, 1, 9);
        return;
    }
    func_005D9860(a, 1, 0xB);
}

/* Seeds the actor's variant byte (action byte 3) for its current action: a random 0 or 1 for action 1 step 6, a distance class (0 to 2) or the two nibbles at 0xD24 and 0xD25
   for action 2, and a random 0 to 7 for action 4 steps 3 and 7. */
void seed_actor_variant(ActorD *a) {
    if (a->act[0] == 1) {
        switch (a->act[1]) {
        case 6:
            a->act[3] = func_001ADEF0(1) & 1;
            break;
        }
    } else if (a->act[0] == 2) {
        if (a->act[1] == 0) {
            if (a->unkBEC < 100.0f) {
                a->act[3] = 0;
            } else if (a->unkBEC < 200.0f) {
                a->act[3] = 1;
            } else {
                a->act[3] = 2;
            }
        } else if (a->act[1] == 1) {
            a->act[3] = ((a->unkD24 & 0xF) << 4) | (a->unkD25 & 0xF);
        }
    } else if (a->act[0] == 4) {
        if (a->act[1] == 3 || a->act[1] == 7) {
            a->act[3] = func_001ADEF0(1) & 7;
        }
    }
}

/* State handler for an actor that goes for a target: step 0 hides it and starts its record, step 1 waits for the flag at 0xC48 and then copies the value at 0x542 to 0x540, and
   step 2 counts down the timer at 0xE and then either switches to action 2 (when the target is in a usable state) or to action 1. */
void update_target_approach_state(ActorD *a) {
    ActorD *t = a->target;
    s16 left;
    u8 slot;

    if (t != NULL) {
        a->unkBBC.byte[1] = 1;
        a->unkC9E = 1;
        a->unk32 = 0xFF;
        a->unkCB0 |= 0x301;
        switch (a->act[1]) {
        case 0:
            a->act[1]++;
            a->visible = 0;
            a->unk540 = 0;
            func_006050D0(a);
            a->unkC48 = 0;
            slot = a->unkBB0;
            D_0071A05A[slot * 0x60] = 0;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 0x32, slot);
            break;
        case 1:
            if (a->unkC48 != 0) {
                a->act[1]++;
                a->unk540 = a->unk542;
                conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 8);
            }
            break;
        case 2:
            left = a->unkE - 1;
            a->unkE = left;
            if (left < 0) {
                if (Thing_PickTarget(a, 0xFA) != 0) {
                    if (t != NULL && !(t->unkBB8.word & 0x8DC8)) {
                        save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(a, 2, 2);
                        break;
                    }
                }
                save_actor_60bd20_previous_state_and_reset_seed_transition_candidate(a, 1, 0);
            }
            break;
        }
    }
}

/* Picks the actor's next action from the interaction response code for its target: code 1 walks (action 1 step 6 or 7 by chance), code 3 attacks when the target can be hit and
   a roll succeeds, else walks (steps 5 and 4), code 4 attacks, anything else walks (step 4). Returns the code, or 0 without a target. */
s32 choose_response_action(ActorD *a) {
    ActorD *t = a->target;
    s32 code;

    if (t == NULL) {
        return 0;
    }
    a->act[2] = 0;
    a->act[3] = 0;
    code = (s8)select_interaction_response_code_from_actor_policy_and_contact_candidate(a, 0x2AA8, 0x19, a->unkBD8);
    switch (code) {
    case 1:
        a->act[0] = 1;
        if ((func_001ADEF0(1) & 0xF) < 0xA) {
            a->act[1] = 6;
        } else {
            a->act[1] = 7;
        }
        break;
    case 3:
        if ((func_001ADEF0(1) & 0xF) < 0xA && !(t->unkBB8.word & 0x8DC8) && a->unkBFC != 2) {
            func_0062DDA0(a);
        } else if (a->unkBEC <= a->unkBD4) {
            a->act[0] = 1;
            a->act[1] = 5;
        } else {
            a->act[0] = 1;
            a->act[1] = 4;
        }
        break;
    case 4:
        func_0062DDA0(a);
        break;
    default:
        a->act[0] = 1;
        a->act[1] = 4;
        break;
    }
    return code;
}

/* Control chain for a standing state: zone and obstacle checks first, then the button flags choose action 1 step 0x59 (flags 0x440), 0x5A (flag 0x10 with 2 of the second word)
   or 0x4A (second flag 2 clear), after a turn check; returns 1 when it switched action. */
s32 func_006222E0(ActorD *a) {
    if (a->type == 0 && Char_CheckObstacle(a) != 0) {
        return 1;
    }
    if (a->type == 0 && Char_CheckZonesAndIdle(a) != 0) {
        return 1;
    }
    if (!(a->unkBB8.word & 0x28) && (a->unkF88 & 0x440)) {
        a->act[0] = 1;
        a->act[1] = 0x59;
        a->act[2] = 0;
        a->act[3] = 0;
        Char_SaveStart(a);
        return 1;
    }
    if ((a->unkF88 & 0x10) && (a->unkF90 & 2)) {
        a->act[0] = 1;
        a->act[1] = 0x5A;
        a->act[2] = 0;
        a->act[3] = 0;
        Char_SaveStart(a);
        return 1;
    }
    if (a->type == 0 && Char_CheckTurn(a, 1) != 0) {
        return 1;
    }
    if (!(a->unkF90 & 2)) {
        a->act[0] = 1;
        a->act[1] = 0x4A;
        a->act[2] = 0;
        a->act[3] = 0;
        Char_SaveStart(a);
        return 1;
    }
    return 0;
}

/* The same control chain with a different order: step 0x4A before the turn check and step 0x53 (phase 1) when flag 2 of the second word is set. */
s32 func_00622430(ActorD *a) {
    if (a->type == 0 && Char_CheckObstacle(a) != 0) {
        return 1;
    }
    if (a->type == 0 && Char_CheckZonesAndIdle(a) != 0) {
        return 1;
    }
    if (!(a->unkBB8.word & 0x28) && (a->unkF88 & 0x440)) {
        a->act[0] = 1;
        a->act[1] = 0x59;
        a->act[2] = 0;
        a->act[3] = 0;
        Char_SaveStart(a);
        return 1;
    }
    if (!(a->unkF90 & 2)) {
        a->act[0] = 1;
        a->act[1] = 0x4A;
        a->act[2] = 0;
        a->act[3] = 0;
        Char_SaveStart(a);
        return 1;
    }
    if (a->type == 0 && Char_CheckTurn(a, 1) != 0) {
        return 1;
    }
    if (a->unkF90 & 2) {
        a->act[0] = 1;
        a->act[1] = 0x53;
        a->act[2] = 1;
        a->act[3] = 0;
        Char_SaveStart(a);
        return 1;
    }
    return 0;
}

/* Reads the byte at 0xB4C (1 or 2) into the variant byte and clears it, drops the variant when the byte at 0xB4D differs from the one at 0xDAB, and in phases 1 and 2 either ends
   in phase 3 (variant 1) or restarts the actor in action 1 with motion 0x2050 when its countdown at 0xC has run out or the variant is 2. Returns 1 when it switched. */
s32 func_00621630(ActorD *a) {
    switch (a->unkB4C) {
    case 1:
        a->act[3] = 1;
        break;
    case 2:
        a->act[3] = 2;
        break;
    }
    a->unkB4C = 0;
    if (a->unkB4D != a->unkDAB) {
        a->act[3] = 0;
    }
    switch (a->act[2]) {
    case 1:
    case 2:
        if (a->act[3] == 1) {
            a->act[2] = 3;
            serialize_actor_state_message_candidate(a, 1);
            return 1;
        }
        if (a->unkC != 0) {
            a->unkC--;
        }
        if (a->unkC == 0 || a->act[3] == 2) {
            a->unk54B = 0;
            a->unk544 &= ~1;
            a->act[0] = 1;
            a->act[1] = 0;
            a->act[2] = 1;
            a->act[3] = 0;
            Char_SaveStart(a);
            Char_StartMotion(a, 0x2050, 0.0f, 10.0f);
            activate_actor_animation_track_banks(a);
            return 1;
        }
        break;
    }
    return 0;
}

/* Per-frame update of an actor: saves its position and rotation, clears its transient flags, updates its target relation and timers, runs the handler of its current action, then
   moves it by its displacement and records the changes for the network. */
void update_actor_frame(ActorD *a) {
    s32 r;

    *(Vec3 *)a->prevPos = *(Vec3 *)a->pos;
    *(Rot4 *)a->prevRot = *(Rot4 *)a->rot;
    a->unk546 = 0x14;
    a->unkBBC.byte[1] = 0;
    a->unkC9E = 0;
    a->unk32 = 0;
    a->unkC54 = 0;
    a->unkCB0 &= ~0x100;
    Thing_UpdateTargetRelation(a, a->target);
    decrement_actor_c2e_timer(a);
    if (a->unk13F != 0) {
        r = func_005DD8A0(a) & 0xFF;
        if (r != 0) {
            if (r == 1) {
                func_005DD730(a);
            }
            conditionally_encode_actor_action_and_flush_changed_record_candidate(a, 2);
        }
    }
    if (a->unk540 <= 0) {
        a->unkCB0 |= 0x201;
    } else {
        a->unkCB0 &= ~0x201;
    }
    a->unkC46 = a->unkBB8.byte[3];
    D_0071CAF0[a->act[0]](a);
    func_005E48F0(a);
    if (a->unkC9E == 0) {
        build_rotated_actor_displacement_candidate_0062CA30(a);
    }
    func_00577870(a, D_0071CB80, &a->unkCF0);
    conditionally_encode_actor_action_and_flush_changed_record_candidate(a, (s8)a->unkC54);
}

/* Draws the scene's message text line by line, each line centred on a 640 pixel wide screen starting at y = 0x90, with a dim backdrop behind it. */
void draw_scene_message(void) {
    char line[0x100];
    s32 len;
    s32 y;
    s32 n;
    s32 x;
    char *text;
    s32 c;

    flSetRenderState(0x6C, 0);
    func_005D1B20(D_0071B8A8, 1, 0x30000060, 0);
    func_005D1B20(D_0071C280, 1, -1, 0);
    func_006C8F70();
    flSetRenderState(0x6C, 0);
    func_005D1B20(D_0071B8A8, 1, 0, 0);
    func_005D1B20(D_0071C28C, 0x15, -1, 0);
    set_active_font_draw_order_word78(-2);
    set_active_font_packed_rgba(0x80808080);
    set_font_line_and_advance_size(0x14);
    set_active_font_palette_index_word(0);
    y = 0x90;
    text = decode_scene_message_text(D_24B0F0->unk214);
    len = 0;
    while ((c = *text) != 0) {
        if (c == 0xA) {
            line[len] = 0;
            n = strlen(line);
            x = 0x280 - n * 10;
            set_active_font_cursor_xy(x / 2, y);
            func_001B43C0(line);
            y += 0x18;
            len = 0;
        } else {
            line[len] = c;
            len++;
        }
        text++;
    }
}

/* For an actor whose slot has its pending flag set and that is not in action 1 step 9 or 0xA: hides it and, when it belongs to the local player, counts down the timer at 0x12;
   when that runs out it either picks a target and starts action 1 step 0xA or rearms the timer (180 ticks scaled by D_24B1D0). */
void func_00630260(ActorD *a) {
    u8 slot = a->unkBB0;
    s16 left;

    if (D_0071A069[slot * 0x60] != 0) {
        if (a->act[0] == 1) {
            if (a->act[1] == 9 || a->act[1] == 0xA) {
                return;
            }
        }
        a->visible = 0;
        a->unk32 = 0xFF;
        if (D_004912BD[0] == get_first_room_owner(a->unk1E2)) {
            left = a->unk12 - 1;
            a->unk12 = left;
            if (left < 0) {
                if (Thing_PickTarget(a, 0xFA) != 0) {
                    func_006290E0(a, 1, 0xA);
                    return;
                }
                a->unk12 = 0xB4 / D_24B1D0;
            }
        }
    }
}

/* Takes a resource (item) out of one of the auxiliary banks for an actor of type 0: mode 0 only works for the local player's actor and mode 1 only for the others (returns -1
   otherwise); the bank is regrouped and, except for mode 1, the removal is recorded in the actor. Returns the removed entry. */
s8 remove_bank_item(ActorD *a, u8 mode, s8 bank, s8 id) {
    s8 result;
    s32 index;

    if (a->type != 0) {
        return -1;
    }
    switch (mode) {
    case 0:
        if (a->kind != D_004912BD[0]) {
            return -1;
        }
        break;
    case 1:
        if (a->kind == D_004912BD[0]) {
            return -1;
        }
        break;
    }
    index = bank - 1;
    result = remove_resource_id_and_regroup_auxiliary_list_candidate(index, id);
    regroup_active_auxiliary_resource_list_and_return_count_candidate(index);
    if (mode == 1) {
        return result;
    }
    a->unkD96 |= 0x4000;
    a->unkDA6 = id;
    a->unkDA7 = bank;
    return result;
}

/* In action 5 with the flag 0x800000 set, makes the actor ready to use its held item (adds 0x440 to the second word for a player actor in a game) and, when the item's table
   entry allows it and the item type is wanted, sets the high bit of the byte at 0xCE5 and returns 1. */
s32 ready_held_item_use(ActorD *a) {
    s32 item;
    s32 flags;

    if (a->act[0] != 5) {
        return 0;
    }
    if (!(a->unkBBC.word & 0x800000)) {
        return 0;
    }
    if (a->type == 0 && is_idle() == 1 && a->unkBB4 != 0 && (a->unkBBC.word & 0x800000)) {
        a->unkF90 |= 0x440;
    }
    if (a->unkF90 & 0x440) {
        item = a->unkC8C;
        if (item != 0) {
            flags = *(s32 *)D_006E5940[a->unkCB8];
            if (flags & 0x800) {
                if (flags & 0x400000) {
                    return 0;
                }
                if (D_003967F4[(u8)item][0] != 0) {
                    *(s8 *)&a->unkCE5 |= ~0x7F;
                    return 1;
                }
            }
        }
    }
    return 0;
}

/* Kills the local player's actor (or the first one when the session is idle): drops what it holds, sets action 4 step 7 with the dead status flags and sends its state; with
   `restore` set it puts back the health, status flags, action and kind it had before. */
void kill_player_actor(s32 restore) {
    ActorD *p;
    s32 flags;
    s16 hp;
    u8 kind;
    u8 act0;
    u8 act1;
    u8 act2;
    u8 act3;

    if (is_idle() == 1) {
        p = &D_00476DD0[0];
    } else {
        p = &D_00476DD0[D_004912BD[0]];
    }
    *(s8 *)0x491347 = 1;
    clear_gameplay_ui_owner_gate_and_close_candidate();
    func_0034B7D0(0x26, 0, 0);
    if (restore == 1) {
        hp = p->unk540;
        flags = p->unkBB8.word;
        act0 = p->act[0];
        act1 = p->act[1];
        act2 = p->act[2];
        act3 = p->act[3];
        kind = p->unk54B;
    }
    p->unkBB8.word |= 0x10000;
    p->unk540 = 0;
    p->unkBB8.word |= 0x140;
    p->unkD96 = 0;
    Char_DropHeldItems(p, 0);
    p->unk54B = 0xA0;
    p->act[0] = 4;
    p->act[1] = 7;
    p->act[2] = 0;
    p->act[3] = 0;
    Char_SaveStart(p);
    p->unkBB8.word |= 0x400000;
    send_local_player_actor_full_or_auxiliary_state_event_candidate(p, 1);
    if (p->unkD96 != 0) {
        send_local_player_actor_full_or_auxiliary_state_event_candidate(p, 7);
        p->unkD96 = 0;
    }
    if (restore == 1) {
        p->unk540 = hp;
        p->unkBB8.word = flags;
        p->act[0] = act0;
        p->act[1] = act1;
        p->act[2] = act2;
        p->act[3] = act3;
        p->unk54B = kind;
    }
}


/* Ends a walking state: while the second flag word does not have bit 1 set, picks a row by the actor's kind (0x54B) and, when flag 8 or 4 is held, switches to the action step
   in that row's table (D_0071EB32 for flag 8, D_0071EB34 for flag 4); with neither held it leaves the phase (0xFF) and returns 1. */
s32 leave_walk_state(ActorD *a) {
    s32 flags = a->unkF90;
    u8 row;

    if (!(flags & 2)) {
        switch (a->unk54B) {
        case 3:
        case 1:
        case 2:
            row = 0;
            break;
        case 0x2E:
        case 0x2F:
            row = 2;
            break;
        case 0x22:
        case 0x24:
        case 0x23:
            row = 1;
            break;
        default:
            row = 0;
            break;
        }
        if (flags & 8) {
            a->act[0] = 1;
            a->act[1] = D_0071EB32[row][0];
            a->act[2] = 0;
            a->act[3] = 0;
            Char_SaveStart(a);
            return 1;
        }
        if (flags & 4) {
            a->act[0] = 1;
            a->act[1] = D_0071EB34[row][0];
            a->act[2] = 0;
            a->act[3] = 0;
            Char_SaveStart(a);
            return 1;
        }
        a->act[2] = 0xFF;
        return 1;
    }
    return 0;
}

/* Marks that a player has the record's item: looks up its slot by name and, for the local player sets bit 0 of the slot's byte, for any other player the first free bit above it;
   in an idle session it only raises the flag at 0x4912DE. */
void mark_player_has_item(s32 player, u16 *rec) {
    char name[0x80];
    s32 slot;
    s32 bit;

    if (is_idle() == 1) {
        *(s8 *)0x4912DE = 1;
        return;
    }
    sprintf(name, D_00751F90, rec[1], rec[2]);
    slot = func_006B4BC0(rec[0], name);
    if (slot >= 0) {
        if ((player & 0xFF) == D_004912BD[0]) {
            D_00755BA0[slot] |= 1;
            return;
        }
        for (bit = 1; bit < D_24AFCC; bit++) {
            if (!(D_00755BA0[slot] & (1 << bit))) {
                D_00755BA0[slot] |= 1 << bit;
                return;
            }
        }
    }
}

/* Draws the scene's backdrop sprite with the cached texture 0x2600 and its render states; in a game session with one of the two flags at 0x491346 and 0x491347 clear it also
   reads a status byte (the read has no effect). */
void draw_scene_backdrop(void) {
    s32 tex = rescache_lookup_current(0x2600);

    if (tex != 0) {
        set_palette_entry_opaque(0);
        initialize_render_state_if_flag_clear();
        flSetRenderState(0xD, 0);
        flSetRenderState(0x5F, 5);
        flSetRenderState(0x60, 0);
        flSetRenderState(0x63, 0);
        flSetRenderState(0x6C, 0);
        admit_texture_palette_residency(1, (u32 *)&tex);
        flSetRenderState(4, tex);
        publish_combined_render_mode(4, 5);
        emit_textured_sprite_from_desc(D_0071C390);
        if (get_session_mode_byte() == 1 && (*(s8 *)0x491346 == 0 || *(s8 *)0x491347 == 0)) {
            (void)*(volatile s8 *)0x86BD53; /* match: the original reads this byte and drops it */
        }
    }
}

/* Finds the map cell under the actor and returns its row of the cell table (D_00395720) when the actor's height is within 90 units of the cell's floor, otherwise NULL. */
void *func_0063E290(ActorD *a) {
    s32 cell[2];
    s32 row;
    f32 base;

    if ((s8)world_position_to_grid_cell(cell, a->pos) == 0) {
        return NULL;
    }
    row = (s8)func_0068B020(cell[0], cell[1]);
    if (row <= 0) {
        return NULL;
    }
    base = *(f32 *)D_396E1C[row];
    if (!(a->pos[1] <= 90.0f + base)) {
        return NULL;
    }
    if (a->pos[1] + 90.0f < base) {
        return NULL;
    }
    return D_00395720[row];
}

/* Action-state handler: marks the actor busy, copies the slot's saved value from D_0071A073 to D_0071A054 and starts its animation (step 0), waits for the slot's ready byte and
   sets a countdown of 30 ticks times the slot's wait value (step 1), then plays the animation until the countdown ends and switches to action 7 step 2 (step 2). */
void update_item_wait_state(ActorD *a) {
    s16 left;
    u8 slot;

    a->unk546 = 5;
    a->unkBBC.byte[1] = 1;
    a->unk32 = 0xFF;
    a->unkCB0 |= 0x209;
    switch (a->act[2]) {
    case 0:
        a->act[2]++;
        a->unkBB8.byte[3] = 0;
        a->visible = 0;
        slot = a->unkBB0;
        D_0071A054[slot * 0x60] = D_0071A073[slot * 0x60];
        func_005E94F0(a, 0, 0);
        activate_actor_animation_track_banks(a);
        break;
    case 1:
        slot = a->unkBB0;
        if (D_0071A05E[slot * 0x60] != 0) {
            a->act[2]++;
            slot = a->unkBB0;
            a->unkE = (s16)D_0071A071[slot * 0x60] * 0x1E;
            func_00615D30(a, 1, slot);
        }
        break;
    case 2:
        tick_actor_animation_tracks_candidate(a, 1.0f);
        left = a->unkE - 1;
        a->unkE = left;
        if (left <= 0) {
            a->act[0] = 7;
            a->act[1] = 2;
            a->act[2] = 0;
            a->act[3] = 0;
        }
        break;
    }
}

/* Action-state handler like update_item_wait_state: waits for the slot's ready byte and sets the countdown (step 0), counts it down and then shows the actor and requests the 0xD pose
   (step 1), and plays the animation until it ends before moving to action 1 (step 2; it also clears the 0x54F byte again past 400 units). */
void update_item_wait_state_b(ActorD *a) {
    s16 left;
    u8 slot;

    a->unk546 = 5;
    a->unkBBC.byte[1] = 1;
    a->unk32 = 0xFF;
    a->unkCB0 |= 0x209;
    switch (a->act[2]) {
    case 0:
        a->visible = 0;
        a->unk54F = 0;
        slot = a->unkBB0;
        if (D_0071A05E[slot * 0x60] != 0) {
            a->act[2]++;
            slot = a->unkBB0;
            a->unkE = (s16)D_0071A071[slot * 0x60] * 0x1E;
            func_00615D30(a, 1, slot);
        }
        break;
    case 1:
        left = a->unkE - 1;
        a->unkE = left;
        if (left <= 0) {
            a->act[2]++;
            a->visible = 1;
            a->unkC = 0;
            func_005E94F0(a, 0xD, 0);
            break;
        }
        break;
    case 2:
        if (tick_actor_animation_tracks_candidate(a, 1.0f) > 0) {
            func_005E90D0(a, 1, 0);
            break;
        }
        if (!(a->unk1E4 < 400.0f)) {
            a->unk54F = 1;
        }
        break;
    }
}

/* Saves the actor's action and step, restarts it in action 1 and, when the saved step is 0 to 3 and it was in action 1, picks the new step at random (0 to 3); a saved step 5 of
   action 1 becomes phase 0xA. Then it runs func_0062E560 and sets the 0xC54 byte to 7. */
void reroll_actor_step(ActorD *a) {
    a->unkBFC = a->act[0];
    a->unkBFD = a->act[1];
    a->act[0] = 1;
    a->act[2] = 0;
    a->act[3] = 0;
    if (a->act[0] == 1 && a->act[1] >= 0 && a->act[1] < 4) {
        switch (func_001ADEF0(1) & 0xF) {
        case 0:
            a->act[1] = 0;
            break;
        case 1:
            a->act[1] = 1;
            break;
        case 2:
            a->act[1] = 3;
            break;
        default:
            a->act[1] = 2;
            break;
        }
    } else {
        a->act[1] = 0;
    }
    if (a->unkBFC == 1) {
        if (a->unkBFD == 5) {
            a->act[2] = 0xA;
        }
    }
    func_0062E560(a);
    a->unkC54 = 7;
}

/* Goes through the list of render works: for each visible one whose owner (if any) is drawn, queues it by its flags: with 0x8000 and 0x2000 it queues its children, with 0x8000
   alone it queues the work itself at its position (moved by the record it follows), and without 0x8000 it runs func_348F60 when the position is on screen. */
void queue_render_works(void) {
    RenderWork *rw;
    ActorD *owner;

    rw = D_24AF90;
    if (rw != NULL) {
        f32 pos[4];
        f32 *py = &pos[1];
        f32 *pz = &pos[2];
        f32 *pw = &pos[3];

        do {
            owner = rw->owner;
            if ((owner == NULL || owner->unk198 != 0) && rw->active != 0 && rw->visible != 0) {
                if (rw->flags & 0x8000) {
                    if (rw->flags & 0x2000) {
                        queue_render_children(rw);
                    } else {
                        pos[0] = rw->pos[0];
                        *py = rw->pos[1];
                        *pz = rw->pos[2];
                        *pw = 1.0f;
                        if (rw->unk1F0 != NULL) {
                            pos[0] += rw->unk1F0->pos[0];
                            *py += rw->unk1F0->pos[1];
                            *pz += rw->unk1F0->pos[2];
                        }
                        enqueue_callback_work_by_camera_distance(func_00343330, rw, pos);
                    }
                } else if (func_34A250(rw->pos) == 1) {
                    func_348F60(rw);
                }
            }
            rw = rw->next;
        } while (rw != NULL);
    }
}
