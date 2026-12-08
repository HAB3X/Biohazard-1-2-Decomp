/* GAME.BIN (File 1): actor state, sound and item routines. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "options.h"

/* The members of an actor that object.h does not name yet: its alignment mode and alignment quaternion. */
typedef struct {
    u8 pad0[0x38];
    f32 pos[3];
    u8 pad44[VER(0xBA3, 0xBBB) - 0x44];
    u8 alignMode;
    u8 padBA4[VER(0xD00, 0xD18) - VER(0xBA4, 0xBBC)];
    f32 alignQuat[4];
} HeadingView;

/* The members of an actor that object.h does not name yet: the head-look bytes at 0xBE8. */
typedef struct {
    u8 pad0[0xBE8];
    u8 unkBE8;
    u8 unkBE9;
} LookView;

typedef struct {
    u32 flags;
    u8 unk4[0x40];
} ActionWeaponRow;

/* The members of an actor that object.h does not name yet: the signed flag byte at 0xCDD. */
typedef struct {
    u8 pad0[0xCDD];
    s8 unkCDD;
} FlagView;

/* The members of an actor that object.h does not name yet: its fade flags and the record byte it mirrors. */
typedef struct {
    u8 pad0[0x32];
    u8 unk32;
    u8 pad33[VER(0xC2B, 0xC48) - 0x33];
    s8 unkC2B;
    u8 padC2C[VER(0xC94, 0xCB0) - VER(0xC2C, 0xC49)];
    u32 flags;
} FadeView;

/* The members of an actor that object.h does not name yet: its alignment mode. */
typedef struct {
    u8 pad0[VER(0xBA3, 0xBBB)];
    u8 alignMode;
} ModeView;

/* The member of an actor that object.h does not name yet: the hit height class at 0x140. */
typedef struct {
    u8 pad0[0x140];
    s8 heightClass;
} HitView;

extern Vec3 D_006DBD80;
extern Vec3 D_006DBD90;
extern Npc *D_0023BE04;
extern s16 D_23AAE0[4];
extern ActionWeaponRow D_006E5940[];
extern s16 D_003967F4[][0x1E];
extern u8 D_00389695[];
extern s32 D_0038965C[];
extern u8 D_0023BF7C;
extern u8 D_0071A000[][0x60];

void activate_actor_animation_track_banks(DrawObjFull *o);
void build_direction_pair_quaternion_from_normalized_sum_candidate(f32 *a, f32 *b, f32 *q);
void Char_SaveStart(DrawObjFull *o);
f32 Coll_GetFloorHeight(const f32 *p, u8 *kind, s32 want);
void conditionally_encode_actor_action_and_flush_changed_record_candidate(DrawObjFull *o, s32 a);
void flQuatCnv(f32 *q, f32 *m);
void flvecApplyMat33_2(f32 *v, f32 *m);
void func_00340410(f32 *out, f32 *a, f32 *b);
s32 func_00346C50(f32 *a, f32 *b);
s32 func_005436F0(void *p);
s8 func_00581A00(s32 item, DrawObjFull *o);
void func_006290E0(DrawObjFull *o, s32 a, s32 b);
f32 func_3400C0(s32 angle);
f32 func_340100(s32 angle);
s32 is_idle(void);
void quaternion_xyzw_multiply(f32 *a, f32 *b, f32 *out);
void request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(DrawObjFull *t, s32 motion, f32 start);
void request_class1_actor_sound(void *o, s32 id, s32 flag);
void request_actor_sound_or_class1_remap(DrawObjFull *o, s32 n);
void request_spatial_actor_sound_bank12(DrawObjFull *o, s32 a, s32 b);
u16 Thing_GetPlayerDirection(DrawObjFull *o, s8 p);
s8 tick_actor_animation_tracks_candidate(DrawObjFull *o, f32 speed);

