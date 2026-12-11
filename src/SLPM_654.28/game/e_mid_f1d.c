/* GAME.BIN (File 1): actor pose, reaction, side-step, contact and floor-effect routines. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "options.h"
#include "effect.h"

/* The members of an oriented actor that object.h does not name yet. */
typedef struct {
    u8 pad0[0x50];
    f32 mtx[16];
    u8 pad90[0xBA3 - 0x90];
    u8 mode;
    u8 padBA4[0xD18 - 0xBA4];
    f32 quat[4];
} PoseView;

/* The members of a hit actor that object.h does not name yet. */
typedef struct {
    u8 pad0[0x11C];
    DrawObjFull *attacker;
    u8 pad120[0x140 - 0x120];
    u8 heightClass;
    u8 pad141[0xB1F - 0x141];
    u8 hitFlags;
} ReactionView;

/* The alignment target of an actor, which object.h does not name yet. */
typedef struct {
    u8 pad0[0xC34];
    f32 target[3];
    u8 padC40[0xC4C - 0xC40];
    s16 targetYaw;
} AlignView;

extern f32 D_00239CCC;

void activate_actor_animation_track_banks(DrawObjFull *o);
s32 admit_owner_periodic_effect_for_flagged_motion_states_except_substate34(DrawObjFull *o);
void *create_child_render_work_and_optional_parent_matrix_candidate(void *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void (*update)(Obj250L *e));
void update_sampled_effect_fade_out(Obj250L *e);
f32 flAbs(f32 x);
void flmatInit(f32 *m);
void flmatMul33_2(f32 *a, const f32 *b);
void flQuatCnv(f32 *q, f32 *m);
void flvecApplyMat33(f32 *out, const f32 *v, const f32 *m);
u16 func_001ADEF0(s32 n);
f32 func_00341860(f32 x);
s32 func_00620530(Obj250L *p);
f32 func_3400C0(s32 angle);
f32 func_340100(s32 angle);
void func_340310(s16 x, s16 y, s16 z, f32 *m);
s16 func_346C50(f32 *from, f32 *to);
s32 probe_along_yaw_offset_solid(DrawObjFull *o, f32 *normalOut, f32 *hitOut, s16 yawOffset, f32 reach);
void release_render_work_child_matrix_records_candidate(Obj250L *e);
void request_actor_5fa_motion_if_different_with_primary_dependent_blend_candidate(DrawObjFull *o, s32 motion);
void request_class0_actor_sound(DrawObjFull *o, s32 a);

/* Builds the actor's orientation matrix from its angles (and its orientation quaternion when it has one), moves the actor by the queued displacement rotated into it plus the extra push, clears both, holds the actor below a height limit in one room, and stores the position in the matrix. */
void commit_surface_pose(DrawObjFull *o) {
    PoseView *v = (PoseView *)o;
    f32 move[3];
    f32 rot[16];
    f32 limit;
    f32 *mtx = v->mtx;

    flmatInit(mtx);
    func_340310(o->unk90, o->unk92, o->unk94, mtx);
    if (v->mode != 0) {
        flQuatCnv(v->quat, rot);
        flmatMul33_2(mtx, rot);
    }
    flvecApplyMat33(move, o->unkD8, mtx);
    o->unk38[0] += move[0] + o->unkE4[0];
    o->unk38[1] += move[1] + o->unkE4[1];
    o->unk38[2] += move[2] + o->unkE4[2];
    o->unkD8[2] = 0;
    o->unkD8[1] = 0;
    o->unkD8[0] = 0;
    o->unkE4[2] = 0.0f;
    o->unkE4[1] = 0.0f;
    o->unkE4[0] = 0.0f;
    if (D_00306590.unk1A == 2 && D_00306590.unk1C == 0x1B && v->mode == 2) {
        limit = (f32)0x2D78;
        if (!(o->unk38[2] <= limit)) {
            o->unk38[2] = limit;
        }
    }
    mtx[12] = o->unk38[0];
    mtx[13] = o->unk38[1];
    mtx[14] = o->unk38[2];
}

