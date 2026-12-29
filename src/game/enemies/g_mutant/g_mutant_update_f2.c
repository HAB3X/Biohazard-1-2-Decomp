// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > enemies > g mutant > g_mutant_update_f2.c */
/* File 2's G mutant, every frame. File 1 has its own copies in g_mutant_update_f1.c and g_mutant_pattern_choice.c. */

#include "common.h"
#include "g_mutant_update.h"
#include "g_mutant_actions.h"
#include "game_enemies_types.h"
#include "enums/act_g_mutant.h"

/* Sways up to two of the G mutant's parts after a hit: each leans away from where the hit came from, by as much as its
   row of gGMutantPartSways allows, and comes upright again over that row's number of frames times the frame step (6
   times 2 in normal play).

   When the game runs it: once a frame from GMutant_Update. In: t, the G mutant. Out: nothing.
   match: File 1's form, which keeps a pointer to localDir.z, does not fit PAL File 2's disc. */
void GMutant_SwayHitParts(GMutantUpdate *t) {
    Vec3 localDir;
    f32 inv[16];
    s8 i;

    for (i = 0; i < 2; i++) {
        switch (t->knocks[i].state) {
        case 0:
            return;
        case 1:
            if (--t->knocks[i].timer == 0) {
                t->knocks[i].state++;
            }
            break;
        case 2: {
            f32 ax;
            f32 az;

            flmatInvert(inv, t->thing.mtx);
            flvecApplyMat33(&localDir.x, t->thing.hitDir, inv);
            t->knocks[i].state++;
            ax = localDir.x;
            az = localDir.z;
            if (ax < 0.0f) {
                ax *= -1.0f;
            }
            if (az < 0.0f) {
                az *= -1.0f;
            }
            t->knocks[i].vx = gGMutantPartSways[t->knocks[i].arg].x;
            t->knocks[i].vz = gGMutantPartSways[t->knocks[i].arg].z;
            if (!(ax <= az)) {
                t->knocks[i].vx *= localDir.x;
                t->knocks[i].vz *= localDir.z;
            } else {
                t->knocks[i].vz *= localDir.x;
                t->knocks[i].vx *= localDir.z;
            }
            t->knocks[i].dx = -(t->knocks[i].vx / gGMutantPartSways[t->knocks[i].arg].frames);
            t->knocks[i].dz = -(t->knocks[i].vz / gGMutantPartSways[t->knocks[i].arg].frames);
            t->knocks[i].dx /= (s16)gFrameStep;
            t->knocks[i].dz /= (s16)gFrameStep;
            break;
        }
        case 3:
            t->knocks[i].vx += t->knocks[i].dx;
            t->knocks[i].vz += t->knocks[i].dz;
            if (t->knocks[i].dx > 0) {
                if (t->knocks[i].vx >= 0) {
                    t->knocks[i].vx = 0;
                }
            } else {
                if (t->knocks[i].vx <= 0) {
                    t->knocks[i].vx = 0;
                }
            }
            if (t->knocks[i].dz > 0) {
                if (t->knocks[i].vz >= 0) {
                    t->knocks[i].vz = 0;
                }
            } else {
                if (t->knocks[i].vz <= 0) {
                    t->knocks[i].vz = 0;
                }
            }
            if (t->knocks[i].vx == 0 && t->knocks[i].vz == 0) {
                t->knocks[i].state = 0;
                return;
            }
            break;
        }
        Model_SetPartRotation((DrawObjFull *)t, t->knocks[i].arg, &t->knocks[i].vx);
    }
}

/* Runs the G-Mutant for a frame: how far its target is, a hit, its action, the parts a hit pushed, the swelling of
   its joints, the G-Larva it brings in from time to time, its sounds, and what it tells the other players.
   When the game runs it: once a frame while the enemy is in the room (update_slots_f2.c). In: t, the G-Mutant. Out:
   nothing. */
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
        Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->senseRange, 0x35);
    }
    if (t->act[0] != G_MUTANT_ACT_INIT && t->act[0] != G_MUTANT_ACT_DEAD && t->hitPending != 0) {
        GMutant_TakeHit(t);
    }
    if (t->targetHoldFrames != 0) {
        gGMutantAnimSpeed = 1.5f;
    } else {
        gGMutantAnimSpeed = 1.0f;
    }
    gGMutantActions[t->act[0]](t);
    g->oldCues = g->cues;
    GMutant_RunPendingCues(t);
    if (t->skipRootMotion == 0) {
        Enemy_MoveByMotion(t);
    } else {
        memset(t->vel, 0, 0xC);
    }
    Enemy_AddToPushList(t);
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
            if ((s8)GMutant_IsLarvaWaiting() == 0) {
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
        GMutant_ReleaseLarva(&((FlBone **)t->model->blockTable)[joint]->world[3][0], ang[1], 1);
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
    /* match: the pointer cast, so the message is read as an unsigned byte; a plain read or a (u8) cast
       loads it signed. */
    t->params[8] = *(u8 *)&t->tellOthers;
    GMutant_SendAction(t);
}