/* Returns the heading from the actor to the target: in world coordinates for alignment mode 0, or in the frame turned by the actor's alignment quaternion, with an extra turn for mode 2. */
s16 heading_to_target_aligned_turned(HeadingView *v, f32 *target) {
    Vec3 rel;
    Vec3 origin = {0};
    Vec3 b = D_006DBD80;
    Vec3 a = D_006DBD90;
    f32 m[16];
    f32 q2[4];
    f32 q1[4];
    f32 q0[4];
    s16 r;

    switch (v->alignMode) {
    case 0:
        r = func_00346C50(v->pos, target);
        break;
    case 1:
        build_direction_pair_quaternion_from_normalized_sum_candidate(v->alignQuat, &b.x, q0);
        flQuatCnv(q0, m);
        func_00340410(&rel.x, target, v->pos);
        flvecApplyMat33_2(&rel.x, m);
        r = func_00346C50(&origin.x, &rel.x);
        break;
    case 2:
        build_direction_pair_quaternion_from_normalized_sum_candidate(&a.x, v->alignQuat, q2);
        build_direction_pair_quaternion_from_normalized_sum_candidate(v->alignQuat, &b.x, q1);
        quaternion_xyzw_multiply(q2, q1, q0);
        flQuatCnv(q0, m);
        func_00340410(&rel.x, target, v->pos);
        flvecApplyMat33_2(&rel.x, m);
        r = func_00346C50(&origin.x, &rel.x);
        break;
    }
    return r;
}

/* Finds the NPC whose model matches this effect's slot, then replays sound 5 on it every 120 frames until the NPC leaves or reaches state 7 or 4. */
void repeat_npc_sound(Obj250L *e) {
    Npc *npc;

    switch (e->unk8[0]) {
    case 0:
        e->unkC = 0;
        e->unkE = 0;
        e->unk4 = 0;
        for (npc = D_0023BE04; npc != NULL; npc = npc->next) {
            if (npc->active != 0 && npc->unkBB4 == D_23AAE0[e->unk4]) {
                e->unk8[0]++;
                e->target = npc;
                return;
            }
        }
        return;
    case 1:
        npc = e->target;
        if (npc->active == 0 || npc->unkFCF == 7 || npc->unkFCF == 4) {
            e->unk8[0] = 2;
            break;
        }
        if (--e->unkC < 0) {
            e->unkC = 0x78;
            request_class1_actor_sound(npc, 5, 2);
        }
        break;
    case 2:
        func_005436F0(e);
        break;
    }
}

/* Returns 1 when the floor 60 units ahead, toward the target's direction, is more than 20 units below the actor. */
s8 test_floor_drops_toward_target(DrawObjFull *o) {
    f32 probe[3];
    u8 kind;
    s32 angle;

    angle = (s16)Thing_GetPlayerDirection(o, ((DrawObjFull *)o->unk24)->kind);
    if (((LookView *)o)->unkBE8 == 3 && ((LookView *)o)->unkBE9 == 4) {
        angle = (s16)(angle + 0x4000);
    } else if (o->act[0] == 2 && o->act[1] == 2) {
        angle = (s16)(angle + 0x4000);
    }
    probe[0] = o->unk38[0] + 60.0f * func_3400C0(angle);
    probe[1] = o->unk38[1];
    probe[2] = o->unk38[2] + 60.0f * func_340100(angle);
    probe[1] = Coll_GetFloorHeight(probe, &kind, 0xFF);
    if (probe[1] < o->unk38[1] - 20.0f) {
        return 1;
    }
    return 0;
}

/* While in action 5, presses the 0x440 buttons for a computer-controlled partner, and when the held item's row allows it sets the 0x80 bit of unkCDD and returns 1. */
s32 ready_held_item_use(DrawObjFull *o) {
    s32 item;

    if (o->act[0] != 5) {
        return 0;
    }
    if (!(o->unkBA4 & 0x800000)) {
        return 0;
    }
    if (o->type == 0 && is_idle() == 1 && o->isNpc != 0 && (o->unkBA4 & 0x800000)) {
        o->ctrl.cur |= 0x440;
    }
    if (o->ctrl.cur & 0x440) {
        item = o->unkC7C;
        if (item != 0 && (D_006E5940[(u16)o->unkCA8].flags & 0x800) && D_003967F4[(u8)item][0] != 0) {
            ((FlagView *)o)->unkCDD |= ~0x7F;
            return 1;
        }
    }
    return 0;
}

