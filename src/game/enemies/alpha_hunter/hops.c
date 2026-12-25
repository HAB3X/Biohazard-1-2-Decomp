/* BOTH GAMES | game > enemies > alpha hunter > hops.c */
/* Alpha Hunter (type 22): backward hop, turn-and-pounce leap, and ceiling drop-in arrival.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: Both games.
   Versions: Japanese. */

#include "ver.h"
#include "alpha_hunter.h"
#include "alpha_hunter_actions.h"
#include "capcom/objhead.h"
#include "collection_f2.h"
#include "game_enemies_types.h"
#include "enemy_splash.h"
#include "game_enemies_alpha_hunter_decls.h"
#include "enums/act_alpha_hunter.h"
#ifdef VERSION_F2
#include "hops_f2_names.h"
#endif

/* Written this way so it rebuilds the original exactly; the game plays the same. match: the original passes the hunter,
   which it does not read. */
void AlphaHunter_CountDownCooldowns(Thing *t);
void Enemy_RunKnockbacks();
void Enemy_UpdateTargetRelation(Thing *t, ActorHead *target);
void Zone_Trigger(f32 r, f32 *pos, Thing *o, s32 mask);
void Char_RotatedDisplacement(Thing *o);

/* The hit check the update runs first: File 1's AlphaHunter_TakeHit, File 2's AlphaHunter_TakeHit (still assembly). */
#ifdef VERSION_F2
#define AlphaHunter_TakeHitCheck AlphaHunter_TakeHit
#else
#define AlphaHunter_TakeHitCheck AlphaHunter_TakeHit
#endif

/* The hiding action, in each game's action numbers. */
#define HUNTER_ACT_HIDDEN VER(ALPHA_HUNTER_ACT_RUN_HIDDEN_ACTION, ALPHA_HUNTER_ACT_RUN_HIDDEN_ACTION_F2)


/* Runs the alpha hunter for one frame: points gHunterWork at its work block, remembers where it was, answers a hit,
   sets its collision sphere, runs its action (gAlphaHunterActions), lets zones see it, moves it by its motion and
   tells the other players what changed. An active hunter whose enemy set is not in our room hides (action 5, step 1).
   Both games: File 2 also shows it each frame, lets zones of kind 4 see it and turns its aim.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void AlphaHunter_Update(Thing *t) {
    gHunterWork = (HunterWork *)((u8 *)t + VER(0xCD8, 0xCF0));
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(HunterRot4 *)t->prevRot = *(HunterRot4 *)t->rot;
    t->moveFlags = 0;
    t->skipRootMotion = 0;
    t->noHitTimer = 0;
    t->tellOthers = 0;
#ifdef VERSION_F2
    t->visible = 1; /* drawn */
#endif
    Enemy_UpdateTargetRelation(t, t->target);
    Enemy_DecayKnockDown(t);
    if (t->hitPending != 0 && AlphaHunter_TakeHitCheck(t) != 0) {
        AlphaHunter_SetStepTimers(t);
        Enemy_SendChangedMessage(t, 2);
    }
    t->unkC29 = t->posture;
    t->postureQuat = *gHunterPoseSources[0]->pose0;
    t->quat = t->postureQuat;
    t->prevQuat = t->quat;
    if (t->hp <= 0) {
        t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    } else {
        t->enemyFlags &= ~0x201;
    }
    AlphaHunter_CountDownCooldowns(t);
    gAlphaHunterActions[t->act[0]](t);
    if (t->visible == 1) {
        Zone_Trigger(50.0f, t->pos, t, VER(1, 4));
    }
    if (t->skipRootMotion == 0) {
        Char_RotatedDisplacement(t);
    }
    Enemy_AddToHittableList(t);
    Enemy_RunKnockbacks(t, D_006DAE10, gHunterWork);
#ifdef VERSION_F2
    AlphaHunter_ApplyAimTurns((ActorD *)t);
