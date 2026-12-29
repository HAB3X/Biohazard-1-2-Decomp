/* FILE 1 ONLY | game > not sorted yet > effect_and_shot_tasks_f1.c */
/* GAME.BIN (File 1): per-frame effect tasks. */

#include "common.h"
#include "gamedecl.h"
#include "effect.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "model.h"
#include "actor_step.h"
#include "alpha_hunter_actions.h"
#include "batch_gameplay_step.h"
#include "crow_actions.h"
#include "vu0.h"
#include "pose_anchor_tasks.h"
#include "game_effects_pool_decls.h"
#include "enums/actor_type.h"
#include "ctrl_bits.h"
#include "crowd_debug_move_figure_f1_decls.h"

/* A falling-pose effect (a body part or an item that tumbles forward and lands). */
typedef struct FallingPose {
    u8 pad00;
    s8 visible;             /* 0x001 */
    u8 pad02[0x8 - 0x2];
    u8 step;                /* 0x008 */
    u8 pad09[0x28 - 0x9];
    s32 owner;              /* 0x028: the actor it came from */
    u8 pad2C[0x38 - 0x2C];
    f32 pos[3];             /* 0x038 */
    u8 pad44[0x90 - 0x44];
    s16 angle[3];           /* 0x090 */
    u8 pad96[0xC4 - 0x96];
    f32 fallSpeed;          /* 0x0C4 */
    u8 padC8[0xD0 - 0xC8];
    f32 gravity;            /* 0x0D0 */
    u8 padD4[0x115 - 0xD4];
    u8 flags115;            /* 0x115 */
    u8 pad116[0x170 - 0x116];
    f32 floorY;             /* 0x170 */
} FallingPose;

extern f32 kMinusPointEight;          /* the fall acceleration */
void Attack_StartFromList(void *o, s32 a, s32 b);
void Effect_SpawnAtTargetBone(void *o);
void Shot_HideAndFree(void *o);
/* Written this way so it rebuilds the original exactly; the game plays the same. match: the original leaves two
   pointers in a1 and a2 when it calls flmatInit, so this file declares it with more arguments, and so keeps its own
   declarations of the maths functions instead of including vu0.h. */
void flmatInit();

/* Per-frame task of a falling pose effect: the first step starts the fall (speed -2, the floor height under it);
   the second moves it forward by 1.5 times its facing and drops it by the fall speed, and when it reaches the floor
   it lands, marks itself done, frees its pose and plays its owner's landing sound.
   File 1 only. */
void Pose_FallForward(FallingPose *e) {
    f32 rot[16];
    f32 moved[3];
    f32 forward[3];
    u8 kind;

    flmatInit(rot);
    switch (e->step) {
    case 0:
        e->step++;
        e->visible = 1; /* drawn */
        e->fallSpeed = -2.0f;
        e->gravity = kMinusPointEight;
        e->floorY = Coll_GetFloorHeight(e->pos, &kind, 0xFF);
        Attack_StartFromList(e, 3, 1);
        Effect_SpawnAtTargetBone(e);
        Eff_SpawnBoneFollow65(e);
        break;
    case 1:
        Mtx_RotAngles(e->angle[0], e->angle[1], e->angle[2], rot);
        forward[0] = 0.0f;
        forward[1] = 0.0f;
        forward[2] = 1.0f;
        flvecApplyMat33(moved, forward, rot);
        e->pos[0] += (f32)(1.5 * moved[0]);
        e->pos[2] += (f32)(1.5 * moved[2]);
        e->pos[1] += e->fallSpeed;
        if (e->pos[1] > e->floorY) {
            e->fallSpeed += e->gravity;
            break;
        }
        e->step++;
        e->pos[1] = e->floorY;
        e->flags115 |= 1;
        Shot_HideAndFree(e);
        request_spatial_actor_sound_bank12(e->owner, 7, 0);
        break;
    }
}

