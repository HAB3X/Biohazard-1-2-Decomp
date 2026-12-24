/* BOTH GAMES | game > not sorted yet > floor_effects_and_bone_points.c */
/* Effects an actor or a point makes: effects put on the floor of kind 0x81, a scaled effect from a table, a fading
   effect, a random surface mark; and three bone helpers (the camera's half-space ramp, the head bones' height, the
   average of two joint points). */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "enemy.h"
#include "effect.h"
#include "item.h"
#include "options.h"
#include "room.h"
#include "savedtarget.h"
#include "vu0.h"
#include "actor_step.h"
#include "batch_gameplay_step.h"
#include "effect_pool.h"
#include "giant_moth.h"
#include "cam_height_step.h"
#include "engine_maths_decls.h"
#include "game_effects_decls.h"
#include "game_effects_pool_decls.h"
#include "shared_decls.h"
#include "enemy_splash.h"
#include "partner_ai.h"
#include "push_zone.h"
#include "avatar_scene_f1_decls.h"
#include "game_not_sorted_yet_decls.h"
#include "floor_effects_and_bone_points_decls.h"
#include "enums/character.h"

#ifdef VERSION_F2
#define D_00341EB0 Actor_DrawByKind
#endif

extern f32 D_006D75A0[];
extern f32 D_006D75D0[];
extern u8 D_00341EB0[];
extern u8 gEffectMasks[];
extern f32 D_00239CCC;
s32 Room_ModelOfTableEntry(s32 id);
f32 flConvertStoR(u16 a);

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/effect_drops_and_sound_tasks_f2.c. */
/* Puts effect 0x89 on the floor under a point when that floor, looked for from 300 units above, is of kind 0x81: 2
   units above it, with a random heading.
   File 1 only. */
void spawn_surface_effect89(const f32 *at) {
    f32 p[3];
    u8 kind;
    Obj250L *e;

    *(Vec3 *)p = *(Vec3 *)at;
    p[1] += 300.0f;
    p[1] = Coll_GetFloorHeight(p, &kind, 0x81);
    if (kind == 0x81) {
        p[1] += 2.0f;
        e = Effect_Spawn(0, p, 0xFF, 0x89, 0, 0x1A193,
                                                                          Effect_UpdateSimple);
        if (e != NULL) {
            e->unk23E = 0x80;
            Effect_SetDefaultTint(e);
        }
    }
}

/* Puts effect 0x1E on the floor under a point when that floor, looked for from 200 units above, is of kind 0x81: 3
   units above it, with its own colour override and scale, for 300 frames before it fades.
   File 1 only. */
void spawn_surface_effect1e(void *unused, const f32 *at) {
    f32 p[3];
    u8 kind;
    Obj250L *e;

    *(Vec3 *)p = *(Vec3 *)at;
    p[1] += 200.0f;
    p[1] = Coll_GetFloorHeight(p, &kind, 0x81);
    if (kind == 0x81) {
        p[1] += 3.0f;
        e = Effect_Spawn(0, p, 0xFF, 0x1E, 0, 0x1A193,
                                                                          Effect_UpdateThenFadeOut);
        if (e != NULL) {
            Effect_SetTint(e, D_00239CF0, 0.0f, 0.0f);
            e->scale = D_00239D80;
            e->unk23E |= 0x100;
            e->timer0 = 0;
            e->timer3 = 0x12C;
            e->unkF0 = D_00239CCC;
        }
    }
}

/* Starts the effect the table D_006D7D08 names for index at a point, scaled unless scale is 1, and plays the sound
   beside it in the table (-1: none).
   Both games. */
void spawn_scaled_effect_by_table(f32 *pos, s32 index, f32 scale) {
    s16 effectId = D_006D7D08[index][0];
    s16 soundId = D_006D7D0A[index][0];
    Obj250L *e;

    e = Effect_Spawn(0, pos, gEffectMasks[effectId], effectId, 0,
                                                                      0x1A193, Effect_UpdateSimple);
    if (e != NULL) {
        if (scale != 1.0f) {
            e->velocity[2] = scale;
            e->velocity[1] = scale;
            e->velocity[0] = scale;
            e->unk23E = 4;
        }
    }
    if (soundId != -1) {
        request_bank2_sound_remapped(pos, soundId);
    }
}

/* Starts effect 0x51 at a fixed offset from a room model's matrix, to fade out once event flag `flag` is set, and
   plays its sound at that place.
   File 1 only. */
/* Written this way so it rebuilds the original exactly; the game plays the same. match: the model number reuses the
   id variable.
   Games: File 1 only.
   Versions: Japanese. */
void spawn_fade_effect51(s32 id, s16 flag) {
    Vec3 at = D_006D7DF0;
    Mat44 *pose;
    Obj250L *e;

    id = Room_ModelOfTableEntry(id) & 0xFF;
    pose = &D_00470090.partMtx[id];
    flvecApplyMat33_2(&at.x, pose->m[0]);
    e = Effect_Spawn(pose, &at.x, -1, 0x51, 0, 0x1A193,
                                                                      Effect_UpdateThenFadeOnEventFlag);
    if (e != NULL) {
        e->unk1FF = 0;
        e->timer3 = flag;
        at.x += pose->m[3][0];
        at.y += pose->m[3][1];
        at.z += pose->m[3][2];
        request_bank2_sound_remapped(&at.x, 0xC3);
    }
}