/* Applies the use result of an item to the actor: counts the use for statistics when the local machine controls the actor, and on result 2 takes the held item out, clears it and picks the weapon now in hand. Returns the result. */
s32 apply_item_use_result(DrawObjFull *o, s32 item) {
    s32 result;
    u8 *held = &o->unkC7C;

    if ((u8)item == 0) {
        return 0;
    }
    result = func_00581A00(item, o);
    if (is_locally_controlled_actor(o) == 1 && result != 0) {
        D_00389695[0] = 1;
        if (D_006E5940[(u16)o->unkCA8].flags & 0x10) {
            D_0038965C[0]++;
        }
    }
    switch ((s8)result) {
    case 0:
        request_actor_sound_or_class1_remap(o, 1);
        break;
    case 1:
        break;
    case 2:
        Char_TakeOutItem(o, *held);
        *held = 0;
        o->unkCA8 = Char_GetHeldWeaponKind(o);
        Char_TidyItems(o);
        break;
    case 3:
        break;
    }
    return result;
}

/* Fades the actor out over one second of frames while it plays its sound: sets the fade flags, and when the timer runs out switches to action 5 step 6, marks the actor's record with 7 and tells the other machines. */
void fade_actor_out_with_sound(DrawObjFull *o) {
    FadeView *v = (FadeView *)o;
    s32 fade;

    v->unk32 = 0xFF;
    v->flags |= 0x201;
    o->unk54A |= 4;
    switch (o->act[2]) {
    case 0:
        o->act[2]++;
        o->unkE = o->unkC = 0x3C / D_0023BF7C;
        request_spatial_actor_sound_bank12(o, 0x11, 0);
        break;
    case 1:
        if (--o->unkE <= 0) {
            func_006290E0(o, 5, 6);
            v->unkC2B = 7;
            D_0071A000[o->unkB98][0x5A] = 7;
            conditionally_encode_actor_action_and_flush_changed_record_candidate(o, 0x32);
        } else {
            fade = o->unkE * 0xFF / o->unkC;
            o->color[3] = o->color[0] = o->color[1] = o->color[2] = fade;
        }
        break;
    }
    tick_actor_animation_tracks_candidate(o, 0.0f);
}

/* Restores the actor's idle or reaction motion once a surface transition ends, choosing the motion from the transition kind, the alignment mode and the flinch state. */
void restore_motion_after_surface_transition(DrawObjFull *o, s8 kind) {
    switch (kind) {
    case 1:
    case 5:
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 6, 0.0f);
        break;
    case 6:
    case 11:
    case 17:
        request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 7, 0.0f);
        break;
    case 7:
    case 9:
    case 12:
        if (o->unk520 == 14 || o->unk520 == 16) {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 0xA, 0.0f);
        } else if (o->unk520 == 15 || o->unk520 == 17) {
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 0xB, 0.0f);
        }
        break;
    default:
        switch (((ModeView *)o)->alignMode) {
        case 0:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 0, 0.0f);
            break;
        case 1:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 0, 0.0f);
            break;
        case 2:
            request_actor_61c3e0_motion_with_transition_blend_or_advance_candidate_005F2810(o, 1, 0.0f);
            break;
        }
        break;
    }
    activate_actor_animation_track_banks(o);
}

/* Replaces the pending hit reaction of some hit classes with a fixed action (a fall, a recoil or a stagger), returning 1 when it did; class 0x28 just clears the health. */
s32 override_hit_reaction(DrawObjFull *o) {
    switch (o->unk54F) {
    case 0xB:
        if (o->act[1] == 0x47) {
            ((HitView *)o)->heightClass = 2;
            o->act[0] = 3;
            o->act[1] = 0;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        break;
    case 0x31:
        o->act[0] = 3;
        o->act[1] = 0x15;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    case 0x27:
        o->act[0] = 3;
        o->act[1] = 0x14;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    case 0x30:
        if (o->act[1] == 0xC5) {
            o->act[0] = 1;
            o->act[1] = 0xC7;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        if (o->act[1] == 0xC8) {
            o->act[0] = 1;
            o->act[1] = 0xCA;
            o->act[2] = 0;
            o->act[3] = 0;
            Char_SaveStart(o);
            return 1;
        }
        break;
    case 0x28:
        o->unk544 = 0;
        return 1;
    case 0x1A:
        o->act[0] = 3;
        o->act[1] = 0x12;
        o->act[2] = 0;
        o->act[3] = 0;
        Char_SaveStart(o);
        return 1;
    }
    return 0;
}