/* A debug tool the makers left in, for the crowd: outside an online game, the held pad bits 4/8 and 1/2 move the chosen
   figure 10 game units along x and z, a press of 0x20 (CIRCLE) picks the next figure, and its number and place go to
   the debug text, which is switched off.
   match: it stands after Pose_FallForward, which works with a double, for then the compiler takes other registers
   here. */
void Crowd_DebugMoveFigure(void) {
    u32 pad;

    if (is_session_submode_1_or_2() == 1) {
        return;
    }
    pad = D_00306508[0];
    if (pad & 4) {
        gCrowdFigurePositions[D_0023BF38][0] += 10.0f;
    }
    if (pad & 8) {
        gCrowdFigurePositions[D_0023BF38][0] -= 10.0f;
    }
    if (pad & 1) {
        gCrowdFigurePositions[D_0023BF38][2] += 10.0f;
    }
    if (pad & 2) {
        gCrowdFigurePositions[D_0023BF38][2] -= 10.0f;
    }
    if (D_00306500[0] == 0x20) {
        D_0023BF38++;
    }
    if (D_0023BF38 >= gCrowdFigureCount) {
        D_0023BF38 = 0;
    }
    disabled_positioned_debug_text_sink(2, 0x2B, D_0070BBD0, D_0023BF38);
    disabled_positioned_debug_text_sink(2, 0x2C, D_0070BBE0, gCrowdFigurePositions[D_0023BF38][0],
                                        gCrowdFigurePositions[D_0023BF38][1],
                                        gCrowdFigurePositions[D_0023BF38][2]);
}


s32 Grid_FirstTriangleHit(f32 *prev, f32 *cur, f32 *a, f32 *b, s32 c, s32 d, u8 *kind);
void play_bank_12_sound_when_tagged(Thing *t, s32 a, f32 *pos);

extern Vec3 D_006D54F8;
void update_camera_adjusted_effect(Obj250L *e);

/* Starts effect 100 on the effect's target at a fixed offset turned by the target's yaw and carried by one of its
   bones (bone 14, or bone 21 when the target's variant is not 1).
   File 1 only. */
