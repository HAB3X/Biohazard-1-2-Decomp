/* GAME.BIN: actor gauges, poses and item objects from 0x5C0000 up. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "enemy.h"
#include "effect.h"
#include "item.h"
#include "options.h"
void func_3404F0(f32 *out, f32 *a, f32 *b);
s32 ItemSlot_GetClass(s32 i);
void insert_or_replace_bounded_position_record_by_byte_id_candidate(void *rec, s32 room, s32 kind);
s32 is_idle(void);
u16 func_001ADEF0(s32 n);
Obj250L *create_child_render_work_with_default_callback_tail_adapter_candidate(Mat44 *m, f32 *ofs, s32 mask, s32 id, s32 variant, s32 flags);
s32 Char_CheckZonesAndIdle(DrawObjFull *o);
void request_mode2_spk_text_with_sixty_lifetime_and_priority_one(s32 id);
void func_00620530(Obj250L *e);
void ItemSlot_RemoveObj(s32 i);
s32 shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, s32 *kind);

extern u8 D_006DE490[];
extern f32 D_006E6C50[];
extern u16 D_003967F8[][30];
extern u8 D_003967D1[][60];
extern f32 D_003967D8[][15];
extern f32 D_003967E0[][15];
extern u8 D_0048BF7D[];
extern EnemySet D_0071A030[];
extern u32 D_006E6C70[];

/* The integer count of virus points a percentage of the character's full gauge is worth, plus 5. */
s32 actor_gauge_threshold(DrawObjFull *o, f32 percent) {
    return (u32)(percent / 100.0f * (f32)D_006E6C70[o->unkB98]) + 5;
}

typedef struct {
    s16 a[4];
} Angles;

/* Copies the position and angles of an actor to another one, counts the copy, and refreshes the destination's entry in the enemy set table with its position. */
void copy_actor_pose_to_snapshot(DrawObjFull *src, DrawObjFull *dst) {
    EnemySet *set;

    dst->act[1]++;
    *(Vec3 *)dst->unk38 = *(Vec3 *)src->unk38;
    *(Angles *)&dst->unk90 = *(Angles *)&src->unk90;
    set = &D_0071A030[dst->unkB98];
    set->pos[0] = dst->unk38[0];
    set->pos[1] = dst->unk38[0];
    set->pos[2] = dst->unk38[0];
}

/* A turn counter: half of the angle plus a scaled step (the tenth of the first value kept between 1 and 100, doubled, times the negated second value), never below 1. */
s16 derive_positive_counter(f32 base, f32 factor, s16 angle) {
    s16 counter;

    base /= 10.0f;
    if (base < 1.0f) {
        base = 1.0f;
    }
    if (base > 100.0f) {
        base = 100.0f;
    }
    counter = (s16)(2.0f * base * -factor);
    counter += angle / 2;
    if (counter <= 0) {
        counter = 1;
    }
    return counter;
}

/* Publishes the position of an item that nobody holds (class not 0, no owner) so the map can show it. */
void publish_unowned_item_position(void *unused, s32 slot) {
    ItemPosition rec;
    s32 kind = (s8)ItemSlot_GetClass(slot);

    if (kind != 0) {
        if (D_003967F8[(u8)slot][0] == 0) {
            rec.slot = slot;
            rec.kind = (s8)kind - 1;
            rec.room = D_003967D1[(u8)slot][0];
            rec.x = D_003967D8[(u8)slot][0];
            rec.z = D_003967E0[(u8)slot][0];
            insert_or_replace_bounded_position_record_by_byte_id_candidate(&rec, D_003967D1[(u8)slot][0], kind);
        }
    }
}

/* Sets or clears flag 0x800000 of a computer-controlled partner at random, with the chance (in percent) the character table gives; every other actor always gets the flag. */
void choose_actor_gauge_flag(DrawObjFull *o) {
    if (o->type == 0 && is_idle() == 1 && o->isNpc != 0) {
        if ((f32)(func_001ADEF0(1) % 100) < D_006E6C50[o->unkB98]) {
            o->unkBA4 |= 0x800000;
        } else {
            o->unkBA4 &= ~0x800000;
        }
        return;
    }
    o->unkBA4 |= 0x800000;
}

