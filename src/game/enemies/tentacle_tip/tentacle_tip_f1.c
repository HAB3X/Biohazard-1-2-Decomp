/* FILE 1 ONLY | game > enemies > tentacle tip > tentacle_tip_f1.c */
/* Severed tentacle tip (type 55).
 *
 * t->act[0] is its action, t->act[1] the step of that action and t->act[2] the sub-step, where in the step it is:
 *
 *   action 1  moving     steps 0 to 2 idle, 3 waits with a target, 4 and 5 crawl to it, 6 turns to it, 7 and 8 go
 *                        for a pickup
 *   action 2  attacking
 *   action 4  dying      step 3 fades it out
 *   action 5  hidden, or coming back: step 4 waits for its enemy set, 6 for a target, 8 for its respawn point */

#include "common.h"
#include "enemy.h"
#include "gamedecl.h"
#include "vu0.h"
#include "object.h"
#include "thing.h"
#include "capcom/objhead.h"
#include "actor_step.h"
#include "caterpillar.h"
#include "collection_f2.h"
#include "regis_licker.h"
#include "game_enemies_tentacle_tip_decls.h"
#include "game_enemies_tentacle_tip_file_types.h"
#include "enums/act_tentacle_tip.h"

/* Four angles copied as one value. */
typedef struct {
    s16 x, y, z, w;
} TentacleRot4;


extern u16 gOptionsRoom[];                /* the room, its variant */

s32 get_first_room_owner(s32 room);
u8 ItemActor_FindNearestToPos(f32 *pos, f32 *out);
void Actor_SetTrackRestartMarks(Thing *t);
s32 Actor_AdvanceMotionTracks(Thing *t, f32 speed);
void Variant_KeepOrPickMotion(Thing *t, s32 motion, f32 start);
void TentacleTip_StartActionSavingOld(Thing *t, s32 act, s32 step);
void Enemy_SendChangedMessage(Thing *t, s32 n);
void request_spatial_actor_sound_bank12(Thing *t, s32 sound, s32 a);
void TentacleTip_ChooseAction(Thing *t);
s16 Enemy_GetTargetAngle(Thing *t, ActorHead *target);
s32 TentacleTip_HandleHit(Thing *t);
void TentacleTip_SetStepTimers(Thing *t);
void TentacleTip_CheckPoolFloor(Thing *t);
void TentacleTip_ApplyRootMotion(Thing *t);
f32 Enemy_GetScale(Thing *t);
SpawnRecord *Epp_LookUpRespawnPoint(u16 a, u16 b, u16 slot);
void spawn_linked_effects_72_73_74(Thing *t);

/* Stays in motion 0, visible, until its enemy set may start (byte 0x2E). Then, if it is ours to run and a pickup is
   near, it starts action 5, step 5 with the pickup's number in act[3] and tells the others.
   File 1 only. */
