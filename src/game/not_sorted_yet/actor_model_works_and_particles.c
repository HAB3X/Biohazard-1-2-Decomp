/* BOTH GAMES | game > not sorted yet > actor_model_works_and_particles.c */
/* Effects bound to an actor: three model works (one bound to a joint), linked effects 0x72 to 0x74, a burst of
   small effects 0xB9, and the coloured particle with its local motion. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "zone.h"
#include "item.h"
#include "shot.h"
#include "effect.h"
#include "options.h"
#include "thing.h"
#include "vu0.h"
#include "shot_pose.h"
#include "alpha_hunter_actions.h"
#include "batch_gameplay_step.h"
#include "enemy_update.h"
#include "enemy_ai.h"
#include "low_detail_zombie.h"
#include "game_effects_decls.h"
#include "game_effects_pool_decls.h"
#include "neptune_shark.h"
#include "game_not_sorted_yet_decls.h"
#include "zone_proxy_and_fixed_pose_decls.h"

/* The step an effect takes toward its target colour each frame, from 0xCC. */
typedef struct {
    u8 pad0[0xCC];
    f32 step[3];
} BurstStep;
/* The motion fields of an effect with a local offset. */
typedef struct {
    u8 pad0[0x94];
    s16 angleZ;         /* 0x94 */
    u8 pad96[0xC0 - 0x96];
    f32 vel[3];         /* 0xC0 */
    f32 accel[3];       /* 0xCC */
    f32 local[3];       /* 0xD8: offset turned by the effect's own angle */
    u8 padE4[4];
    f32 floor;          /* 0xE8 */
    u8 padEC[0x234 - 0xEC];
    s32 angle;          /* 0x234 */
} LocalMotionView;
/* The motion and look fields of a model-bound effect. */
typedef struct {
    u8 pad0[0x90];
    s16 angle[3];       /* 0x90 */
    u8 pad96[0xC0 - 0x96];
    f32 speed;          /* 0xC0 */
    u8 padC4[0xD8 - 0xC4];
    f32 local[3];       /* 0xD8 */
    u8 padE4[0xEC - 0xE4];
    f32 height;         /* 0xEC */
} ModelBoundView;
extern u8 Effect_DrawQueuedPart[];
void func_00542D00(Thing *e);
Obj250L *Effect_AllocForId(s16 id);
typedef struct {
    u8 pad0[0x820];
    Mat44 *bones[1];    /* 0x820 */
} BoneModel;
void integrate_local_effect_motion(Obj250L *e);

/* Returns its argument unchanged; keeps the compiler from folding the value away.
   Both games. */
static inline s32 Identity_S32(s32 v) {
    return v;
}

#ifdef VERSION_F1
s32 Effect_UpdateOnJoint(Obj250L *e);
void release_room_gated_effect_resources(Obj250L *e);
void Effect_AdjustPartFade(Obj250L *e, f32 delta);
#endif

/* Spawns three to six small effects (id 0xB9) at a point, each with a random start of 0 to 7 frames, hanging 5 units
   above the source's height and following the source.
   File 1 only. */
void spawn_effect_b9_burst(DrawObjFull *src, f32 *at) {
    Obj250L *e;
    s32 i;
    s32 count = (random_number(1) & 3) + 3;

    for (i = 0; i < count; i++) {
        e = Effect_Spawn(0, at, 0, 0xB9, 0, 0x1A193, func_00542D00);
        if (e != NULL) {
            e->kind = 0xB;
            e->unk4 = 0x80;
            e->unk5 = 3;
            e->visible = 0; /* not drawn */
            e->unkE8 = 5.0f + src->pos[1];
            e->timer0 = random_number(1) & 7;
            e->target = src;
        }
    }
}

/* Puts three linked effects at 5 units above an actor: 0x74 turned a quarter turn from its heading and bound to the
   actor, and 0x72 and 0x73 unturned, numbered 0, 1 and 2, each with the same colour override.
   Both games. */
void spawn_linked_effects_72_73_74(DrawObjFull *o) {
    f32 at[3];
    Mat44 m;
    Obj250L *e;

    *(Vec3 *)at = *(Vec3 *)o->pos;
    at[1] += 5.0f;
    flmatInit(m.m[0]);
    Mtx_SetAngles(0x4000, o->rot[1], 0, &m);
    e = Effect_Spawn(
        &m, at, 0xFF, 0x74, 0, 0x1A193, Effect_UpdateParentBoundFadeAndEmit);
    if (e != NULL) {
        e->unk4 = 0;
        e->target = o;
        Effect_SetTint(e, D_00239D7C, 0.0f, 0.0f);
    }
    e = Effect_SpawnStandard(0, at, 0, 0x72, 0, 0x1A193);
    if (e != NULL) {
        e->unk4 = 1;
        Effect_SetTint(e, D_00239D7C, 0.0f, 0.0f);
    }
    e = Effect_SpawnStandard(0, at, 0, 0x73, 0, 0x1A193);
    if (e != NULL) {
        e->unk4 = 2;
        Effect_SetTint(e, D_00239D7C, 0.0f, 0.0f);
    }
}

