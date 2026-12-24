/* BOTH GAMES | game > enemies > g mutant > shared_actions.c */
/* G-Mutant (type 29): setting it up, the heavy-hit sequence, walking and chasing along its route, the multi-step
   stagger sequence, taking a hit and the pending hit cues, shared by both games. */

#include "g_mutant.h"
#include "g_mutant_actions.h"
#include "enums/act_g_mutant.h"

/* Whether GMutant_ChaseAlongRoute's pivot (step 2) ends on this frame's view test: File 1 ends it once the waypoint
   is within the narrow cone ahead, File 2 once it is outside it. */
#ifdef VERSION_F2
#define GMUTANT_PIVOT_ENDS(inView) ((inView) == 0)
#else
#define GMUTANT_PIVOT_ENDS(inView) ((inView) != 0)
#endif

/* The turn toward a point that GMutant_ChaseAlongRoute ends with: File 2 calls its own copy (still assembly). */
#ifdef VERSION_F2
#define GMUTANT_TURN_TOWARD Enemy_TurnTowardPosF2
#else
#define GMUTANT_TURN_TOWARD Enemy_TurnTowardPos
#endif

/* Whether a hit may make it flinch at random (GMutant_TakeHit): File 2 also needs it off its death route and outside
   motions 0x143 and 0x13C (the death-route test read as a byte, as the original does). */
#ifdef VERSION_F2
#define GMUTANT_MAY_FLINCH(t, g) \
    (!(u8)GMutant_IsInDeathRouteStep(t) && (g)->motionTag != 0x143 && (g)->motionTag != 0x13C)
#else
#define GMUTANT_MAY_FLINCH(t, g) 1
#endif

/* Initializes a G-Mutant instance: picks an active player target, builds its initial matrix and collision capsules,
   clears its work buffers, and starts action 4 if already defeated or action 1 otherwise.
   Both games. */
void GMutant_Init(Thing *t) {
    GMutantActor *g = (GMutantActor *)t;

    t->target = gGMutantTarget = &gPlayers[Enemy_FindFirstPlayerInPlay(t)];
    Mtx_SetAngles(t->rot[0], t->rot[1], t->rot[2], (Mat44 *)t->mtx);
    t->visible = 1; /* drawn */
    g->drawReady = 1;
    t->moveScale = 1.0f;
    t->unkC80 = 0;
    t->unk520 = -1;
    t->knockDown = 0;
    g->cueMask = 0;
    g->seenFlag = 0;
    g->attackByte = 0;
    g->burstTicks = 0;
    t->enemyFlags = 0;
    t->nextNode = 0;
    t->node = 0;
    t->targetIndex = 0;
    g->hitPlayerIdx = 0;
    t->enemyFlags |= 0x201; /* partners ignore it (0x200); flag 1 is not known yet */
    t->maxHp = t->hp;
    for (gLoopIndex = 0; gLoopIndex < t->anims->per; gLoopIndex++) {
        t->layers[gLoopIndex].unk10[0xB] = 0;
    }
    g->patRow = 0;
    g->patCol = 6;
    GMutant_StartNextPatternStep(t);
    g->hitCountA = 0;
    g->hitCountB = 0;
    t->unk1A8 = D_0023ACCC[0];
    t->unk1D8 = D_0023ACD0[0];
    t->postureQuat = **D_006F4CF4[0];
    t->quat = t->postureQuat;
    t->prevQuat = t->quat;
    t->unk190 = 0x20FFFF;
    t->unk194 = 0;
    t->unk551 = 0x36;
    t->unk552 = 0x36;
    g->swayA = 0;
    g->swayB = 0;
    memset(t->prevAct, 0, 4);
    memset(t->unkC, 0, 8);
    memset(gGMutantJointScales, 0, 0x528);
    g->timerReload = D_0071A060[t->set].setDelay;
    g->timerReload *= 60;
    g->timerReload /= gFrameStep;
    g->timerCur = g->timerReload;
    g->cueTicks = 1;
    if (gEnemySetTimer[t->set] != 0xFF) {
        t->act[0] = G_MUTANT_ACT_DEAD;
        t->act[1] = 1;
        t->act[2] = 5;
        t->act[3] = 0;
    } else {
        t->act[0] = G_MUTANT_ACT_MOVE;
        t->act[1] = t->posture & 3;
        t->act[2] = 0;
        t->act[3] = 0;
    }
}