void Effect_SpawnAtTargetBone(void *o) {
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

/* Plays the effect's start sound once, then casts a segment 30 units down from the given position; on the first hit
   it marks the effect and starts the splash effect where the segment ended.
   File 1 only. */
void Effect_StartSplashOnFloorHit(Obj250L *e, f32 *pos) {
    s32 kind;
    Thing *actor = *(Thing **)e->unk28;
    Vec3 trans;
    Vec3 normal;
    Vec3 to;
    Vec3 from;
    Vec3 hit;

    if (e->timer2 == 0) {
        play_bank_12_sound_when_tagged(actor, e->timer3, pos);
    }
    if (e->act[3] == 0) {
        flmatGetTrans(&trans.x, (f32 *)&e->mtxCopy);
        to = *(Vec3 *)pos;
        from = *(Vec3 *)pos;
        to.y -= 30.0f;
        if (Grid_FirstTriangleHit(&from.x, &to.x, &trans.x, &normal.x, 0, 0, (u8 *)&kind) != 0) {
            e->act[3] = 1;
            hit.x = pos[0];
            hit.y = 3.0f + trans.y;
            hit.z = pos[2];
            Effect_SpawnStandard(NULL, &hit.x, 0xFFFF, 0x6A, 0, 0x1A193);
            e->act[2] = 1;
        }
    }
}

/* A pose effect that copies the position and matrix of a linked item thing each frame. */
typedef struct LinkedPose {
    s8 pad00;
    s8 visible;             /* 0x001 */
    u8 pad02;
    u8 item;               /* 0x003: the linked item's slot */
    u8 pad04[4];
    u8 step;                /* 0x008 */
    u8 pad09[0x12 - 0x9];
    s16 done;               /* 0x012 */
    u8 pad14[0x28 - 0x14];
    u8 *owner;              /* 0x028 */
    u8 pad2C[0x38 - 0x2C];
    Vec3 pos;               /* 0x038 */
    u8 pad44[0x50 - 0x44];
    Mat44 mat;              /* 0x050 */
    u8 pad90[0x115 - 0x90];
    u8 flags115;            /* 0x115 */
    u8 pad116[0x13F - 0x116];
    u8 stop;                /* 0x13F */
} LinkedPose;

typedef struct {
    u8 pad[0x1C0];
    Mat44 mat;              /* 0x1C0 */
    Vec3 muzzle;            /* 0x200 */
} LinkedItemActor;

typedef struct {
    LinkedItemActor *thing;
    u8 pad[0x3C - 4];
} LinkedItemRef;

extern LinkedItemRef D_3967EC[];

/* Per-frame task: copies the held item's muzzle position and matrix each frame until the item is gone or its
   owner's flag 1 is set, then marks the effect done and clears that flag.
   File 1 only. */
void Effect_FollowHeldItemMuzzle(LinkedPose *e) {
    u8 *owner = e->owner;
    LinkedItemActor *t;

    switch (e->step) {
    case 0:
        e->step++;
        e->visible = 0; /* not drawn */
    case 1:
        if (e->stop != 0 || (t = D_3967EC[e->item].thing) == 0 || (owner[0x115] & 1)) {
            e->step++;
            e->flags115 |= 1;
            e->done = 1;
            owner[0x115] &= 0xFE;
            return;
        }
        e->pos = t->muzzle;
        e->mat = D_3967EC[e->item].thing->mat;
        break;
    }
}

typedef struct ChildTrackPart ChildTrackPart;
s32 Eff_SampleChildTrack(Obj250L *e, ChildTrackPart *p, s32 id, s32 flags);

/* Refreshes the matrix an effect follows from a bone of its target, samples each of its parts into the part flags,
   then steps its two render counters by 2. Returns -1 when the effect is hidden, 1 when the countdown wraps and 0
   otherwise.
   File 1 only. */
s32 Effect_UpdateOnJoint(Obj250L *e) {
    f32 **nodes;
    f32 *node;
    u8 *base;
    s32 i;

    if (e->visible == 0) {
        return -1;
    }
    nodes = (f32 **)((u8 *)((DrawObjFull *)e->target)->model + 0x820);
    if (e->unk4 != 3) {
        flmatCopy((f32 *)&e->mtxCopy, nodes[e->unk5]);
    } else {
        flmatInit((f32 *)&e->mtxCopy);
        node = nodes[e->unk5];
        *(Vec3 *)e->ofs = *(Vec3 *)&node[0xC];
    }
    base = (u8 *)e + 0x114;
    for (i = 0; i < e->nparts; i++) {
        e->unkF4[i] = Eff_SampleChildTrack(e, *(void **)(base + i * 4 + 0x20), *(s16 *)(base + i * 2), e->unk23E);
    }
    e->timer2 += 2;
    e->timer1 -= 2;
    if (e->timer1 < 0) {
        e->timer1 = 0x3B;
        e->timer2 = 0x1E;
        return 1;
    }
    return 0;
}

extern u16 gOptionsRoom[];
s32 Char_StepReadyWeapon(DrawObjFull *o);

/* Tells whether the character's action may move on. A player idle in a zone breaks off first. Then, in step 2 or 5, a
   press of the confirm button picks the next step (3 or 6 inside the motion's frame window, 10 or 11 outside it).
   Last, once the motion has passed its mark (motionPassed 0x80) and an aim button is held, it may ready the weapon.
   File 1 only. */
s32 Char_PickFollowUpOrInterrupt(DrawObjFull *o) {
    if (o->type == ACTOR_TYPE_PLAYER) {
        if (Char_CheckZonesAndIdle(o)) {
            return 1;
        }
    }
    switch (o->act[2]) {
    case 2:
        if (o->aimHeight == 1 && (o->ctrl.pressed & CTRL_CONFIRM)) {
            if (!(o->unk1E4 < 14.0f) && o->unk1E4 <= 26.0f) {
                o->act[2] = 3;
                return 1;
            }
            o->act[2] = 10;
            return 1;
        }
        break;
    case 5:
        if (o->ctrl.pressed & CTRL_CONFIRM) {
            if (!(o->unk1E4 < 12.0f) && o->unk1E4 <= 24.0f) {
                o->act[2] = 6;
                return 1;
            }
            o->act[2] = 11;
            return 1;
        }
        break;
    }
    if (o->motionPassed & 0x80) {
        if (!(o->ctrl.cur & CTRL_AIM_ANY)) {
            return 0;
        }
        if (Char_StepReadyWeapon(o)) {
            return 1;
        }
    }
    return 0;
}


extern Vec3 D_006D5490;

/* Copies the source character's matrix into the owner's two matrix slots, scaling the first by a factor that
   follows the owner's motion frame (motions 0x15E and 0x15F), then moves the second by the source's push turned to
   its facing.
   File 1 only. */
void Task_CopyMatricesScaledByFrame(AnchorJob *job) {
    Vec3 off = D_006D5490;
    AnchorOwner *o = job->owner;
    AnchorSrc *src = job->src;
    f32 scale = 1.0f;
    f32 *m;
    u16 state;
    f32 frame;

    if (o->motionId != 0x15E && o->motionId != 0x15F) {
        job->step = 0xFF;
    }
    switch (job->step) {
    case 0:
        job->step++;
        o->flagsF4[3] = 1;
        src = o->src;
        job->src = src;
    case 1:
        *o->bank->dst[job->slot + 1] = *src->bank->mtx;
        state = o->motionId;
        frame = o->frame;
        if (state == 0x15E && frame < 24.0f) {
            if (frame < 18.0f) {
                job->step = 0xFF;
                return;
            }
            if (frame <= 22.0f) {
                scale = 0.375f * (frame - 18.0f);
            } else {
                scale = 1.5f + -0.25f * (frame - 22.0f);
            }
        } else if (state == 0x15F && !(frame <= 4.0f)) {
            if (frame <= 6.0f) {
                scale = 1.0f + 0.25f * (frame - 4.0f);
            } else if (frame <= 10.0f) {
                scale = 1.5f + -0.375f * (frame - 6.0f);
            } else {
                job->step = 0xFF;
                return;
            }
        }
        if (scale != 1.0f) {
            flmatScale33((f32 *)o->bank->dst[job->slot + 1], scale);
        }
        *o->bank->dst[job->slot] = *src->bank->mtx;
        flvecRotY(&off.x, kTwoPi * (f32)(s32)src->yaw / 65536.0f);
        m = (f32 *)o->bank->dst[job->slot];
        m[12] += off.x * src->push[0];
        m = (f32 *)o->bank->dst[job->slot];
        m[13] += off.y * src->push[1];
        m = (f32 *)o->bank->dst[job->slot];
        m[14] += off.z * src->push[2];
        if (o->done != 0) {
            job->step = 0xFF;
        }
        break;
    default:
        o->done = 1;
        o->flagsF4[3] = 0;
        Task_Free(job);
        break;
    }
}

#include "shot.h"
#include "actord.h"
#include "vu0.h"
#include "movement_2_decls.h"
#include "effect_and_shot_tasks_f1_decls.h"


Shot *Shot_Alloc(s32 last);
void Shot_Update(Shot *s);
extern u16 gOptionsRoom[];

/* Creates a shot for a character in the current room: it flies from the given matrix, position and angles for 180
   frames. `item` picks the shot's kind and sound; `weapon` is stored in it. Does nothing when the character is in
   another room or no shot is free.
   File 1 only. */
void Shot_Create(DrawObjFull *owner, f32 *matrix, f32 *pos, s16 *rot, s32 item, s32 weapon) {
    Shot *s;

    if (owner->room == gOptionsRoom[0] && (s = Shot_Alloc(1)) != NULL) {
        s->active = 1;
        s->type = 9;
        s->item = item;
        s->kind = D_006D56A0[(u8)item][0];
        s->kind += 6;
        s->weapon = weapon;
        s->unk30 = D_006D56A1[(u8)item][0];
        s->update = Shot_Update;
        s->draw = D_00341EB0;
        s->owner = owner;
        s->owner2 = owner;
        s->unk31 = 0x40 - gFreeShotCount;
        s->life = 0xB4;
        *(Vec3 *)s->pos = *(Vec3 *)pos;
        *(Rot4 *)s->rot = *(Rot4 *)rot;
        s->mtx = *(Mat44 *)matrix;
        s->unkC4 = 0;
        s->unkC0 = 0;
        s->unkC8 = 0;
        Attack_StartFromList((DrawObjFull *)s, D_006D56A2[(u8)item][0], 1);
    }
}

typedef struct WalkPose {
    u8 pad00;
    s8 visible;             /* 0x001 */
    u8 pad02[0x8 - 0x2];
    u8 step;                /* 0x008 */
    u8 pad09[0xC - 0x9];
    s16 timer;              /* 0x00C */
    u8 pad0E[0x24 - 0xE];
    struct WalkPose *follow; /* 0x024 */
    u8 pad28[0x38 - 0x28];
    f32 pos[3];             /* 0x038 */
    u8 pad44[0x170 - 0x44];
    f32 floorY;             /* 0x170 */
} WalkPose;

/* Per-frame task: the first step makes the follower effect (or frees itself when none can be made) and sets its
   timer; then every frame it moves by a fixed offset, drops to the floor, places the follower and counts down.
   File 1 only. */
void Effect_WalkOnFloorWithFollower(WalkPose *e) {
    Vec3 a = D_006D5638;
    Vec3 b = D_006D5648;
    WalkPose *follow = e->follow;
    u8 kind;
    Obj250L *work;

    switch (e->step) {
    case 0:
        e->step++;
        e->visible = 0; /* not drawn */
        work = Effect_NewFollowing(e, 0);
        if (work == NULL) {
            Shot_HideAndFree(e);
            break;
        }
        e->follow = (WalkPose *)work;
        e->timer = 0x4B0;
        break;
    case 1:
        Vec3_Add(e->pos, e->pos, &a.x);
        e->pos[1] = e->floorY =Coll_GetFloorHeight(e->pos, &kind, 0xFF);
        Vec3_Add(follow->pos, e->pos, &b.x);
        if (--e->timer < 0) {
            e->step++;
        }
        break;
    }
}

/* The same as Shot_Create but it plays no sound for the new shot.
   File 1 only. */
void Shot_CreateSilent(DrawObjFull *owner, f32 *matrix, f32 *pos, s16 *rot, s32 item, s32 weapon) {
    Shot *s;

    if (owner->room == gOptionsRoom[0]) {
        if ((s = Shot_Alloc(1)) != NULL) {
            s->active = 1;
            s->type = 9;
            s->item = item;
            s->kind = D_006D56A0[(u8)item][0];
            s->kind += 6;
            s->weapon = weapon;
            s->unk30 = D_006D56A1[(u8)item][0];
            s->update = Shot_Update;
            s->draw = D_00341EB0;
            s->owner = owner;
            s->owner2 = owner;
            s->unk31 = 0x40 - gFreeShotCount;
            s->life = 180;
            *(Vec3 *)s->pos = *(Vec3 *)pos;
            *(Rot4 *)s->rot = *(Rot4 *)rot;
            s->mtx = *(Mat44 *)matrix;
            s->unkC4 = 0;
            s->unkC0 = 0;
            s->unkC8 = 0;
        }
    }
}

void Effect_InitParts(Obj250L *p, void *def, void *parts, s32 mask);

/* Spawns child effect 0x65 at the target enemy's bone offset (bone 14 or 21), turned the way the enemy faces and with
   its height at 0; the child's target is the effect passed in.
   File 1 only. */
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
            c->update = Effect_FollowThenFallOff;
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
   File 1 only. */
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