/* Picks the reaction motion for a hit: a base by the actor's height class and a flag, plus 0, 1 or 2 by which side of the actor's heading the attacker lies on. */
s32 choose_reaction_motion(DrawObjFull *o) {
    ReactionView *v = (ReactionView *)o;
    s32 angle;
    s32 side;

    angle = ((u16)func_346C50(o->unk38, v->attacker->unk38) - o->unk92) & 0xFFFF;
    if (angle >= 0x1555 && angle < 0x6AAC) {
        side = 1;
    } else if (angle >= 0x9555 && angle < 0xEAAC) {
        side = 2;
    } else {
        side = 0;
    }
    switch (v->heightClass) {
    case 0:
        side += 0xF;
        break;
    case 1:
        if (v->hitFlags & 8) {
            side += 0x12;
        } else {
            side += 0x15;
        }
        break;
    case 2:
        if (v->hitFlags & 8) {
            side += 0x18;
        } else {
            side += 0x1B;
        }
        break;
    }
    return side;
}

/* Chooses a side step (motion 2 or 3, or 0xD or 0xE when the flag is set) towards whichever side has more room, from the distance to the nearest surface a quarter turn to each side within 1000 units. */
void choose_side_step(DrawObjFull *o, s32 flag) {
    f32 plusHit[3];
    f32 minusHit[3];
    f32 normal[3];
    f32 right;
    f32 left;
    f32 dx;
    f32 dz;

    right = left = 1000.0f;
    if (probe_along_yaw_offset_solid(o, normal, plusHit, 0x4000, 1000.0f) != 0) {
        dx = plusHit[0] - o->unk38[0];
        dz = plusHit[2] - o->unk38[2];
        right = func_00341860(dx * dx + dz * dz);
    }
    if (probe_along_yaw_offset_solid(o, normal, minusHit, -0x4000, 1000.0f) != 0) {
        dx = minusHit[0] - o->unk38[0];
        dz = minusHit[2] - o->unk38[2];
        left = func_00341860(dx * dx + dz * dz);
    }
    if (!(right < left)) {
        if (flag != 0) {
            request_actor_5fa_motion_if_different_with_primary_dependent_blend_candidate(o, 0xD);
        } else {
            request_actor_5fa_motion_if_different_with_primary_dependent_blend_candidate(o, 2);
        }
        activate_actor_animation_track_banks(o);
        return;
    }
    if (flag != 0) {
        request_actor_5fa_motion_if_different_with_primary_dependent_blend_candidate(o, 0xE);
    } else {
        request_actor_5fa_motion_if_different_with_primary_dependent_blend_candidate(o, 3);
    }
    activate_actor_animation_track_banks(o);
}

/* While its owner has status bit 2 set, in this room and admitted, drops a short-lived effect on the floor under the owner every 30 to 37 frames and plays a sound; releases itself when the owner or the status is gone. */
void tick_owner_floor_effect(Obj250L *e) {
    DrawObjFull *owner = e->target;
    Obj250L *child;
    f32 pos[3];
    s32 frames;

    if (owner != NULL) {
        if (owner->unkBA0 & 2) {
            if ((admit_owner_periodic_effect_for_flagged_motion_states_except_substate34(owner) & 0xFF) && owner->unk1E2 == D_00306590.unk1C) {
                frames = e->unkC - 1;
                e->unkC = frames;
                if ((s16)frames < 0) {
                    pos[0] = owner->unk38[0];
                    pos[2] = owner->unk38[2];
                    pos[1] = 5.0f + owner->unk170;
                    child = create_child_render_work_and_optional_parent_matrix_candidate(NULL, pos, 0xFFFF, 7, -1, 0x1A193, update_sampled_effect_fade_out);
                    if (child != NULL) {
                        child->unk12 = 0x5A;
                        child->unkF0 = D_00239CCC;
                    }
                    e->unkC = (func_001ADEF0(1) & 7) + 0x1E;
                    request_class0_actor_sound(owner, 0x16);
                }
            }
        } else {
            goto release;
        }
    } else {
release:
        release_render_work_child_matrix_records_candidate(e);
        func_00620530(e);
    }
}