/* Plays the heavy-hit motion sequence from D_006E0650 or D_006E065E (by hit side) until
   sentinel 0x7FFF, clearing accumulated stun on recovery.
   Both games. */
void GMutant_HeavyHitSequence(Thing *t) {
    GMutantActor *g = (GMutantActor *)t;
    u16 mot;
    u16 blend;
    s32 next;

    switch (t->act[2]) {
    case 0xFF:
        *(s16 *)t->unk10 =
            Enemy_RollWaitByDifficulty(t, t->unkC2A);
        t->tellOthers = 0x11;
    case 0:
#ifndef VERSION_F2
        if (t->act[2] == 0 && t->act[1] == 6) {
            Enemy_StartKind34Action(t);
        }
#endif
        gGMutantAttacker = Enemy_FindAttacker(t);
        g->partner = gGMutantAttacker;
        GMutant_RunHitEffect(t);
        t->act[2] = 1;
        for (gLoopIndex = 0; gLoopIndex < t->anims->per; gLoopIndex++) {
            t->layers[gLoopIndex].unk10[0xB] = 0;
        }
        g->hitSide = t->hitWhere;
        if (t->hitWhere == 1) {
            g->motionSeq = D_006E0650;
        } else {
            g->motionSeq = D_006E065E;
        }
        mot = *g->motionSeq++;
        blend = *g->motionSeq++;
        GMutant_SetMotion(t, mot, 0, 0.0f, (f32)(u32)blend);
#ifdef VERSION_F2
        Actor_ClearTrackRestartMarks(&t->actor);
#endif
        break;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (!(t->layers[0].frame <= 75.0f)) {
            t->act[2]++; /* on to the next piece */
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            mot = *g->motionSeq++;
            t->act[2]++; /* on to the next piece */
            blend = *g->motionSeq++;
            GMutant_SetMotion(t, mot, 0, 0.0f, (f32)(u32)blend);
#ifdef VERSION_F2
            Actor_ClearTrackRestartMarks(&t->actor);
#endif
        }
        break;
    case 3:
        D_0023BF2C = Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        if (--*(s16 *)t->unk10 <= 0 && D_0023BF2C > 0) {
            t->act[2]++; /* on to the next piece */
            t->knockDown = 0;
            mot = *g->motionSeq++;
            blend = *g->motionSeq++;
            GMutant_SetMotion(t, mot, 0, 0.0f, (f32)(u32)blend);
#ifdef VERSION_F2
            Actor_ClearTrackRestartMarks(&t->actor);
#endif
        }
        break;
    default:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            next = *g->motionSeq++;
            if (next == 0x7FFF) {
                GMutant_ChooseNext(t);
                return;
            }
            t->act[2]++; /* on to the next piece */
            blend = *g->motionSeq++;
            GMutant_SetMotion(t, next, 0, 0.0f, (f32)(u32)blend);
#ifdef VERSION_F2
            Actor_ClearTrackRestartMarks(&t->actor);
#endif
        }
        break;
    }
}

/* Walks along its route nodes, advancing to the next node within 40 units and turning toward
   its current waypoint until the pattern timer expires.
   Both games. */
