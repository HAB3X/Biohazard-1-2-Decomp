/* BOTH GAMES | game > not sorted yet > floor_effects_and_bone_points.c */
/* Effects an actor or a point makes: effects on the water (a floor of kind 0x81), a scaled effect from a table, an
   effect that fades with an event flag, three effects when a caterpillar dies, a mark on the floor; and three
   helpers (how strongly to show something by its distance from the camera, the height of two bones by mode, the
   middle of two bone points).
   Games: Both games.
   Versions: Japanese. */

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
/* Starts effect 0x89 on the water below a point (what it looks like is not known yet): it looks down from 300 game
   units above the point for a floor of kind 0x81 (water) and, only if it finds water, starts the effect 2 game units
   above it with the default tint and mark 0x80 (its byte at 0x23E; what that mark does is not known yet).
   Enemy_SpawnFloorEffectAtFrame (an animation event) and RustedRods_StartDropAhead call it.
   Name: worked out from what it does.
   How the games differ: File 2's copy is in effect_drops_and_sound_tasks_f2.c.
   Games: File 1 only.
   Versions: Japanese. */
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

/* Starts a red-tinted effect 0x1E on the water below a point (what it looks like is not known yet): it looks down
   from 200 game units above the point for a floor of kind 0x81 (water), starts the effect 3 game units above it with
   its size set to the number D_00239D80 and mark 0x100 added (what that mark does is not known yet), keeps it 300
   frames (10 seconds at 30 a second) and then fades it. The first value is not used. Effect_HitOnRandomBodyPart calls
   it.
   Name: worked out from what it does.
   How the games differ: File 2's copy (Effect_SpawnTintedAtSurface) also needs the character to stand no higher than
   the water.
   Games: File 1 only.
   Versions: Japanese. */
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
            e->scale = D_00239D80; /* its size */
            e->unk23E |= 0x100;    /* mark 0x100 (what it does is not known yet) */
            e->timer0 = 0;
            e->timer3 = 0x12C;
            e->unkF0 = D_00239CCC;
        }
    }
}

/* Starts one effect from the game's table of break and blast effects (D_006D7D08: each row is an effect number and a
   sound number; `index` picks the row) at a point, made bigger or smaller by `scale` unless it is 1, and plays the
   row's bank-2 sound there (-1: none). Breaking and blast steps call it: in File 1 Enemy58_DestroyStep and
   Enemy58_BreakWithLight, in File 2 TimeBomb_GoOff and five other pieces of code; the player sees the blast and hears
   it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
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

/* Starts effect 0x51 at a fixed offset (D_006D7DF0, turned the way the model faces) from one of the room's models, and
   plays bank-2 sound 0xC3 there. The effect fades away once event flag `flag` is set
   (Effect_UpdateThenFadeOnEventFlag). `id` is the model's place in the room's list of parts (Room_ModelOfTableEntry).
   Job_FadeRoomModelsByEvent calls it; what effect 0x51 looks like is not known yet.
   Name: worked out from what it does.
   Code note: match: (kept this way to rebuild the original exactly) the model's number is kept in `id` again; the game
   plays the same.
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

/* Answers how strongly to show something at a point, 0 to 1, by its distance from the camera: 0 when the point is
   behind the camera (in the half of the room the camera faces away from: the "half-space" of the name) or nearer
   than `near`, 1 beyond `far`, and a straight ramp from 0 to 1 in between (distances in game units).
   RoomLight_UpdateEffect calls it every frame for a room light's glow, so the glow fades in as the camera moves away.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
f32 camera_halfspace_ramp(f32 *point, f32 far, f32 near) {
    f32 forward[4];
    f32 toPoint[4];
    f32 dist;

    PointToPoint(forward, gCameraPos, gCameraTarget);
    PointToPoint(toPoint, gCameraPos, point);
    /* the point is behind the camera (the way to it and the way the camera looks point apart) */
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

/* When a caterpillar dies (Caterpillar_DieAndShrink): starts three effects 2 game units above it, turned to its
   heading: 0x72, 0x73, and 0x74, which lies flat on the floor (tipped a quarter turn forward, 0x4000 of 0x10000), stays
   300 frames (10 seconds at 30 a second) and then fades. What the three look like is not known yet.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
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

/* Lays a mark on the floor (effect 6; which mark is not known yet) where a character stands, turned by a random
   number of quarter turns so the marks do not all look alike, unless the character is below a water surface
   (test_actor_below_surface_type81_query). Character animation events call it (MotEvent_Effect).
   Name: worked out from what it does.
   Code note: match: (kept this way to rebuild the original exactly) the random number is cut to its low 16 bits at
   the call; the game plays the same.
   Games: Both games.
   Versions: Japanese. */
void create_random_surface_mark(DrawObjFull *o) {
    Obj250L *e;

    if (test_actor_below_surface_type81_query(o) == 0) {
        if ((e = Effect_AllocForId(6)) != NULL) {
            /* the effect record's set-up: in use, its numbers (6, 8 and 0xB; what each picks is not known yet), the
               floor mark's own update, the drawing function, its model */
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
            /* its place and turn: a random quarter turn (0, 0x4000, 0x8000 or 0xC000 of 0x10000) where the character
               stands */
            flmatInit(e->mtxCopy.m[0]);
            flmatRotY33(&e->mtxCopy, flConvertStoR((random_number(1) & 0xFFFF) & 0xC000));
            flmatSetTrans(&e->mtxCopy, o->pos[0], o->pos[1], o->pos[2]);
            e->mtx = &e->mtxCopy;
            e->flags = 0x18193; /* its drawing marks (what each does is not known yet) */
        }
    }
}

/* Sets the height of bones 24 and 26 of a character's model (which bones those are is not known yet; the name guesses
   the head) by mode, from its height table (Kevin's D_006D75A0, everyone else's D_006D75D0): modes 0 and 3 the first
   height, 2 the third, 1 halfway between. Mode 3 also sets the character's byte unkF4[1] to 1 (the other modes set
   it to 0; what it does is not known yet). It works only on the normal form (form 0, not a zombie form). Player_Step,
   Char_HeldAtBone, Char_StepDeathFall and other grab and fall steps call it, so the character's body sits right in
   those poses.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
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

/* Finds the middle of up to two points fixed to a character's bones: each point's offset is turned the way its bone
   faces and moved to the bone; a bone number below 0 is skipped. Answers how many bones it used, with the point (or
   the middle of the two) in `out`; `out` is 0 when none. The sliding model's push
   (push_shape_contacts_outside_sliding_model_xz_rectangle_candidate) calls it to find where a character's body is,
   so it can push the character out of the moving part.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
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