/* Creates three effects on an actor (resources 0x70, 0x6E and 0x6F). The first gets the second colour of the model's
   first material and the step per frame that brings the model from its start colour to it in 120 frames; the model
   then takes the start colour.
   Both games. */
void create_three_model_works(DrawObjFull *o, s32 arg) {
    Obj250L *main;
    Obj250L *helper;
    Material *mat;

    if ((main = Effect_AllocForId(0x70)) != NULL) {
        if ((helper = Effect_AllocForId(0x6E)) != NULL) {
            Effect_InitOwnerEffect(helper, 1, arg, o);
        }
        if ((helper = Effect_AllocForId(0x6F)) != NULL) {
            Effect_InitOwnerEffect(helper, 2, arg, o);
        }
        Effect_InitOwnerEffect(main, 0, arg, o);
        mat = &gMaterials[((Slot1468 *)o->model)->ids[0]];
        main->velocity[0] = mat->col2[0];
        main->velocity[1] = mat->col2[1];
        main->velocity[2] = mat->col2[2];
        ((BurstStep *)main)->step[0] = (mat->col2[0] - D_00239D14) / 120.0f;
        ((BurstStep *)main)->step[1] = (mat->col2[1] - D_00239D18) / 120.0f;
        ((BurstStep *)main)->step[2] = (mat->col2[2] - D_00239D18) / 120.0f;
        set_three_model_instance_scale_fields(o, D_00239D14, D_00239D18, D_00239D18);
    }
}

/* Step 0 of the coloured particle (Effect_SpawnRandomColourParticle): shortens its life by a random even amount,
   puts it within 15 units of its bone on the character (kind 3: within 7 of its offset), gives it a random turn and
   spin, a rise that grows with its kind and a slow drift, then moves it once (step 1 does so from then on).
   File 1 only. */
void Effect_StartColourParticle(Obj250L *e) {
    LocalMotionView *v = (LocalMotionView *)e;
    Mat44 *m;
    s16 r;

    e->act[0] = 1;
    e->visible = 1; /* drawn */
    r = random_number(1) & 0xE;
    if (r >= e->unk240) {
        r = 0;
    }
    e->timer1 -= r;
    e->timer2 = r;
    if (e->unk5 != 3) {
        m = ((BoneModel *)((DrawObjFull *)e->target)->model)->bones[e->unk32[0]];
        e->pos.x = m->m[3][0] + ((random_number(1) & 0x1F) - 0xF);
        e->pos.y = m->m[3][1] + ((random_number(1) & 0x1F) - 0xF);
        e->pos.z = m->m[3][2] + ((random_number(1) & 0x1F) - 0xF);
    } else {
        e->pos.x = e->ofs[0] + ((random_number(1) & 0xF) - 7);
        e->pos.y = e->ofs[1] + ((random_number(1) & 0xF) - 7);
        e->pos.z = e->ofs[2] + ((random_number(1) & 0xF) - 7);
    }
    v->angle = random_number(1);
    v->accel[0] = 0.0f;
    v->accel[1] = D_00239D20;
    v->accel[2] = 0.0f;
    v->angleZ = random_number(1);
    v->vel[0] = 0.0f;
    switch (e->unk5) {
    case 0:
        v->vel[1] = random_number(1) & 3;
        v->vel[2] = (random_number(1) & 3) / 10.0f;
        break;
    case 1:
        v->vel[1] = 1.0f + (random_number(1) & 3);
        v->vel[2] = (random_number(1) & 0xF) / 10.0f;
        break;
    case 2:
        v->vel[1] = 3.0f + (random_number(1) & 7);
        v->vel[2] = (random_number(1) & 0x1F) / 10.0f;
        break;
    case 3:
        v->vel[1] = 3.0f + (random_number(1) & 3);
        v->vel[2] = (random_number(1) & 0x1F) / 10.0f;
        break;
    }
    e->unkF0 = D_00239D24;
    integrate_local_effect_motion(e);
}

/* Moves an effect's local offset by its speed (which accelerates), places the effect at its position plus the offset
   turned by its own angle, and when it falls to the floor level puts it on it, turns it a quarter turn left or right
   at random and starts its 15-frame end.
   File 1 only. */
void integrate_local_effect_motion(Obj250L *e) {
    LocalMotionView *v = (LocalMotionView *)e;
    f32 turned[3];
    Mat44 m;

    flmatInit(m.m[0]);
    Mtx_SetAngles(0, v->angle, 0, &m);
    flvecApplyMat33(turned, v->local, m.m[0]);
    e->ofs[0] = e->pos.x + turned[0];
    e->ofs[1] = e->pos.y + turned[1];
    e->ofs[2] = e->pos.z + turned[2];
    v->local[0] += v->vel[0];
    v->local[1] += v->vel[1];
    v->local[2] += v->vel[2];
    v->vel[0] += v->accel[0];
    v->vel[1] += v->accel[1];
    v->vel[2] += v->accel[2];
    if (e->ofs[1] <= v->floor) {
        e->ofs[1] = v->floor;
        v->angleZ = !(random_number(1) & 1) ? 0xC000 : 0x4000;
        e->timer3 = 0xF;
        e->act[0] = 2;
    }
    Effect_TurnParts(e);
}