void GMutant_WalkAlongRoute(Thing *t) {
    GMutantActor *g = (GMutantActor *)t;
    f32 dx;
    f32 dz;

    switch (t->act[2]) {
    case 0xFF:
        t->nextNode = Nav_NeighbourToward(t->goalPos, t->pos, t->node, 0, t->unkB9D, t->rot[1]);
        if (t->nextNode == -1) {
            GMutant_ChooseNext(t);
            return;
        }
#ifdef VERSION_F2
        t->unkE = D_249D38[random_number(1) & 3];
#else
        t->unkE = D_0023AD00[random_number(1) & 3];
#endif
        t->unkE /= gFrameStep;
        t->tellOthers = 0xE;
    case 0:
        t->act[2] = 1;
        if (t->act[1] == 1 || t->act[1] == 2) {
            for (gLoopIndex = 0; gLoopIndex < t->anims->per; gLoopIndex++) {
                t->layers[gLoopIndex].unk10[0xB] = 0;
            }
        }
        switch (t->act[1]) {
        case 1:
            if (g->motionTag != 0x6E) {
                GMutant_SetMotion(t, 2, 0, 0.0f, 10.0f);
            }
            return;
        case 2:
            if (g->motionTag != 0x73) {
                GMutant_SetMotion(t, 3, 0, 0.0f, 10.0f);
            }
            return;
        default:
            Actor_AdvanceMotionTracks((DrawObjFull *)t, D_0023BF20); /* move the animation on by one frame */
            break;
        }
        break;
    case 1:
        if (t->act[1] == 1) {
            GMutant_SyncSecondTrack(t, 2);
        } else {
            GMutant_SyncSecondTrack(t, 3);
        }
        dx = (t->goalPos)[0] - t->pos[0];
        dz = (t->goalPos)[2] - t->pos[2];
        if (Math_SafeSqrt(dx * dx + dz * dz) <= 40.0f) {
            t->node = t->nextNode;
            if (GMutant_CanAct(t) != 0) {
                t->nextNode = Nav_NeighbourToward(t->goalPos, t->pos, t->node, 0, t->unkB9D, t->rot[1]);
                if (t->nextNode == -1) {
                    GMutant_ChooseNext(t);
                    return;
                }
                t->tellOthers = 0x44;
            }
        }
#ifdef VERSION_F2
        if (g->narrowTurn != 0) {
            t->rot[1] = t->rot[1] + Enemy_TurnTowardPosF2(t, (SeePos *)t->goalPos, t->turnSpeed, 0xE38, 0);
        } else {
            t->rot[1] = t->rot[1] + Enemy_TurnTowardPosF2(t, (SeePos *)t->goalPos, t->turnSpeed, 0x6AA4, g->turnSide);
        }
#else
        if (g->narrowTurn != 0) {
            t->rot[1] = t->rot[1] + Enemy_TurnTowardPos(
                t, (SeePos *)t->goalPos, t->turnSpeed, 0xE38, 0);
        } else {
            t->rot[1] = t->rot[1] + Enemy_TurnTowardPos(
                t, (SeePos *)t->goalPos, t->turnSpeed, 0x6AA4, g->turnSide);
        }
#endif
        Actor_AdvanceMotionTracks((DrawObjFull *)t, D_0023BF20); /* move the animation on by one frame */
        break;
    }
    if (--*(s16 *)t->unkC <= 0) {
        GMutant_StartNextPatternStep(t);
    }
}

/* Follows its target along route waypoints, pivoting in place with motion 4 or 5 when the
   waypoint lies outside its forward cone and switching to action 2 when in attack range.
   Both games. */