void TentacleTip_WaitForItem(Thing *t) {
    u8 pick;
    u8 owner;

    t->moveFlags |= 1; /* for this frame: walls do not stop it */
    t->noHitTimer = 0;
    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 1; /* drawn */
        Variant_KeepOrPickMotion(t, 0, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        owner = gGamePlayerNo[0];
        if (owner == get_first_room_owner(t->room) && gEnemySets[t->set].released != 0) {
            pick = ItemActor_FindNearestToPos(t->pos, t->goalPos);
            if (pick != 0) {
                t->unkC2B = 6;
                gEnemySets[t->set].hiddenStep = 6;
                Enemy_SendChangedMessage(t, 0x32);
                TentacleTip_StartActionSavingOld(t, 5, 5);
                t->act[3] = pick;
            }
        }
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Heads its route at the pickup of act[3] and stays in motion 0 (sound 9 at frame 14) until another pickup, or none, is
   the nearest one. After a wait it then goes for the new one (action 1, step 7) or for its target.
   File 1 only. */
void TentacleTip_HeadForItem(Thing *t) {
    u8 pick;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Variant_KeepOrPickMotion(t, 0, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        t->pickup = t->act[3];
        t->goalPosVec = *(Vec3 *)D_3967D8[t->pickup];
        break;
    case 1:
        pick = ItemActor_FindNearestToPos(t->pos, t->goalPos);
        if (t->pickup != pick) {
            t->act[2]++; /* on to the next piece */
            t->pickup = pick;
        }
        if (t->layers[0].frame == 14.0f) {
            request_spatial_actor_sound_bank12(t, 9, 0);
        }
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    case 2:
        if (--t->timer1 < 0) {
            if (t->pickup == 0) {
                TentacleTip_ChooseAction(t);
            } else {
                TentacleTip_StartActionSavingOld(t, 1, 7);
                t->act[3] = t->pickup;
            }
        }
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* The tentacle tip's frame: keeps its old position and angles, looks at its target, answers a hit, runs the function of
   its current action, moves it and tells the others what it did.
   File 1 only. */
void TentacleTip_Update(Thing *t) {
    s32 r;
    void *target;

    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(TentacleRot4 *)t->prevRot = *(TentacleRot4 *)t->rot;
    t->moveFlags = 0x14;
    t->noFloor = 0;
    t->skipRootMotion = 0;
    t->noHitTimer = 0;
    t->tellOthers = 0;
    t->enemyFlags &= ~0x100;
    t->enemyFlags |= 0x201; /* partners ignore it (0x200); flag 1 is not known yet */
    target = t->target;
    if (target != NULL) {
        t->targetDist = Enemy_MeasureTargetDistance(t, target);
        t->targetAngle = Enemy_GetTargetAngle(t, target);
    }
    if (t->hitPending != 0) {
        r = TentacleTip_HandleHit(t) & 0xFF;
        if (r != 0) {
            if (r == 1) {
                TentacleTip_SetStepTimers(t);
            }
            Enemy_SendChangedMessage(t, 2);
        }
    }
    TentacleTip_CheckPoolFloor(t);
    TentacleTip_HideInScenario1C(t);
    D_006D80E0[t->act[0]](t);
    if (t->skipRootMotion == 0) {
        TentacleTip_ApplyRootMotion(t);
    } else {
        memset(t->pad0C0, 0, 0xC);
    }
    Enemy_SendChangedMessage(t, t->tellOthers);
    if (is_session_submode_1_or_2() == 1) {     /* match: the answer goes unused, but the test stays */
        return;
    }
}

/* Hides it with full health and, after a wait, puts it at its respawn point (number 0xBB5), or 400 above the floor when
   the room has none, and starts action 5, step 9.
   File 1 only. */
void TentacleTip_Respawn(Thing *t) {
    SpawnRecord *record;
    f32 f;

    t->moveFlags |= 1; /* for this frame: walls do not stop it */
    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 0; /* not drawn */
        t->color[0] = t->color[1] = t->color[2] = 0xFF;
        t->hp = t->maxHp;
        f = Enemy_GetScale(t);
        t->scale[2] = f;
        t->scale[1] = f;
        t->scale[0] = f;
        t->knockDown = 0;
        gEnemySets[t->set].dead = 0;
        break;
    case 1:
        if (--t->timer1 < 0) {
            record = Epp_LookUpRespawnPoint(gOptionsRoom[0],
                    gOptionsRoom[1],
                                                                                     t->params[9]);
            if (record != NULL) {
                t->pos[0] = record->pos[0];
                t->pos[1] = record->pos[1];
                t->pos[2] = record->pos[2];
                t->rot[1] = record->yaw;
            } else {
                t->pos[1] = 400.0f + t->floorY;
            }
            t->unkC2B = 0xA;
            gEnemySets[t->set].hiddenStep = 0xA;
            Enemy_SendChangedMessage(t, 0x32);
            TentacleTip_StartActionSavingOld(t, 5, 9);
        }
        break;
    }
}

/* Fades it out over a second, getting flatter as it goes, then starts action 5, step 8. Coming from action 2 it also
   starts effects 0x72 to 0x74 and sound 0xC.
   File 1 only. */
void TentacleTip_FadeOut(Thing *t) {
    f32 f;
    s32 n;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->color[0] = t->color[1] = t->color[2] = 0xFF;
        f = Enemy_GetScale(t);
        t->scale[2] = f;
        t->scale[1] = f;
        t->scale[0] = f;
        t->timer1 = t->timer3 = 60 / gFrameStep;
        t->hp = 0; /* no health left */
        if (t->prevAct[0] == 2) {
            spawn_linked_effects_72_73_74(t);
            request_spatial_actor_sound_bank12(t, 0xC, 0);
        }
        break;
    case 1:
        if (--t->timer1 <= 0) {
            t->unkC2B = 9;
            gEnemySets[t->set].hiddenStep = 9;
            Enemy_SendChangedMessage(t, 0x32);
            TentacleTip_StartActionSavingOld(t, 5, 8);
        } else {
            n = t->timer1 * 0xFF / t->timer3;
            t->color[0] = t->color[1] = t->color[2] = n;
            t->scale[1] = (f32)t->timer1 / (f32)t->timer3;
        }
        break;
    }
    Actor_AdvanceMotionTracks(t, 0.0f); /* speed 0: hold the animation on its frame */
}

/* Answers a hit: takes the damage it was dealt and, when that kills the tip, marks its enemy set as dead, starts
   the step of action 4 that suits how it was hit and what it was doing, and returns 1; otherwise returns 0.
   File 1 only. */
s32 TentacleTip_HandleHit(Thing *t) {
    void *held = Enemy_FindAttacker(t);

    t->attacker = held;
    if (*(s32 *)&t->pad120[0x138 - 0x120] <= 0) {
        return 0;
    }
    gHitEffects[t->hitKind](t, 0x37);
    request_spatial_actor_sound_bank12(t, 6, 0);
    if (*(s32 *)&t->pad120[0x138 - 0x120] > 0) {
        Player_ClearFrameCounterD2C(held);
    }
    if ((s8)Enemy_ApplyHitDamage(t, held, 1000) == 1) {
        gEnemySets[t->set].dead = 1;
    } else {
        return 0;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    if (t->act[0] == TENTACLE_TIP_ACT_RUN_ATTACK_ACTION) {
        t->parts[33] |= 1;
        t->act[0] = 4;
        t->act[1] = 2;
    } else if (t->act[0] == 4) {
        return 0;
    } else if (t->act[0] == 5 && t->act[1] == 4) {
        t->act[0] = 4;
        t->act[1] = 4;
    } else {
        t->act[0] = 4;
        if (t->hitStrength == 2) {
            t->act[1] = 0;
        } else {
            t->act[1] = 1;
        }
    }
    t->act[2] = 0;
    t->act[3] = 0;
    return 1;
}
