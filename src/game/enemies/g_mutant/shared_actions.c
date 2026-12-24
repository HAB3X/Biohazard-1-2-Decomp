/* BOTH GAMES | game > enemies > g mutant > shared_actions.c */
/* The G mutant (enemy type 29): setting it up, its heavy-hit and stagger sequences, walking and chasing along its
   route, taking a hit, and the waiting hit cues. Both games build this file; #ifdef VERSION_F2 marks where they differ.

   Games: Both games.
   Versions: Japanese. */

#include "g_mutant.h"
#include "g_mutant_actions.h"
#include "enums/act_g_mutant.h"

/* Whether the turn on the spot in GMutant_ChaseAlongRoute (piece 2) ends on this frame's view test: File 1 ends it once
   the route point is inside the narrow view ahead (0x71C, about 10 degrees), File 2 once it is outside it. */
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

/* Action 0: set up the G mutant as it is placed in the room. Its target is the first player in play; it gets its matrix
   (where it is and which way it faces), its shadow and hit shapes, cleared notes and timers, and a wait taken from its
   enemy set (in seconds, turned into frames). Then its first action: dead (action 4, step 1, at its last piece) when
   its set's timer is running (it was killed before), else moving (action 1, the step its posture gives).

   When the game runs it: once, on its first frame. In: t, the G mutant. Out: nothing.

   Games: Both games.
   Versions: Japanese. */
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
    t->enemyFlags = 0; /* all enemy flags off */
    t->nextNode = 0;
    t->node = 0;
    t->targetIndex = 0;
    g->hitPlayerIdx = 0; /* then: players' aim skips it (1); partners too (0x200) */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->maxHp = t->hp;
    for (gLoopIndex = 0; gLoopIndex < t->anims->per; gLoopIndex++) {
        t->layers[gLoopIndex].unk10[0xB] = 0;
    /* Its pattern: row 0, cursor 6, then the first move. */
    }
    g->patRow = 0;
    g->patCol = 6;
    GMutant_StartNextPatternStep(t);
    /* Its normal shadow, hit spheres and bumping sphere (hit_shapes.c), and what it bumps into (0x20FFFF). */
    g->hitCountA = 0;
    g->hitCountB = 0;
    t->unk1A8 = D_0023ACCC[0];
    t->unk1D8 = D_0023ACD0[0];
    t->postureQuat = **D_006F4CF4[0];
    t->quat = t->postureQuat;
    t->prevQuat = t->quat;
    t->unk190 = 0x20FFFF;
    t->unk194 = 0;
    t->unk551 = 0x36; /* the bone others look at: 0x36 */
    t->unk552 = 0x36;
    g->swayA = 0;
    g->swayB = 0;
    memset(t->prevAct, 0, 4);
    memset(t->unkC, 0, 8); /* the 22 swelling joints start afresh */
    /* The wait from its enemy set, in seconds; times 60 and over gFrameStep gives frames of game time. */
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

/* Action 3, steps 2 and 6: a heavy hit. The G mutant plays the heavy-hit sequence for the side it was hit on
   (motion_data_f1.c or _f2.c: three animations with their blend times, ended by 0x7FFF). It holds on the third
   animation for a wait set by the difficulty, then plays the rest and chooses its next action; it is no longer worn
   down.

   When the game runs it: once a frame in those steps. In: t, the G mutant. Out: nothing.

   How the games differ: File 1 also starts the "kind 34" action (Enemy_StartKind34Action) at a step 6 that starts at
   piece 0; File 2 also clears the animation layers' restart marks after each new animation.

   Games: Both games.
   Versions: Japanese. */