#endif
    Enemy_SendChangedMessage(t, t->tellOthers);
    Enemy_SendScenarioMessageOnce(t, 0);
    if (t->act[0] != ALPHA_HUNTER_ACT_INIT && (t->act[0] != HUNTER_ACT_HIDDEN || t->act[1] != 1) &&
        gOptions.room != gEnemySets[t->set].room) {
        t->act[0] = HUNTER_ACT_HIDDEN;
        t->act[1] = 1;
        t->act[2] = 0;
        t->act[3] = 0;
    }
}


/* Action 0 of the alpha hunter: sets it up when it appears (shadow, hit shape, collision sphere, aim cleared). Then
   it hides when its enemy set's room is not ours, lies down when the set says it is dead or down, hides behind its
   entrance (unkC2B) when it has one, and otherwise starts moving with fresh step timers and tells the others.
   File 1 only. */
#ifndef VERSION_F2
/* Written this way so it rebuilds the original exactly; the game plays the same. match: the room test reads the
   enemy set rows as bytes, as gEnemySetsDead does.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_Init(Thing *t) {
    Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx);
    t->visible = 1; /* drawn */
    t->moveScale = 1.0f;
    t->unkC80 = 0;
    t->motion = -1;
    t->knockDown = 0;
    t->noFloor = 0;
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->node = 0xFF;
    t->nextNode = 0xFF;
    t->shadowDef = D_0023AB1C[0];
    t->hitShape = D_0023AB20[0];
    t->postureQuat = *gHunterPoseSources[0]->pose0;
    t->quat = t->postureQuat;
    t->prevQuat = t->quat;
    t->collMask = 0x20FFFF;
    t->collMask2 = 0;
    t->lookBone = 0x18;
    t->unk551 = 0xD;
    AlphaHunter_ClearAim(t);
    gHunterWork->pad0[0x10] = 0;
    gHunterWork->pad0[0x24] = 0;
    memset(t->prevAct, 0, 4);
    memset(t->unkC, 0, 8);
    if (gOptions.room != D_0071A052[t->set * 0x60]) {
        t->act[0] = ALPHA_HUNTER_ACT_RUN_HIDDEN_ACTION;
        t->act[1] = 1;
        t->act[2] = 0;
        t->act[3] = 0;
        t->visible = 0; /* not drawn */
        t->partShown[1] = 0;
        t->unk_CA0 = -1;
        t->unk_CA1 = 0xFF;
        return;
    }
    if (gEnemySetsDead[t->set * 0x60] & 3) {
        AlphaHunter_ChangeMotion(t, D_23BEB0[t->unkB9E]);
        t->act[0] = ALPHA_HUNTER_ACT_RUN_DOWN_ACTION;
        t->act[1] = t->unkB9E;
        t->act[2] = 3;
        t->act[3] = 0;
        t->hp = 0; /* no health left */
        t->partShown[1] = 0;
        t->unk_CA0 = -1;
        t->unk_CA1 = 0xFF;
        return;
    }
    if (t->unkC2B != 0) {
        AlphaHunter_ChangeMotion(t, D_23BEB8[t->unkC2B & 0xFF]);
        t->act[0] = ALPHA_HUNTER_ACT_RUN_HIDDEN_ACTION;
        t->act[1] = t->unkC2B;
        t->act[2] = 0;
        t->act[3] = 0;
        t->visible = 0; /* not drawn */
        if (t->unkC2B != 2) {
            t->partShown[1] = 0;
            t->unk_CA0 = -1;
            t->unk_CA1 = 0xFF;
        }
        return;
    }
    AlphaHunter_ChangeMotion(t, 0);
    t->posture = 0;
    t->act[0] = ALPHA_HUNTER_ACT_RUN_MOVE_ACTION;
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
    t->partShown[1] = 0;
    t->unk_CA0 = -1;
    t->unk_CA1 = 0xFF;
    AlphaHunter_SetStepTimers(t);
    t->tellOthers = 1; /* (online) tell the other players' machines */
}
#endif