/* 0 for a point behind the camera or nearer than `near`, 1 beyond `far`, and in between a ramp from 0 to 1 over the
   distance.
   Both games. */
f32 camera_halfspace_ramp(f32 *point, f32 far, f32 near) {
    f32 forward[4];
    f32 toPoint[4];
    f32 dist;

    PointToPoint(forward, gCameraPos, gCameraTarget);
    PointToPoint(toPoint, gCameraPos, point);
    if (flvecInnerProduct(forward, toPoint) < 0.0f) {
        return 0.0f;
    }
    dist = flvecCalcDistance(point, gCameraPos);
    if (dist < near) {
        return 0.0f;
    }
    if (far < dist) {
        return 1.0f;
    }
    return (dist - near) / (far - near);
}

/* Puts three effects 2 units above an actor's position, turned to its heading: 0x72, 0x73, and 0x74, which is also
   turned a quarter turn about x and lasts 300 frames before it fades.
   File 1 only. */
void spawn_yaw_effects_72_73_74(DrawObjFull *o) {
    f32 at[3];
    Mat44 m;
    Obj250L *e;

    *(Vec3 *)at = *(Vec3 *)o->pos;
    at[1] += 2.0f;
    flmatInit(m.m[0]);
    Mtx_SetAngles(0, o->rot[1], 0, &m);
    Effect_SpawnStandard(&m, at, 0, 0x72, 0, 0x1A193);
    Effect_SpawnStandard(&m, at, 0, 0x73, 0, 0x1A193);
    Mtx_SetAngles(0x4000, o->rot[1], 0, &m);
    e = Effect_Spawn(&m, at, 0xFF, 0x74, 0, 0x1A193,
                                                                      Effect_UpdateThenFadeOut);
    if (e != NULL) {
        e->timer3 = 0x12C;
        e->unkF0 = D_00239CCC;
    }
}

/* Lays a surface mark (resource 6) at an actor's position, turned by a random number of quarter turns, unless the
   actor is below a kind 0x81 surface.
   Both games. */
/* Written this way so it rebuilds the original exactly; the game plays the same. match: the angle function is
   declared with a u16 parameter, so the argument is masked at the call.
   Games: Both games.
   Versions: Japanese. */
void create_random_surface_mark(DrawObjFull *o) {
    Obj250L *e;

    if (test_actor_below_surface_type81_query(o) == 0) {
        if ((e = Effect_AllocForId(6)) != NULL) {
            e->active = 1;
            e->unk2 = 6;
            e->kind = 8;
            e->unk4 = 0xB;
            e->update = tick_surface_mark;
            e->draw = D_00341EB0;
            e->id = 6;
            e->unk23A = Effect_FindModelIndex(e->id);
            e->unk30 = 0;
            e->unk1F4 = D_00363950;
            flmatInit(e->mtxCopy.m[0]);
            flmatRotY33(&e->mtxCopy, flConvertStoR((random_number(1) & 0xFFFF) & 0xC000));
            flmatSetTrans(&e->mtxCopy, o->pos[0], o->pos[1], o->pos[2]);
            e->mtx = &e->mtxCopy;
            e->flags = 0x18193;
        }
    }
}

/* Sets the height (local y) of the model's bones 24 and 26 by mode: 0 and 3 the table's first value, 2 its third, 1
   halfway between; mode 3 also shows the second model part. Nothing when byte 0x54D is set.
   Both games. */
void set_head_node_height_by_mode(DrawObjFull *o, u8 mode) {
    f32 *heights;
    FlBone **bones;

    if (o->form == 0) {
        switch (o->character) {
        case CHARACTER_KEVIN:
            heights = D_006D75A0;
            break;
        default:
            heights = D_006D75D0;
        }
        bones = (FlBone **)((u8 *)o->model + 0x820);
        switch (mode) {
        case 0:
            bones[24]->local[3][1] = heights[0];
            o->unkF4[1] = 0;
            break;
        case 1:
            bones[24]->local[3][1] = heights[2] + (heights[0] - heights[2]) / 2.0f;
            o->unkF4[1] = 0;
            break;
        case 2:
            bones[24]->local[3][1] = heights[2];
            o->unkF4[1] = 0;
            break;
        case 3:
            bones[24]->local[3][1] = heights[0];
            o->unkF4[1] = 1;
            break;
        }
        bones[26]->local[3][1] = bones[24]->local[3][1];
    }
}

/* The average of up to two points fixed to joints: each offset is turned by its joint's matrix and moved to the
   joint; joints below 0 are skipped. Returns how many joints were used (out is 0 for none).
   File 1 only. */
s32 average_joint_points(DrawObjFull *o, s8 *joints, f32 (*offsets)[3], f32 *out) {
    f32 point[3];
    s32 used = 0;
    s32 i;

    out[2] = 0.0f;
    out[1] = 0.0f;
    out[0] = 0.0f;
    for (i = 0; i < 2; i++, joints++, offsets++) {
        if (*joints >= 0) {
            flvecApplyMat33(point, *offsets, (*(FlBone **)((u8 *)o->model + (*joints << 2) + 0x820))->world[0]);
            Vec3_Add(point, point, (*(FlBone **)((u8 *)o->model + (*joints << 2) + 0x820))->world[3]);
            Vec3_Add(out, out, point);
            used++;
        }
    }
    if (used == 2) {
        out[0] /= 2.0f;
        out[1] /= 2.0f;
        out[2] /= 2.0f;
    }
    return used;
}
