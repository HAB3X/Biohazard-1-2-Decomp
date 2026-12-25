// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 1 ONLY | game > enemies > zombie > actions_f1.c */
/* Detour approach, enemy-set offset hold, stand-up, and slope idle actions for the File 1 zombie (types 0 and 1).

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   The "Runs every frame it is in" and "Where it sits" lines give each function's place in the enemy's tables: act[0] is
   the action, act[1] the step of that action, act[2] the piece of that step (docs/GLOSSARY.md, "action"). Steps and
   pieces are numbered from 0.

   Games: File 1 only.
   Versions: Japanese. */

#include "zombie_f1.h"
#include "enums/act_zombie.h"
#include "game_enemies_zombie_decls.h"

/* Steps along its detour goal until facing a close target, timing out, arriving within 50 game units, losing target
   lock, or switching to a slope step (7 or 8).
   Runs every frame it is in action 1 (Zombie_Move), step 13 (Zombie_ChaseAround), piece 2 in File 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ApproachDetourGoal(Thing *t) {
    f32 goalDist;
    s16 halfCone;

    if (Zombie_CanChaseTarget(t) != 0 &&
        Zombie_ChooseActionByTargetHeight(t) != 0) {
        return;
    }
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, t->unkC40 * gEnemySpeeds[t->speedRow][1]) == 1) {
        t->timer1--;
        if (t->motion == 8) {
            Zombie_SetMotionBlend(t, t->timer0, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
    }
    if (t->hasGoal != 0) {
        f32 dx = t->goalPos[0] - t->pos[0];
        f32 dz = t->goalPos[2] - t->pos[2];

        goalDist = Math_SafeSqrt(dx * dx + dz * dz);
    } else {
        goalDist = 51.0f;
    }
    halfCone = (u32)t->sightAngle >> 1;
    if ((t->targetAngle >= -halfCone && t->targetAngle <= halfCone && t->targetDist < 100.0f) ||
        t->timer1 <= 0 || goalDist <= 50.0f) {
        t->act[2]++; /* on to the next piece */
    } else if (!(t->enemyFlags & 0x800)) {
        t->act[2]++; /* on to the next piece */
    } else if (t->unkD45 == 1) {
        Enemy_EnterAction(t, 1, 7);
    } else if (t->unkD45 == -1) {
        Enemy_EnterAction(t, 1, 8);
    }
}

/* Holds the zombie at its enemy set's rotated D_006E5548 offset with periodic groans, and enters action 2 step 8
   (Zombie_PlacedGrab) when grabAnswer 1 claims a candidate target.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 7 (Zombie_HopToSetPlace), piece 2 in File 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_HoldSetOffset(Thing *t) {
    Vec3 ofs;

    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    if (--t->timer2 <= 0) {
        t->timer2 = 360 / gFrameStep;
        request_spatial_actor_sound_bank12((DrawObjFull *)t, (random_number(1) % 16) + 0x48, 0);
    }
    if (t->grabAnswer == 1) {
        if (Enemy_TakeTouchedAsTarget(t) != 0) {
            request_spatial_actor_sound_bank12((DrawObjFull *)t, 0xE, 0);
            Enemy_EnterAction(t, 2, 8); /* to Zombie_PlacedGrab */
        }
    }
    ofs = D_006E5548;
    flvecRotY(&ofs.x, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
    t->pos[0] = ofs.x + gEnemySets[t->set].pos[0];
    t->pos[2] = ofs.z + gEnemySets[t->set].pos[2];
}