/* Hops backward (action 1, step 7) at frame 18 with speed 20 opposite its facing direction and 32 upward, falls to the
   floor, plays landing motion 5, and chooses its next target action.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void AlphaHunter_BackHop(Thing *t) {
    f32 floorY;
    u8 kind;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        VER(AlphaHunter_ChangeMotion, AlphaHunter_ChangeMotionF2)(t, 4);
        t->unk32 = 0xFF;
        break;
    case 1:
        t->unk32 = 0xFF;
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (!(t->layers[0].frame < 18.0f)) {
            t->act[2]++; /* on to the next piece */
            t->unkCC = -(Angle_Sin16(t->rot[1]) * 20.0f);
            t->unkD0 = 32.0f;
            t->unkD4 = -(Angle_Cos16(t->rot[1]) * 20.0f);
            t->noFloor = 1; /* it is not put on the floor */
        }
        break;
    case 2:
#ifdef VERSION_F2
        t->noFloor = 1;
#endif
        t->postureQuat = *gHunterPoseSources[0]->pose;
        t->quat = t->postureQuat;
        t->prevQuat = t->quat;
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
#ifdef VERSION_F2
        if (t->layers[0].frame < 30.0f) {
            t->noHitTimer = 0xFF;
        }
#endif
        Vec3_Add(t->pos, t->pos, &t->unkCC);
        t->unkD0 += D_00239E3C;
        if (t->unkD0 <= 0.0f) {
            t->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
#ifdef VERSION_F2
        t->noFloor = 1;
#endif
        t->postureQuat = *gHunterPoseSources[0]->pose;
        t->quat = t->postureQuat;
        t->prevQuat = t->quat;
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        Vec3_Add(t->pos, t->pos, &t->unkCC);
        t->unkD0 += D_00239E3C;
        floorY = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
        if (!(floorY < t->pos[1])) {
            t->act[2]++; /* on to the next piece */
            t->pos[1] = floorY;
            t->noFloor = 0;
            VER(AlphaHunter_ChangeMotion, AlphaHunter_ChangeMotionNoBlendF2)(t, 5);
        }
        break;
    case 4:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            AlphaHunter_ChooseNextAction(t);
        }
        break;
    }
}

/* Turns toward its target during motion 0x16, leaps forward at frame 18, lands once the jump arc and
   motion finish, plays recovery motion 0x17, and picks its next action.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void AlphaHunter_TurnAndPounce(Thing *t) {
    f32 floorY;
    u8 kind;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
#ifdef VERSION_F2
        if (t->targetIsNpc == 2) {
            s32 turn = AlphaHunter_GetTurnToTarget((ActorD *)t, t->target);

            t->timer2 = turn + t->rot[1];
        } else {
            t->timer2 = t->targetAngle + t->rot[1];
        }
#else
        *(s16 *)t->unk10 = t->targetAngle + t->rot[1];
#endif
        VER(AlphaHunter_ChangeMotion, AlphaHunter_ChangeMotionF2)(t, 0x16);
        t->unk32 = 0xFF;
        break;
    case 1:
        t->unk32 = 0xFF;
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        VER(Enemy_TurnBy, Enemy_TurnYawLimited)(&t->actor, *(s16 *)t->unk10 - t->rot[1], 0x800);
        if (!(t->layers[0].frame < 18.0f)) {
            t->act[2]++; /* on to the next piece */
            t->unkCC = Angle_Sin16(t->rot[1]) * 16.0f;
            t->unkD0 = 32.0f;
            t->unkD4 = Angle_Cos16(t->rot[1]) * 16.0f;
            t->contactFlags &= ~1;
            t->noFloor = 1; /* it is not put on the floor */
        }
        break;
    case 2:
#ifdef VERSION_F2
        t->noFloor = 1;