/* In its third step an actor either gains 15 on its gauge (up to 100) and says line 0x16, or loses the gauge and says line 0x17, on a coin flip; returns 1 when the zone and idle check ends the state at once. */
s32 roll_gauge_boost_or_reset(DrawObjFull *o) {
    u8 boost;

    if (o->type == 0 && Char_CheckZonesAndIdle(o) != 0) {
        return 1;
    }
    switch (o->act[2]) {
    case 3:
        boost = !(func_001ADEF0(1) & 1);
        if (boost) {
            o->unkBB0 += 15.0f;
            if (o->unkBB0 > 100.0f) {
                o->unkBB0 = 100.0f;
            }
        } else {
            o->unkBB0 = 0.0f;
        }
        if (boost) {
            request_mode2_spk_text_with_sixty_lifetime_and_priority_one(0x16);
        } else {
            request_mode2_spk_text_with_sixty_lifetime_and_priority_one(0x17);
        }
        break;
    }
    return 0;
}

/* Update of an effect that copies the matrix and position of the effect it follows while that one is alive and of kind 0xF, adding effect 0x10 at the followed position each frame; otherwise it ends. */
void follow_parent_and_emit_effect10(Obj250L *e) {
    Obj250L *parent;

    switch (e->unk8[0]) {
    case 0:
        e->unk8[0] = 1;
        e->unk1 = 1;
    case 1:
        parent = e->target;
        if (parent->unk0 == 0 || parent->unk4 != 0xF) {
            e->unk8[0] = 2;
            e->unk1 = 0;
            return;
        }
        e->unk50 = parent->unk50;
        e->unk50.m[3][0] = parent->pos.x;
        e->unk50.m[3][1] = parent->pos.y;
        e->unk50.m[3][2] = parent->pos.z;
        create_child_render_work_with_default_callback_tail_adapter_candidate(0, &parent->pos.x, D_006DE490[0], 0x10, -1, 0x1A193);
        return;
    default:
    case 2:
        func_00620530(e);
        return;
    }
}

/* Removes the room object of an item slot on behalf of an actor: mode 0 only when the actor is the local player, mode 1 only when it is not (any other mode always); then, unless the mode is 1, notes the slot and the 0x800 flag in the actor's item action. Returns 1, or -1 when the mode refused. */
s32 remove_item_object_for_actor(DrawObjFull *o, u8 mode, s32 slot) {
    if (o->type != 1) {
        switch (mode) {
        case 0:
            if (o->kind != D_0048BF7D[0]) {
                return -1;
            }
            break;
        case 1:
            if (o->kind == D_0048BF7D[0]) {
                return -1;
            }
            break;
        }
    }
    ItemSlot_RemoveObj(slot);
    if (mode == 1) {
        return 1;
    }
    o->unkD92 |= 0x800;
    o->unkDA2 = slot;
    return 1;
}

/* The direction an actor leans on its support. */
typedef struct {
    u8 pad0[VER(0xD00, 0xD18)];
    f32 lean[3];
} LeanView;

/* Puts an actor on the surface under it: traces from its position along its support direction (100 units sideways, 1 up or down) and, when the hit surface is solid, moves the actor to the hit plus its support direction and makes that its previous position too. */
void snap_actor_to_support(DrawObjFull *o) {
    s32 kind;
    f32 hit[3];
    f32 normal[3];
    LeanView *v = (LeanView *)o;
    f32 end[3];

    end[0] = o->unk38[0] - 100.0f * v->lean[0];
    end[1] = o->unk38[1] - v->lean[1];
    end[2] = o->unk38[2] - 100.0f * v->lean[2];
    if (shorten_segment_endpoint_across_grid_lists_and_global_list_copy_contact_type_candidate(o->unk38, end, hit, normal, -1, 0, &kind) != 0) {
        if ((kind & 1) && (kind & 0x100000)) {
            func_3404F0(o->unk38, hit, v->lean);
            *(Vec3 *)o->unk44 = *(Vec3 *)o->unk38;
        }
    }
}