/* Starts an effect bound to a joint (by its number) of the actor it follows: visible, step 1, with a copy of the
   joint's matrix, lifted by its table value less 0 to 5, scale 1, for 15 frames. Kinds 1 and 2 get flag 1, the
   others flags 0x21 and a height of 10.
   Both games. */
/* Written this way so it rebuilds the original exactly; the game plays the same. match: the joint table address goes
   through an identity inline so the index is added first.
   Games: Both games.
   Versions: Japanese. */
void init_model_bound_effect(Obj250L *e) {
    DrawObjFull *parent = e->target;
    ModelBoundView *v = (ModelBoundView *)e;
    f32 speed;

    e->visible = 1; /* drawn */
    e->act[0] = 1;
    e->act[2] = 0;
    e->act[3] = 0;
    if (e->unk32[0] == 0 || e->timer3 != -1) {
        speed = D_00239D1C;
        e->unkF0 = speed;
        v->speed = speed;
    }
    e->ofs[0] = 0;
    e->ofs[1] = 0;
    e->ofs[2] = 0;
    v->local[0] = 0;
    v->local[1] = D_006D5690[e->unk4] - random_number(1) % 6;
    v->local[2] = 0;
    v->angle[2] = 0;
    v->angle[1] = 0;
    v->angle[0] = 0;
    e->velocity[2] = 1.0f;
    e->velocity[1] = 1.0f;
    e->velocity[0] = 1.0f;
    flmatCopy(e->mtxCopy.m[0], (*(Mat44 **)(Identity_S32((s32)parent->model) + (e->unk5 << 2) + 0x820))->m[0]);
    e->mtx = &e->mtxCopy;
    if (e->unk4 == 1 || e->unk4 == 2) {
        e->unk23E = 1;
    } else {
        e->unk23E = 0x21;
        v->height = 10.0f;
    }
    e->timer0 = 0xF;
    e->draw = Effect_DrawQueuedPart;
    e->owner = parent;
}

#ifdef VERSION_F1
/* Steps one of the three model works create_three_model_works makes. The main one (kind 0, then 4) puts out a
   helper 0x6E every 15 frames while it follows its joint; kinds 1 to 3 just follow it. Once it is fading (act[1]),
   after its wait the main one goes to kind 4 and moves the model's scale one step toward its target each frame,
   and every fading work loses opacity until it hides.
   File 1 only. */
void Effect_UpdateModelWork(Obj250L *e) {
    Obj250L *p;
    DrawObjFull *owner = e->target;

    switch (e->unk4) {
    case 4:
    case 0:
        if (--e->timer0 == 0) {
            e->timer0 = 0xF;
            if ((p = Effect_AllocForId(0x6E)) != NULL) {
                Effect_InitOwnerEffect(p, 1, e->unk5, owner);
                if (e->unk32[0] != 0) {
                    p->unk32[0] = 1;
                    p->act[1] = 1;
                    p->timer3 = -1;
                    *(f32 *)&p->unk_C0 = *(f32 *)&e->unk_C0;
                    p->unk214 -= p->unkF0 * (f32)(u32)e->act[3];
                }
            }
        }
        Effect_UpdateOnJoint(e);
        break;
    case 1:
        if (Effect_UpdateOnJoint(e)) {
            e->act[0] = 3;
        }
        break;
    case 2:
        Effect_UpdateOnJoint(e);
        break;
    case 3:
        if (Effect_UpdateOnJoint(e)) {
            e->act[0] = 3;
        }
        break;
    default:
        release_room_gated_effect_resources(e);
        break;
    }
    if (e->act[1] != 0) {
        if (e->timer3 < 0) {
            switch (e->unk4) {
            case 0:
                if (e->act[2] == 0) {
                    e->act[2] = 1;
                } else {
                    e->unk4 = 4;
                }
                break;
            case 4:
                e->act[3]++;
                /* Written this way so it rebuilds the original exactly; the game plays the same. match: the third
                   argument reads the same float through the pair it starts (two views of one address, so the
                   compiler loads it again, as the original does) */
                set_three_model_instance_scale_fields(owner,
                    D_00239D14 + ((BurstStep *)e)->step[0] * (f32)(u32)e->act[3],
                    D_00239D18 + ((BurstStep *)e)->step[1] * (f32)(u32)e->act[3],
                    ((f32 *)&D_00239D14)[1] + ((BurstStep *)e)->step[2] * (f32)(u32)e->act[3]);
            case 1:
            case 2:
                e->unk214 -= e->unkF0;
                if (e->unk214 < 0.0f) {
                    e->unk214 = 0.0f;
                    e->visible = 0; /* not drawn */
                    e->act[0] = 3;
                }
                Effect_AdjustPartFade(e, -*(f32 *)&e->unk_C0);
                *(f32 *)&e->unk_C0 += e->unkF0;
                break;
            }
        } else {
            e->timer3--;
        }
    }
}
#endif