#endif
        t->postureQuat = *gHunterPoseSources[0]->pose;
        t->quat = t->postureQuat;
        t->prevQuat = t->quat;
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
#ifdef VERSION_F2
        if (t->layers[0].frame < 30.0f) {
            t->noHitTimer = 0xFF;
        }
#endif
        Vec3_Add(t->pos, t->pos, &t->unkCC);
        t->unkD0 += D_00239E3C;
        if (t->unkD0 <= 0.0f) {
            t->act[2]++; /* on to the next piece */
            *(s16 *)t->unk10 = 0;
        }
        break;
    case 3:
#ifdef VERSION_F2
        t->noFloor = 1;
#endif
        t->postureQuat = *gHunterPoseSources[0]->pose;
        t->quat = t->postureQuat;
        t->prevQuat = t->quat;
        if (*(s16 *)t->unk10 == 0) {
            Vec3_Add(t->pos, t->pos, &t->unkCC);
            t->unkD0 += D_00239E3C;
            floorY = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
            if (!(floorY < t->pos[1])) {
                t->pos[1] = floorY;
                *(s16 *)t->unk10 = 1;
            }
        }
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0 && *(s16 *)t->unk10 != 0) {
            t->act[2]++; /* on to the next piece */
            t->noFloor = 0;
            VER(AlphaHunter_ChangeMotion, AlphaHunter_ChangeMotionNoBlendF2)(t, 0x17);
        }
        break;
    case 4:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            AlphaHunter_ChooseNextAction(t);
        }
        break;
    }
}

#ifndef VERSION_F2
/* Waits for its enemy set to trigger and its start delay to expire, rises upward while playing
   motion 4, leaps forward along its facing direction, and lands with motion 5.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void AlphaHunter_RiseAndDropIn(Thing *t) {
    Vec3 step = D_006DAF18;
    f32 probe[3];
    f32 floorY;
    u8 kind;

    t->moveFlags = 5;
    t->unk32 = 0xFF;
    t->enemyFlags |= 0x209;
    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0:
        t->visible = 0; /* not drawn */
        if (gEnemySets[t->set].unk2E != 0) {
            t->act[2]++; /* on to the next piece */
            t->unkE = (s16)gEnemySets[t->set].unk41 * 60 / gFrameStep;
            t->unkC2B = 0;
            Enemy_SendChangedMessage(t, 0x32);
        }
        break;
    case 1:
        if (--t->unkE <= 0) {
            t->act[2]++; /* on to the next piece */
            t->visible = 1; /* drawn */
            t->unkE = t->params[5] * 10;
            AlphaHunter_ChangeMotionNoBlend(t, 4);
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        t->pos[1] += 16.0f;
        if (--t->unkE <= 0) {
            t->act[2]++; /* on to the next piece */
            flvecRotY(&step, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
            *(Vec3 *)&t->unkCC = step;
            t->unkD0 = 16.0f;
            gHunterWork->startY = t->pos[1];
        }
        break;
    case 3:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        Vec3_Add(t->pos, t->pos, &t->unkCC);
        t->unkD0 += D_00239E3C;
        probe[0] = 0.0f;
        probe[1] = -2000.0f;
        probe[2] = 0.0f;
        Vec3_Add(probe, probe, t->pos);
        if (Coll_IsLineBlocked(t->pos, probe, 0xFF, 0x81) == 1) {
            floorY = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
            if (!(floorY < t->pos[1])) {
                t->act[2]++; /* on to the next piece */
                t->noFloor = 0;
                t->pos[1] = floorY;
                AlphaHunter_ChangeMotion(t, 5);
            }
        } else if (!(gHunterWork->startY < t->pos[1])) {
            t->act[2]++; /* on to the next piece */
            t->noFloor = 0;
            AlphaHunter_ChangeMotion(t, 5);
        }
        break;
    case 4:
        t->noFloor = 0;
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            AlphaHunter_StartIdleOrRoam(t);
        }
        break;
    }
}
#endif