void GMutant_ChaseAlongRoute(Thing *t) {
    GMutantActor *g = (GMutantActor *)t;
    u32 curYaw;
    u32 diff;
    u32 over;
    s8 done;

    if (Enemy_PickTarget(t, 0xFA) != 0 &&
        notice_if_run_by_this_machine(t, gGMutantTarget, 0x6388, 0x35, 190.0f) != 0) {
        t->act[0] = G_MUTANT_ACT_ATTACK;
        t->act[1] = 0;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        Actor_AdvanceMotionTracks((DrawObjFull *)t, D_0023BF20); /* move the animation on by one frame */
        return;
    }
    if (t->unkBF8[0][t->targetIndex] < 0xFA) {
        GMutant_ChooseNext(t);
        t->targetHoldFrames = 0;
        return;
    }
    switch (t->act[2]) {
    case 0xFF:
        t->tellOthers = 0x13;
    case 0:
        if (Enemy_IsInView(&t->actor, (f32 *)t->unkC44, 0x3FFC) == 0) {
            t->act[2] = 2;
            t->unkE = 180 / gFrameStep;
            diff = (u16)Geom_HeadingTo(t->pos, (f32 *)t->unkC44);
            curYaw = (u16)t->rot[1];
            if (diff < curYaw) {
                diff += 0x10000;
            }
            diff -= curYaw;
            if (diff > 0x8000) {
                over = diff - 0x8000;
                if (over > 0x5550) {
                    g->rotVelY = -(((f32)over / (f32)0x5555 * 65536.0f / 360.0f) * (f32)(u32)gFrameStep);
                } else {
                    g->rotVelY = -(gFrameStep * 0xB6);
                }
                GMutant_SetMotion(t, 4, 0, 0.0f, 10.0f);
            } else {
                if (diff > 0x5550) {
                    g->rotVelY = ((f32)diff / (f32)0x5555 * 65536.0f / 360.0f) * (f32)(u32)gFrameStep;
                } else {
                    g->rotVelY = gFrameStep * 0xB6;
                }
                GMutant_SetMotion(t, 5, 0, 0.0f, 10.0f);
            }
            return;
        }
        t->act[2] = 1;
        if (t->act[1] == 0) {
            GMutant_SetMotion(t, 2, 0, 0.0f, 10.0f);
        } else {
            GMutant_SetMotion(t, 3, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        if (t->act[1] == 0) {
            GMutant_SyncSecondTrack(t, 2);
        } else {
            GMutant_SyncSecondTrack(t, 3);
        }
        done = Actor_AdvanceMotionTracks((DrawObjFull *)t, D_0023BF20);
        if (--*(s16 *)t->unkC <= 0 && done > 0) {
            GMutant_StartFollowPattern(t);
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, D_0023BF20); /* move the animation on by one frame */
        t->rot[1] += g->rotVelY;
        if (!(t->layers[0].frame < g->motionEnd) ||
            GMUTANT_PIVOT_ENDS(Enemy_IsInView(&t->actor, (f32 *)t->unkC44, 0x71C)) ||
            --t->unkE <= 0) {
            t->act[2] = 1;
            if (t->act[1] == 0) {
                GMutant_SetMotion(t, 2, 0, 0.0f, 10.0f);
            } else {
                GMutant_SetMotion(t, 3, 0, 0.0f, 10.0f);
            }
        }
        return;
    }
    if (g->narrowTurn != 0) {
        t->rot[1] = t->rot[1] + GMUTANT_TURN_TOWARD(
            t, (SeePos *)t->unkC44, t->turnSpeed2, 0xE38, 0);
    } else {
        t->rot[1] = t->rot[1] + GMUTANT_TURN_TOWARD(
            t, (SeePos *)t->unkC44, t->turnSpeed, 0x6AA4, g->turnSide);
    }
}

/* Steps through the stagger motion pairs in D_006E0670 until sentinel 0x7FFF, holding on step 2 for a
   difficulty-scaled timer before resuming.
   Both games. */
void GMutant_StaggerSequence(Thing *t) {
    GMutantActor *g = (GMutantActor *)t;
    u16 mot;
    u16 blend;
    s32 next;

    switch (t->act[2]) {
    case 0xFF:
        *(s16 *)t->unk10 =
            Enemy_RollWaitByDifficulty(t, t->unkC2A);
        t->tellOthers = 0x11;
    case 0:
        gGMutantAttacker = Enemy_FindAttacker(t);
        g->partner = gGMutantAttacker;
        if (t->act[2] == 0) {
            GMutant_RunHitEffect(t);
        }
        t->act[2] = 1;
        for (gLoopIndex = 0; gLoopIndex < t->anims->per; gLoopIndex++) {
            t->layers[gLoopIndex].unk10[0xB] = 0;
        }
        g->motionSeq = D_006E0670;
        mot = *g->motionSeq++;
        blend = *g->motionSeq++;
        GMutant_SetMotion(t, mot, 0, 0.0f, (f32)(u32)blend);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            mot = *g->motionSeq++;
            t->act[2]++; /* on to the next piece */
            blend = *g->motionSeq++;
            GMutant_SetMotion(t, mot, 0, 0.0f, (f32)(u32)blend);
        }
        break;
    case 2:
        D_0023BF2C = Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f);
        if (--*(s16 *)t->unk10 <= 0 && D_0023BF2C > 0) {
            t->act[2]++; /* on to the next piece */
            mot = *g->motionSeq++;
            if (t->enemyFlags & 0x20) {
                g->cueValue = 50;
                g->burstTicks = 20 / gFrameStep;
            }
            blend = *g->motionSeq++;
            GMutant_SetMotion(t, mot, 0, 0.0f, (f32)(u32)blend);
        }
        break;
    default:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            next = *g->motionSeq++;
            if (next == 0x7FFF) {
                GMutant_ChooseNext(t);
                return;
            }
            t->act[2]++; /* on to the next piece */
            blend = *g->motionSeq++;
            GMutant_SetMotion(t, next, 0, 0.0f, (f32)(u32)blend);
        }
        break;
    }
}