/* Prepares an alignment target at the given radius from the contact point, facing the contact normal's direction; with a tolerance it refuses (returning 0) when the actor's heading is farther than that from the opposite direction. */
s32 prepare_contact_alignment(DrawObjFull *o, s32 tolerance, f32 radius) {
    AlignView *v = (AlignView *)o;
    s32 zero[3];
    s32 yaw;

    zero[0] = 0;
    zero[1] = 0;
    zero[2] = 0;
    yaw = func_346C50((f32 *)zero, o->unk534);
    if ((s16)tolerance != 0) {
        if (!(flAbs((f32)(s16)(o->unk92 - ((s16)yaw + 0x8000))) <= (f32)tolerance)) {
            return 0;
        }
    }
    v->target[0] = o->unk528[0] + radius * func_3400C0(yaw);
    v->target[2] = o->unk528[2] + radius * func_340100(yaw);
    v->target[1] = o->unk38[1];
    v->targetYaw = (s16)yaw + 0x8000;
    return 1;
}

/* The fixed aim point of an actor, which object.h does not name yet. */
typedef struct {
    u8 pad0[0xD24];
    f32 aim[3];
} AimView;

typedef struct {
    f32 x, y, z, w;
} V4;

typedef struct {
    f32 v[3][12];
} QuadSet;

extern QuadSet D_006D8C60;
extern u16 D_003065AA[];
void func_00340560(f32 *out, const f32 *a, const f32 *b);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
s32 func_003406C0(const f32 *a, const f32 *b, const f32 *c, f32 *n);
u8 func_00340AE0(const f32 *a, const f32 *b, const f32 *c, const f32 *p);

/* In scene 0x23 stage 0x18, pushes the actor out along the normal of the first of three fixed quads that its move from its position towards its aim point crosses. */
void resolve_actor_motion_crossing_three_fixed_quads_in_scene_twenty_three_eighteen_candidate(DrawObjFull *o);
#ifdef NON_MATCHING   /* 175 vs 195 instructions: the original keeps the addresses of the second and third components of its vectors in saved registers (s3, s6, s7, fp), so its frame is larger and every stack offset shifts; the quad copy, call order and float maths are the same */
void resolve_actor_motion_crossing_three_fixed_quads_in_scene_twenty_three_eighteen_candidate(DrawObjFull *o) {
    QuadSet quads;
    V4 normal;
    V4 start;
    V4 hit;
    V4 rel;
    V4 dir;
    f32 t;
    f32 along;
    f32 den;
    u16 i;
    f32 *q;

    quads = D_006D8C60;
    if (D_003065AA[0] != 0x23) {
        return;
    }
    if (D_003065AA[1] != 0x18) {
        return;
    }
    start.x = ((AimView *)o)->aim[0];
    start.y = ((AimView *)o)->aim[1];
    start.z = ((AimView *)o)->aim[2];
    func_00340560(&dir.x, o->unk38, &start.x);
    for (i = 0; i < 3; i++) {
        q = quads.v[i];
        if (func_003406C0(q, q + 3, q + 6, &normal.x) != 1) {
            continue;
        }
        if (!(flvecInnerProduct(&normal.x, &dir.x) < 0.0f)) {
            continue;
        }
        func_00340560(&rel.x, q, &start.x);
        along = flvecInnerProduct(&rel.x, &normal.x);
        den = flvecInnerProduct(&dir.x, &normal.x);
        hit.x = start.x + dir.x * along / den;
        hit.y = start.y + dir.y * along / den;
        hit.z = start.z + dir.z * along / den;
        if (dir.x != 0.0f) {
            t = (hit.x - start.x) / dir.x;
        } else if (dir.y != 0.0f) {
            t = (hit.y - start.y) / dir.y;
        } else {
            t = (hit.z - start.z) / dir.z;
        }
        if (t <= 0.0f || !(t <= 1.0f)) {
            continue;
        }
        if (func_00340AE0(q, q + 3, q + 6, &hit.x) != 0 || func_00340AE0(q + 3, q + 9, q + 6, &hit.x) != 0) {
            func_003405D0(&normal.x, &normal.x, 20.0f);
            func_003404F0(o->unk38, &hit.x, &normal.x);
            return;
        }
    }
}
#endif
