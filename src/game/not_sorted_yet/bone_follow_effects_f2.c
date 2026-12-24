/* FILE 2 ONLY | game > not sorted yet > bone_follow_effects_f2.c */
/* File 2's effects that follow a bone of their target: child effect 0x64 at the target's bone, effect 0x65 at an
   enemy's bone with its children 0x66 and 0x67. */

#include "common.h"
#include "object.h"
#include "game.h"
#include "thing.h"
#include "effect.h"
#include "actor_step.h"
#include "alpha_hunter_actions.h"
#include "batch_gameplay_step.h"
#include "enemy_type30.h"
#include "enemy_update.h"
#include "gamedecl.h"
#include "hurt_terminal_step.h"
#include "vu0.h"
#include "game_effects_pool_decls.h"
#include "game_types.h"
#include "tentacle_tip.h"
#include "and_scripted_play_motion_f1_decls.h"
#include "collapse_and_room_sound_steps_f2_decls.h"

/* Written this way so it rebuilds the original exactly; the game plays the same. match: the original leaves two
   pointers in a1 and a2 when it calls flmatInit, so this file declares it with more arguments and keeps its own
   declarations of the maths functions instead of including vu0.h. */
void flmatInit();
extern Vec3 D_006D54F8;
void update_camera_adjusted_effect(Obj250L *e);
void Effect_InitParts(Obj250L *p, void *def, void *parts, s32 mask);

/* Starts a child effect (0x64) on its target: at a fixed offset turned by the target's heading and carried by one
   of the target's bones (bone 14, or 21 for some kinds).
   File 2 only. */
void Effect_StartAtTargetBone(void *o) {
    Vec3 off;
    f32 pos[3];
    f32 rot[16];
    Thing *t;
    s32 bone;

    off = D_006D54F8;
    t = ((Obj250L *)o)->target;
    if (t != 0) {
        ThingDef *defs = gThingKinds[t->kind].defs;
        flmatInit(rot, &off, &D_006D54F8);
        Mtx_RotAngles(0, t->rot[1], 0, rot);
        bone = defs[t->def].unk5 != 1 ? 21 : 14;
        flvecApplyMat33((f32 *)&off, (f32 *)&off, *(f32 **)(t->model->blockTable + bone * 4));
        flmatGetTrans(pos, *(f32 **)(t->model->blockTable + bone * 4));
        Vec3_Add(pos, pos, (f32 *)&off);
        Effect_Spawn((Mat44 *)rot, pos, 0, 0x64, 0, 0x1A193, update_camera_adjusted_effect);
    }
}

/* Spawns child effect 0x65 at the target enemy's bone offset (bone 14 or 21) and binds its matrix records.
   File 2 only. */
void Eff_SpawnBoneFollow65(void *o) {
    Vec3 off = D_006D5508;
    f32 pos[3];
    void *grp[2];
    f32 rot[16];
    Thing *t;
    Obj250L *c;
    s32 bone;

    t = ((Obj250L *)o)->target;
    if (t != 0) {
        ThingDef *defs = gThingKinds[t->kind].defs;
        flmatInit(rot, &off, &D_006D5508);
        Mtx_RotAngles(0, t->rot[1], 0, rot);
        bone = defs[t->def].unk5 != 1 ? 21 : 14;
        flvecApplyMat33((f32 *)&off, (f32 *)&off, *(f32 **)&t->model->blockTable[bone * 4]);
        flmatGetTrans(pos, *(f32 **)&t->model->blockTable[bone * 4]);
        Vec3_Add(pos, pos, (f32 *)&off);
        if ((c = Effect_AllocForId(0x65)) != NULL) {
            Effect_SelectVariant(c, 0x65, 0);
            Effect_FindDefinition((s32)c, grp, (u16)c->unk206);
            c->update = update_child_resource65_delay_follow_and_detach_work_candidate;
            c->unk4 = 0;
            c->draw = Effect_DrawQueuedPart;
            c->kind = 5;
            c->ofs[0] = pos[0];
            c->ofs[1] = 0.0f;
            c->ofs[2] = pos[2];
            flmatCopy((f32 *)&c->mtxCopy, rot);
            c->mtx = &c->mtxCopy;
            c->flags = 0x1A193;
            Effect_InitParts(c, grp[0], grp[1], -1);
            c->target = o;
        }
    }
}

/* Emits child effects 0x66 at the work matrix offset and 0x67 snapped onto the floor beneath it.
   File 2 only. */
void Eff_StepBoneFollow65Children(Obj250L *e) {
    Mat44 m;
    Vec3 pos;
    Thing *owner = e->target;

    flmatCopy(&m, &e->mtxCopy);
    flmatGetTrans(&pos, &m);
    flmatSetTrans(&m, 0.0f, 0.0f, 0.0f);
    pos.x += e->pos.x;
    pos.y += owner->pos[1];
    pos.z += e->pos.z;
    Effect_SpawnStandard(&m, &pos.x, 0, 0x66, 0, 0x1A193);
    flmatInit((f32 *)&m);
    Coll_PutOnFloor(&pos.x, (f32 *)&m, 0xFF);
    flmatGetTrans(&pos, &m);
    pos.y += 3.0f;
    flmatSetTrans(&m, 0.0f, 0.0f, 0.0f);
    Effect_SpawnStandard(&m, &pos.x, 0xFFFF, 0x67, 0, 0x1A193);
}