/* Applies an incoming hit: determines the hit side, doubles weak-point damage, updates enemy set health, and selects
   death (action 4), flinch/stagger (action 3), or upper-body sway.
   Both games. */
void GMutant_TakeHit(Thing *t) {
    GMutantActor *g = (GMutantActor *)t;
    s8 res;
    u32 ang;

    g->hitPendingClear = 0;
    gGMutantAttacker = Enemy_FindAttacker(t);
    g->partner = gGMutantAttacker;
    if (g->hitFromGeom == 0) {
        ang = Enemy_BearingToPlayer(t, gGMutantAttacker);
    } else {
        ang = return_geometric_target_bearing_relative(t, gGMutantAttacker);
    }
    if (ang > 0x8000) {
        t->hitWhere = 2;
    } else {
        t->hitWhere = 1;
    }
    if (t->hitMotion == 2) {
        t->damage *= 2;
    }
    res = Enemy_ApplyHitDamage(t, gGMutantAttacker, 1000);
    gHitEffects[t->parts2[1]](t, 0x1D);
    gEnemySets[t->set].hp = t->hp;
#ifndef VERSION_F2
    effect_family_noop(t, 0, 6, 6, 0);
#endif
    Player_ClearFrameCounterD2C((DrawObjFull *)gGMutantAttacker);
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    if (Enemy_IsRunByThisMachine(t) != 0) {
#ifndef VERSION_F2
        if (g->hitStopByte == 0x7F) {
            Enemy_StartKind34Action(t);
        }
#endif
    }
    if (res == 1) {
        t->unk32 = 0xFF;
        D_0023BF2C = GMutant_IsInDeathRouteStep(t);
        t->act[0] = G_MUTANT_ACT_DEAD;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        if (D_0023BF2C != 0) {
            t->act[1] = 1;
        } else {
            t->act[1] = 0;
        }
        return;
    }
    if (g->hitStopByte == 0x7F) {
        t->contactFlags |= 1;
        t->act[0] = G_MUTANT_ACT_HURT;
        t->act[1] = 2;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        return;
    }
    if (Enemy_IsRunByThisMachine(t) != 0) {
        if (g->hitFromGeom == 0 && t->hitMotion == 2) {
            t->knockDown = 1000;
            res = 2;
            g->cueValue = 3;
            g->burstTicks = 2 / gFrameStep;
            t->target = gGMutantAttacker;
            t->targetIndex = ((Thing *)gGMutantAttacker)->kind;
            t->targetHoldFrames = Enemy_HoldTargetForRandomFrames(t);
            t->unkBF8[0][t->targetIndex] = 0x1FFF;
        }
        if (GMUTANT_MAY_FLINCH(t, g) && t->hitMotion == 1 && (random_number(1) & 0xF) < 4) {
            t->act[0] = G_MUTANT_ACT_HURT;
            t->act[1] = 5;
            t->act[2] = 0xFF;
            t->act[3] = 0;
            g->cueMask |= 1;
            return;
        }
    }
    switch (t->act[0]) {
    case G_MUTANT_ACT_ATTACK:
        break;
    case G_MUTANT_ACT_HURT:
        if (GMutant_IsInDeathRouteStep(t) != 0) {
            t->act[1] = 4;
            t->act[2] = 0xFF;
            t->act[3] = 0;
            return;
        }
        if (t->act[1] != 0) {
            Knockback_StartRandomPair(D_0023ACF8, (Knock *)t->unkCD8);
            return;
        }
        break;
    }
    switch (t->hitStrength) {
    case 1:
        t->contactFlags |= 1;
        t->act[0] = G_MUTANT_ACT_HURT;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        if (res == 2) {
            t->act[1] = 3;
            t->knockDown = 0;
        } else {
            t->act[1] = 1;
        }
        break;
    case 2:
        t->contactFlags |= 1;
        t->act[0] = G_MUTANT_ACT_HURT;
        t->act[1] = 2;
        t->act[2] = 0xFF;
        t->act[3] = 0;
        break;
    case 0:
    default:
        if (res == 2) {
            t->act[0] = G_MUTANT_ACT_HURT;
            t->act[1] = 3;
            t->act[2] = 0xFF;
            t->act[3] = 0;
            t->knockDown = 0;
        }
        break;
    }
}