/* Plays recovery motion 0x25 (unkBA3 == 2) or 0x26, adjusts slope posture past frame 100, and routes to the matching
   step of action 4 by health and enemy-set status.
   Runs every frame it is in action 3 (Zombie_MarkSetAndRunStep), step 4 in File 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_StandUp(Thing *t) {
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    gEnemySets[t->set].unk45 &= 0xF7;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        if (t->posture == 2) {
            Zombie_SetMotionBlend(t, 0x25, 0);
        } else {
            Zombie_SetMotionBlend(t, 0x26, 0);
        }
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            if (t->posture == 2) {
                if (Zombie_IsDeadToRespawn(t) != 0) {
                    Enemy_EnterAction(
                        t, 4, 0xA);
                } else {
                    Enemy_EnterAction(
                        t, 4, 0);
                }
            } else {
                if (Zombie_IsDeadToRespawn(t) != 0) {
                    Enemy_EnterAction(
                        t, 4, 0xB);
                } else {
                    Enemy_EnterAction(
                        t, 4, 2);
                }
            }
        } else if (t->unkD45 != 0 && !(t->motionTracks[0].frame <= 100.0f)) {
            Zombie_AlignPoseToSlope(t, (s8)(t->act[3] & 1));
        }
        break;
    }
}

/* Counts down t->timer1 before entering action 1 step 1 (Zombie_WalkRoute), switching between flat (8), uphill (0xC),
   and downhill (0xE) idle motions as t->unkD45 changes.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_SwitchIdleByIncline(Thing *t) {
    ZombieInclineView *z = (ZombieInclineView *)t;

    t->moveFlags = 0xC;
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    if (--t->timer1 <= 0) {
        Enemy_EnterAction(t, 1, 1); /* to Zombie_WalkRoute */
        return;
    }
    switch (z->slopeStep) {
    case 0:
        if (t->unkD45 == 1) {
            z->slopeStep = 1;
            Zombie_SetMotionBlend(t, 0xC, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        } else if (t->unkD45 == -1) {
            z->slopeStep = 2;
            Zombie_SetMotionBlend(t, 0xE, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 1:
        if (t->unkD45 == 0) {
            z->slopeStep = 0;
            Zombie_SetMotionBlend(t, 8, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        } else if (t->unkD45 == -1) {
            z->slopeStep = 2;
            Zombie_SetMotionBlend(t, 0xE, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 2:
        if (t->unkD45 == 0) {
            z->slopeStep = 0;
            Zombie_SetMotionBlend(t, 8, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        } else if (t->unkD45 == 1) {
            z->slopeStep = 1;
            Zombie_SetMotionBlend(t, 0xC, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    }
}

/* Written this way so it rebuilds the original exactly; the game plays the same. match: inline return keeps probe.z
   reload order identical to the retail register schedule. File 1 only.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
static inline f32 Z_F32(f32 v) {
    return v;
}

/* Executes one decoded op (0..7) from the zombie's scripted command stream.
   Games: File 1 only.
   Versions: Japanese. */
// src: BEHAVIOUR (kind 1 scripted command execution)
s32 Zombie_RunScriptOp(Thing *t) {
    ZombieStreamView *v = (ZombieStreamView *)t;
    ZombieShortVec *tbl;
    ZombieShortVec *pt;
    s32 ok = 1;

    switch (v->op) {
    case 0:
        v->cmdTarget = v->arg0;
        break;
    case 1:
        v->cmdTarget = v->arg0;
        v->cmdSub = v->arg1;
        break;
    case 2:
        tbl = D_006E4E60[v->arg0];
        v->cmdGoal.x = (f32)tbl[t->unkBA7].x;
        v->cmdGoal.y = (f32)tbl[t->unkBA7].y;
        v->cmdGoal.z = (f32)tbl[t->unkBA7].z;
        break;
    case 3:
        v->cmdLatch = 0;
        v->link = v->arg0;
        if (Char_FindPosePlace(
                (u8)v->arg0, (Character *)t, &v->spotPos.x, &t->standHeading, 0) == 0) {
            Zombie_RunScriptCommand(t);
        } else {
            v->cmdGoal = v->spotPos;
        }
        break;
    case 4:
        v->cmdLatch = 0;
        v->link = v->arg0;
        if (Char_FindPosePlace(
                (u8)(v->arg0 + 16), (Character *)t, &v->spotPos.x, &t->standHeading, 0) == 0) {
            Zombie_RunScriptCommand(t);
        } else {
            v->cmdGoal = v->spotPos;
        }
        break;
    case 5:
        v->cmdTarget = v->arg0;
        break;
    case 6:
        pt = D_0023AD48[v->arg0];
        v->cmdGoal.x = (f32)pt->x;
        v->cmdGoal.y = (f32)pt->y;
        v->cmdGoal.z = (f32)pt->z;
        break;
    case 7:
        ok = 0;
        t->unk_4 = v->arg0;
        break;
    }
    return ok;
}

/* Holds motion 0x58 until the door opens or triggers, stepping toward spotPos.
   Games: File 1 only.
   Versions: Japanese. */
// src: BEHAVIOUR (door wait and approach)
void Zombie_HoldDoorAndStepToSpot(Thing *t) {
    ZombieStreamView *v = (ZombieStreamView *)t;
    s32 status;
    Vec3 probe;
    Vec3 rot;
    f32 dz;
    f32 dx;
    s16 yaw;

    t->moveFlags = 5;
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    status = Switch_GetStatus(v->link);
    if (status == 1 || status == 6 || status == 5) {
        t->act[2]++; /* on to the next piece */
        t->contactFlags |= 1;
        Zombie_SetMotionBlend(t, 0x59, 0);
        return;
    }
    probe.x = 0.0f;
    probe.y = 0.0f;
    probe.z = 25.0f;
    Actor_RotateVector(t, &probe.x, &rot.x);
    probe.x = t->pos[0] + rot.x;
    probe.y = t->pos[1] + rot.y;
    probe.z = t->pos[2] + rot.z;
    t->doorPending = 0;
    t->doorAction = 0;
    Zone_Trigger(50.0f, &probe.x, (DrawObjFull *)t, 4);
    if (t->doorPending != 0) {
        switch (t->doorAction) {
        case 7:
            t->act[2]++; /* on to the next piece */
            t->contactFlags |= 1;
            Zombie_SetMotionBlend(t, 0x59, 0);
            break;
        }
    } else {
        Enemy_EndAction(t);
    }
    probe = v->spotPos;
    probe.x += t->accel[0];
    probe.z += t->accel[2];
    dx = probe.x - t->pos[0];
    dz = Z_F32(probe.z) - t->pos[2];
    if (Math_SafeSqrt(dx * dx + dz * dz) > 5.0f) {
        yaw = Geom_HeadingTo(t->pos, &probe.x);
        t->pos[0] += 5.0f * Angle_Sin16(yaw);
        t->pos[2] += 5.0f * Angle_Cos16(yaw);
    }
}

/* Plays slope-matched wait motions until timer1 expires and crosses the linked door.
   Games: File 1 only.
   Versions: Japanese. */
// src: BEHAVIOUR (directional slope wait)
void Zombie_WaitSlopeAndCrossDoor(Thing *t) {
    ZombieStreamView *v = (ZombieStreamView *)t;
    u8 active;
    u8 bank;
    u8 id;

    t->moveFlags = 0xF;
    t->noHitTimer = 0xFF; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    if (--t->timer1 <= 0) {
        if (read_zone_link_endpoint(v->link + 16, &active, &bank, &id) == 0) {
            Enemy_EnterAction(t, 7, 2); /* to Zombie_DoorDelay */
            return;
        }
        if (active == 0) {
            Enemy_EndAction(t);
        } else {
            Zombie_FinishRouteToDoor(t, bank, (u8)(v->link + 16));
        }
    } else {
        switch (t->act[3]) {
        case 0:
            if (t->unkD45 == 1) {
                t->act[2] = 1;
                Zombie_SetMotionBlend(t, 0xC, 0);
                Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            } else if (t->unkD45 == -1) {
                t->act[2] = 2;
                Zombie_SetMotionBlend(t, 0xE, 0);
                Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            }
            break;
        case 1:
            if (t->unkD45 == 0) {
                t->act[2] = 0;
                Zombie_SetMotionBlend(t, 8, 0);
                Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            } else if (t->unkD45 == -1) {
                t->act[2] = 2;
                Zombie_SetMotionBlend(t, 0xE, 0);
                Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            }
            break;
        case 2:
            if (t->unkD45 == 0) {
                t->act[2] = 0;
                Zombie_SetMotionBlend(t, 8, 0);
                Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            } else if (t->unkD45 == 1) {
                t->act[2] = 1;
                Zombie_SetMotionBlend(t, 0xC, 0);
                Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            }
            break;
        }
    }
}

/* Selects category-0 idle, wall-probe, or pursuit step from target distance and probes.
   Games: File 1 only.
   Versions: Japanese. */
// src: BEHAVIOUR (category 0 action choice)
void Zombie_ChooseBaseAction(Thing *t) {
    Thing *target = t->target;
    Vec3 hit;
    Vec3 nrm;
    Vec3 ofs;
    Vec3 origin = {0};
    f32 dx;
    f32 dz;

    if (target == NULL) {
        return;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->interest[t->targetIsNpc][t->targetIndex] < 4000) {
        Enemy_EnterAction(t, 1, 0); /* to Zombie_Idle */
        return;
    }
    if ((((ZombieTargetFlagsView *)target)->targetFlags & 0x20000000) && t->targetDist <= 150.0f) {
        ofs.x = 0.0f;
        ofs.y = 110.0f;
        ofs.z = 120.0f;
        if (Coll_DoorLockAhead(
                (u8 *)t, &ofs.x, (s16)Geom_HeadingTo(t->pos, target->pos), &hit.x, &nrm.x) == 2) {
            t->spin[1] = Geom_HeadingTo(&nrm.x, &origin.x);
            Enemy_EnterAction(t, 1, 0x1D);
            return;
        }
    }
    if (Zombie_CanChaseTarget(t) != 0 &&
        Zombie_ChooseActionByTargetHeight(t) != 0) {
        return;
    }
    ofs.x = 0.0f;
    ofs.y = 110.0f;
    ofs.z = 150.0f;
    if (Coll_DoorLockAhead(
            (u8 *)t, &ofs.x, t->rot[1], &hit.x, &nrm.x) == 1) {
        Enemy_EnterAction(t, 1, 0x12);
        return;
    }
    dx = target->pos[0] - t->pos[0];
    dz = target->pos[2] - t->pos[2];
    {
        f32 dist = Math_SafeSqrt(dx * dx + dz * dz);
        t->act[0] = ZOMBIE_ACT_MOVE;
        if (dist > 150.0f) {
            Zombie_ChooseGoToTargetStep(t);
        } else {
            t->act[1] = 6;
        }
    }
    Zombie_SetWait((WaitEnemy *)t);
    Enemy_SetEventCode(t, 0);
}

/* Picks the zombie's next action by its plan byte (unkD60): mostly chasing its target when it can (else action 1
   step 6, 0xE or 17); plan 1 also steps 13 toward a target in its zone more than 50 away, and plans 3 and 4 take
   action 7 (step 0 or 1) within 50 of their goal at 0xD48. Then sets its wait and clears its event code.
   Held in row 1 of gZombieChoosersAfterAction, gZombieChoosersAfterMove and gZombieChoosersOnWander, which
   Enemy_EndAction, Enemy_SaveOldActionAndEnd and Zombie_StartWander runs.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ChooseNextAction(Thing *t) {
    Thing *target = t->target;
    ZombieGoalView *g = (ZombieGoalView *)t;
    f32 dx;
    f32 dz;
    f32 dist;

    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    switch (t->unkD60) {
    case 0:
    case 5:
        if (Zombie_CanChaseTarget(t) && Zombie_ChooseActionByTargetHeight(t)) {
            return;
        }
        t->act[0] = ZOMBIE_ACT_MOVE;
        t->act[1] = 6;
        break;
    case 1:
        if (target == NULL && t->interest[t->targetIsNpc][t->targetIndex] < 4000) {
            t->act[0] = ZOMBIE_ACT_MOVE;
            t->act[1] = 6;
            break;
        }
        if (Zombie_CanChaseTarget(t) && Zombie_ChooseActionByTargetHeight(t)) {
            return;
        }
        dx = target->pos[0] - t->pos[0];
        dz = target->pos[2] - t->pos[2];
        dist = Math_SafeSqrt(dx * dx + dz * dz);
        if (t->act[1] != 0xD && Zombie_IsTargetInZone(t, target) && !(dist <= 50.0f)) {
            t->act[0] = ZOMBIE_ACT_MOVE;
            t->act[1] = 0xD;
            break;
        }
        t->act[0] = ZOMBIE_ACT_MOVE;
        t->act[1] = 6;
        break;
    case 2:
        if (Zombie_CanChaseTarget(t) && Zombie_ChooseActionByTargetHeight(t)) {
            return;
        }
        t->act[0] = ZOMBIE_ACT_MOVE;
        t->act[1] = 0xE;
        break;
    case 3:
        dx = g->x - t->pos[0];
        dz = g->z - t->pos[2];
        if (Math_SafeSqrt(dx * dx + dz * dz) <= 50.0f) {
            t->act[0] = ZOMBIE_ACT_USE_DOOR;
            t->act[1] = 0;
            break;
        }
        if (Zombie_CanChaseTarget(t) && Zombie_ChooseActionByTargetHeight(t)) {
            return;
        }
        t->act[0] = ZOMBIE_ACT_MOVE;
        t->act[1] = 0xE;
        break;
    case 4:
        dx = g->x - t->pos[0];
        dz = g->z - t->pos[2];
        if (Math_SafeSqrt(dx * dx + dz * dz) <= 50.0f) {
            t->act[0] = ZOMBIE_ACT_USE_DOOR;
            t->act[1] = 1;
            break;
        }
        if (Zombie_CanChaseTarget(t) && Zombie_ChooseActionByTargetHeight(t)) {
            return;
        }
        t->act[0] = ZOMBIE_ACT_MOVE;
        t->act[1] = 0xE;
        break;
    case 6:
        if (Zombie_CanChaseTarget(t) && Zombie_ChooseActionByTargetHeight(t)) {
            return;
        }
        t->act[0] = ZOMBIE_ACT_MOVE;
        t->act[1] = 0x11;
        break;
    case 7:
        break;
    case 8:
        t->act[0] = ZOMBIE_ACT_MOVE;
        t->act[1] = 6;
        break;
    }
    Zombie_SetWait((WaitEnemy *)t);
    Enemy_SetEventCode(t, 0);
}

/* Written this way so it rebuilds the original exactly; the game plays the same. match: inline event-flag test loads
   the gWorldState.flagBanks[6] word before shifting the bit mask. File 1 only.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
static inline s32 Zombie_FlagSet(s16 id) {
    u32 word = gWorldState.flagBanks[6][id >> 5];

    return word & (1 << (id & 0x1F));
}

/* Evaluates the active scripted command's completion condition (countdown, event flag, goal proximity, or door latch)
   and advances the zombie's script cursor through Zombie_RunScriptCommand when satisfied.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_TickScriptWait(Thing *t) {
    ZombieStreamView *v = (ZombieStreamView *)t;
    f32 dx;
    f32 dz;
    s32 flag;

    if (gEnemySets[t->set].scriptStep > v->scriptSeq) {
        Zombie_RunScriptCommand(t);
        return;
    }
    switch (v->op) {
    case 0:
        if (--v->cmdTarget <= 0) {
            Zombie_RunScriptCommand(t);
        }
        break;
    case 1:
        if (v->cmdTarget >= 0 && --v->cmdTarget <= 0) {
            Zombie_RunScriptCommand(t);
            break;
        }
        flag = v->arg2;
        if (flag >= 0 && v->flagLatched == 0 && Zombie_FlagSet(flag)) {
            if (!(v->arg3 < v->cmdTarget)) {
                Zombie_RunScriptCommand(t);
            } else {
                v->cmdTarget = v->arg3;
                v->flagLatched = 1;
            }
        }
        break;
    case 2:
        dx = v->cmdGoal.x - t->pos[0];
        dz = v->cmdGoal.z - t->pos[2];
        if (Math_SafeSqrt(dx * dx + dz * dz) <= 50.0f) {
            Zombie_RunScriptCommand(t);
        }
        break;
    case 3:
    case 4:
        if (v->cmdLatch != 0) {
            Zombie_RunScriptCommand(t);
        }
        break;
    case 5:
        if (v->cmdTarget >= 0 && --v->cmdTarget <= 0) {
            Zombie_RunScriptCommand(t);
            break;
        }
        flag = v->arg1;
        if (flag >= 0 && v->flagLatched == 0 && Zombie_FlagSet(flag)) {
            if (!(v->arg2 < v->cmdTarget)) {
                Zombie_RunScriptCommand(t);
            } else {
                v->cmdTarget = v->arg2;
                v->flagLatched = 1;
            }
        }
        break;
    case 6:
        dx = v->cmdGoal.x - t->pos[0];
        dz = v->cmdGoal.z - t->pos[2];
        if (Math_SafeSqrt(dx * dx + dz * dz) <= 50.0f) {
            Zombie_RunScriptCommand(t);
        }
        break;
    case 7:
    case 8:
        break;
    }
}

/* Waits out the enemy set's initial gZombieWaitTimes start delay while matching flat (8), uphill (0xC), or
   downhill (0xE) idle posture, then enters the zombie's initial authority bank.
   Runs every frame it is in action 10 (Zombie_ReenterRoom), step 1 in File 1.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_WaitInitialIncline(Thing *t) {
    ZombieInitInclineView *z = (ZombieInitInclineView *)t;

    t->moveFlags = 0xD;
    t->noHitTimer = 0xFF; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 1; /* drawn */
        if (t->unkD45 == 1) {
            z->slopeStep = 1;
            Zombie_SetMotion(t, 0xC, 0);
        } else if (t->unkD45 == -1) {
            z->slopeStep = 2;
            Zombie_SetMotion(t, 0xE, 0);
        } else {
            z->slopeStep = 0;
            Zombie_SetMotion(t, 8, 0);
        }
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        D_0071A06E[t->set].waitIdx = gEnemySets[t->set].startDelay % 8;
        t->timer1 = gZombieWaitTimes[D_0071A06E[t->set].waitIdx];
        if (t->unk_4 == 1) {
            z->scriptReset = 0;
            gEnemySets[t->set].scriptStep = 0;
        }
        Enemy_ResetColour(t);
        break;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            Enemy_SaveOldActionAndEnd(t);
            break;
        }
        switch (z->slopeStep) {
        case 0:
            if (t->unkD45 == 1) {
                z->slopeStep = 1;
                Zombie_SetMotionBlend(t, 0xC, 0);
                Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            } else if (t->unkD45 == -1) {
                z->slopeStep = 2;
                Zombie_SetMotionBlend(t, 0xE, 0);
                Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            }
            break;
        case 1:
            if (t->unkD45 == 0) {
                z->slopeStep = 0;
                Zombie_SetMotionBlend(t, 8, 0);
                Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            } else if (t->unkD45 == -1) {
                z->slopeStep = 2;
                Zombie_SetMotionBlend(t, 0xE, 0);
                Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            }
            break;
        case 2:
            if (t->unkD45 == 0) {
                z->slopeStep = 0;
                Zombie_SetMotionBlend(t, 8, 0);
                Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            } else if (t->unkD45 == 1) {
                z->slopeStep = 1;
                Zombie_SetMotionBlend(t, 0xC, 0);
                Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            }
            break;
        }
        break;
    }
}
