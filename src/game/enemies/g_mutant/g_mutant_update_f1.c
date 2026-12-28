/* FILE 1 ONLY | game > enemies > g mutant > g_mutant_update_f1.c */
/* The G-Mutant (enemy type 29), File 1: what it does every frame. File 2 has its own copy in g_mutant_update_f2.c.
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "g_mutant_update_f1.h"
#include "g_mutant_actions.h"
#include "game_enemies_types.h"
#include "enums/act_g_mutant.h"

/* Runs the G-Mutant for a frame: how far its target is, a hit, its action, the parts a hit pushed, the swelling of
   its joints, the G-Larva it brings in from time to time, its sounds, and what it tells the other players.
   When the game runs it: once a frame while the enemy is in the room (update_slots_f1.c). In: t, the G-Mutant. Out:
   nothing.
   Name: worked out from what it does (its twin in File 2 has it).

   Games: File 1 only.
   Versions: Japanese. */
void GMutant_Update(Thing *t) {
    GMutantUpdate *g = (GMutantUpdate *)t;
    s16 ang[4];
    s8 behind;
    u8 slot;
    u8 joint;

    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(HunterRot4 *)t->prevRot = *(HunterRot4 *)t->rot;
    t->moveFlags = 0x10;
    t->noFloor = 0;
    t->skipRootMotion = 0;
    t->noHitTimer = 0;
    t->tellOthers = 0;
    t->enemyFlags &= ~0x201;
    if ((gGMutantTarget = t->target) != NULL) {
        t->targetDist = Enemy_GetPlayerDistance(t, (s8)((Thing *)gGMutantTarget)->kind);
    }
    Enemy_DecayKnockDown(t);
    GMutant_NextStaggerMotion(t);
    if (t->act[0] != G_MUTANT_ACT_HURT && t->act[0] != G_MUTANT_ACT_DEAD) {
        Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0x35);
    }
    if (t->act[0] != G_MUTANT_ACT_INIT && t->act[0] != G_MUTANT_ACT_DEAD && t->hitPending != 0) {
        GMutant_TakeHit(t);
    }
    if (t->targetHoldFrames != 0) {
        D_0023BF20 = 1.5f;
    } else {
        D_0023BF20 = 1.0f;
    }
    D_006E04E0[t->act[0]](t);
    g->oldCues = g->cues;
    GMutant_RunPendingCues(t);
    if (t->skipRootMotion == 0) {
        Enemy_MoveByMotion(t);
    } else {
        memset(t->vel, 0, 0xC);
    }
    Enemy_AddToHittableList(t);
    GMutant_SwayHitParts(g);
    if (t->hp <= 0) {
        t->enemyFlags |= 0x201;
    } else {
        t->enemyFlags &= ~0x201;
    }
    for (gLoopIndex = 0; gLoopIndex < 22; gLoopIndex++) {
        GMutant_SwellJoint(t, (u8)gLoopIndex);
    }
    if (GMutant_CanAct(t) && t->act[0] != G_MUTANT_ACT_HURT && t->act[0] != G_MUTANT_ACT_DEAD) {
        behind = GMutant_LookBehind(t);
        if (--g->throwWait <= 0) {
            if ((s8)GMutant_IsOneWaiting() == 0) {
                g->throwWait = g->throwEvery;
            } else {
                g->cues |= 4;
                g->throwWait = g->throwEvery;
                g->place = random_number(1) & 3;
                if (behind < 0) {
                    g->player = t->targetIndex;
                }
                t->tellOthers = 0x12;
            }
        }
    }
    slot = D_0023AD08[g->place];
    gGMutantJointScales[slot].stopFlag = 1;
    gGMutantJointScales[slot].stepIdx = 0;
    Geom_PitchAndHeadingTo(ang, gPlayers[g->player].pos, t->pos);
    joint = gGMutantScaleJoints[slot].joint;
    if (g->moveWait != 0 && --g->moveWait <= 0) {
        GMutant_MoveWaitingOne(&((FlBone **)t->model->blockTable)[joint]->world[3][0], ang[1], 1);
        g->sound = 5;
        g->soundWait = 20 / gFrameStep;
    }
    if (g->burstWait != 0 && --g->burstWait <= 0) {
        Effect_SpawnFloorBurst(t, &((FlBone **)t->model->blockTable)[joint]->world[3][0], 1);
    }
    if (g->touched != 0) {
        g->sound = 11;
        g->soundWait = 2 / gFrameStep;
    }
    if (g->soundWait != 0 && --g->soundWait <= 0) {
        request_spatial_actor_sound_bank12(t, g->sound, 0);
        if (g->sound == 5 || g->sound == 2) {
            request_spatial_actor_sound_bank12(t, 6, 0);
        }
        g->soundWait = 0;
    }
    if (t->targetHoldFrames != 0) {
        if (--t->targetHoldFrames == 0) {
            if (t->act[0] == G_MUTANT_ACT_ATTACK) {
                t->targetHoldFrames = 1;
            }
        }
    } else {
        t->enemyFlags &= ~0x20;
    }
    GMutant_SendAction(t);
}