/* Services pending cue bits in cueMask: bit 0 spawns room-local pose work, bit 1 starts the next reaction motion from
   D_0023ACD8 or D_0023ACE0, and bit 2 triggers the appendage scale slot and player effect.
   Both games. */
void GMutant_RunPendingCues(Thing *t) {
    GMutantActor *g = (GMutantActor *)t;
    u8 tmp[8];
    u8 idx;

    if (g->cueMask & 1) {
        Shot_CreateSilent(
            (DrawObjFull *)t, t->mtx, ((GMutantModelView *)t->model)->bones[59]->world[3], t->rot, VER(6, 2), 0);
        g->cueValue = 2;
        g->burstTicks = 2 / gFrameStep;
        if ((g->cueMask ^= 1) == 0) {
            return;
        }
    }
    if (g->cueMask & 2) {
        g->motionCycle++;
        g->motionCycle &= 7;
        if (t->hitWhere == 1) {
            GMutant_SetMotion(t, D_0023ACD8[g->motionCycle], 1, 0.0f, 0.0f);
        } else {
            GMutant_SetMotion(t, D_0023ACE0[g->motionCycle], 1, 0.0f, 0.0f);
        }
        if ((g->cueMask ^= 2) == 0) {
            return;
        }
    }
    if (g->cueMask & 4) {
        idx = D_0023AD08[g->scaleGroup];
        gGMutantJointScales[idx].stopFlag = 1;
        gGMutantJointScales[idx].stepIdx = 0;
        Geom_PitchAndHeadingTo((s16 *)tmp, gPlayers[g->hitPlayerIdx].pos, t->pos, 1);
        g->hitCountA = 0x1C;
        g->hitCountB = 0x1C;
        g->cueTicks = 0x5A;
        if ((g->cueMask ^= 4) == 0) {
            return;
        }
    }
}