void GMutant_HeavyHitSequence(Thing *t) {
    GMutantActor *g = (GMutantActor *)t;
    u16 mot;
    u16 blend;
    s32 next;

    /* A fresh start (0xFF): the wait by the difficulty, and message 0x11 to the other players' machines; then on into
       piece 0. */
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
        /* Piece 0: who hit it, the hit's effect, every layer back to the first animation set, and the first animation
           for the side. */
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
        /* Piece 1: play on past frame 75. */
        if (!(t->layers[0].frame <= 75.0f)) {
            t->act[2]++; /* on to the next piece */
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            /* Piece 2: when that animation ends, the next. */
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
        /* Piece 3: when the wait is over and the animation has ended, the next; it is no longer worn down. */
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
    /* Then each animation in turn; at 0x7FFF it chooses its next action. */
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

/* Action 1, steps 1 and 2: the G mutant moves (animation 2 in step 1, animation 3 in step 2) from route point to route
   point towards its goal, turning towards the next point, until its pattern's wait runs out.

   When the game runs it: once a frame in those steps. In: t, the G mutant. Out: nothing.

   Games: Both games.
   Versions: Japanese. */
void GMutant_WalkAlongRoute(Thing *t) {
    GMutantActor *g = (GMutantActor *)t;
    f32 dx;
    f32 dz;

    switch (t->act[2]) {
    /* A fresh start (0xFF): the route point towards the goal (none left: choose the next action), a random second wait,
       and message 0xE to the other players' machines; then on into piece 0. */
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
        /* Piece 0: start its animation for the step unless that animation already plays. */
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
        /* Piece 1: keep the second animation layer with the first. Within 40 units of the route point, take the next
           one (when this machine runs it; message 0x44); turn towards it, narrowly (0xE38) or widely (0x6AA4) as its
           notes say. */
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
        /* The pattern's wait (its second timer) runs out: the next move. */
        GMutant_StartNextPatternStep(t);
    }
}

/* Action 5, steps 0 and 1: the G mutant follows its target from route point to route point. A target it notices within
   190 units makes it attack (action 2). When its interest in the target falls under 250 it stops following. When the
   next point is outside its view (0x3FFC, about 90 degrees) it first turns on the spot (animation 4 or 5, for at most 3
   seconds); then it moves on (animation 2 in step 0, animation 3 in step 1).

   When the game runs it: once a frame in those steps. In: t, the G mutant. Out: nothing.

   Games: Both games.
   Versions: Japanese. */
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
    /* A fresh start (0xFF): message 0x13 to the other players' machines; then on into piece 0. */
    if (t->unkBF8[0][t->targetIndex] < 0xFA) {
        GMutant_ChooseNext(t);
        /* Piece 0: is the route point (unkC44, its goalPos) in view? If not, turn on the spot towards it, at a speed by
           how far it must turn. */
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
        /* Piece 1: move on; when the follow wait is over and the animation has ended, the next follow move. */
        }
        t->act[2] = 1;
        if (t->act[1] == 0) {
            GMutant_SetMotion(t, 2, 0, 0.0f, 10.0f);
        } else {
            GMutant_SetMotion(t, 3, 0, 0.0f, 10.0f);
        }
        break;
    case 1:
        /* Piece 2: turning on the spot, until the animation ends, the view test says stop, or the time is up. */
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
        /* Turn towards the route point as it goes. */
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

/* Action 3, step 3: the G mutant staggers. It plays the stagger sequence (D_006E0670: three animations with their blend
   times, ended by 0x7FFF), holding on the second for a wait set by the difficulty, then chooses its next action. When
   it had turned on someone who hit it (enemy flag 0x20), a burst of hit cues follows (cueValue 50, for a third of a
   second).

   When the game runs it: once a frame in that step. In: t, the G mutant. Out: nothing.

   Games: Both games.
   Versions: Japanese. */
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

/* The G mutant takes a hit.

   What the player sees: it flinches, staggers, takes a heavy hit or dies, by how strong the hit was.
   When the game runs it: on a frame when a hit landed (its caller is not in the C code yet). In: t, the G mutant. Out:
   nothing; its action and step are set.

   In order:
    who hit it, and which side the hit came from (1 or 2);
    a hit of kind 2 (hitMotion 2, probably a hit on its weak spot) does double damage;
    the damage, the hit's effect (0x1D is its enemy type, 29), its set's health;
    killed: dead (action 4; step 1 while it is in the pieces GMutant_IsInDeathRouteStep picks, else step 0);
    a hit with hitStopByte 0x7F: the heavy hit (action 3, step 2);
    on this machine, a kind-2 hit wears it right down (knockDown 1000) and makes it turn on the one who hit it; a kind-1
    hit makes it lurch (action 3, step 5) 4 times in 16;
    while it is hurt, a new hit during the death-route pieces takes it to step 4; in another hurt step it is only
    pushed;
    else by the hit's strength: 1 a harder hit (step 1; a stagger, step 3, when worn down), 2 the heavy hit (step 2), 0
    a stagger only when worn down.

   How the games differ: File 1 also calls effect_family_noop (it does nothing) and starts the "kind 34" action on a hit
   with hitStopByte 0x7F; File 2 lurches only outside the death-route pieces and animations 0x143 and 0x13C.

   Games: Both games.
   Versions: Japanese. */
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

/* Runs the G mutant's waiting hit cues, one mark of cueMask each:
    1  a silent shot from bone 59 of its body (kind 6 in File 1, 2 in File 2), and a short burst;
    2  the next of eight reaction animations for the side it was hit on, on its second animation set;
    4  one swelling joint (D_0023AD08) runs its hit set, and two hit counts and a 90-frame timer are set.

   When the game runs it: not known yet (no caller in the C code so far). In: t, the G mutant. Out: nothing.

   Games: Both games.
   Versions: Japanese. */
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
