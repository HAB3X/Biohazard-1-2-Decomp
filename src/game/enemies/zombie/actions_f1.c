// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 1 ONLY | game > enemies > zombie > actions_f1.c */
/* The zombie (enemy types 0 and 1), File 1: going round to its target, holding its place, falling down after a hit,
   walking on slopes, the zombie's little room script, waiting at and crossing doors, and choosing its next action.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   The game runs at 30 frames a second, so a timer of 30 lasts one second. Where the code divides a number by
   gFrameStep (2 in play), that number is in sixtieths of a second (0x12C, 300, is 5 seconds). Distances are game
   units.

    Each enemy keeps four small numbers, written act[0] to act[3]: act[0] is the action it is doing, act[1] the step of
   that action, act[2] the piece of that step, and act[3] a spare number a step may use (docs/GLOSSARY.md, "action").
   Steps and pieces are numbered from 0. The zombie's actions and steps are listed in step_tables_f1.c (action 1,
   moving about: 6 Zombie_Pause, 7 and 8 the chase up and down a slope, 13 Zombie_ChaseAround, 14 Zombie_GoToPoint, 17
   Zombie_GoAroundObstacle, 18 Zombie_ApproachObstacle, 29 Zombie_GoToTargetNode; action 7 is doors).
   unkD45 is the slope under the zombie: 1 uphill, -1 downhill, 0 flat. Its fast walk is motion 8 on flat ground,
   0xC uphill and 0xE downhill; its normal walk is 5, 0xB and 0xD (the chase and slope steps pick between them, and
   the slope under it changes as it goes, so these are walks, not standing poses).

   Games: File 1 only.
   Versions: Japanese. */

#include "zombie_f1.h"
#include "enums/act_zombie.h"
#include "game_enemies_zombie_decls.h"

/* The zombie walks to a point to one side of its target (its detour goal, goalPos) to come at the player another way.
   It goes on to the next piece when: the target is in front of it (inside half its view each side) and within 100
   game units, its walk count runs out, it is within 50 game units of the goal, or it no longer has a target (enemy
   mark 0x800 off). On a slope it changes to the slope chase (step 7 uphill, step 8 downhill). If it can reach the
   target directly, it goes for it instead.
   Runs every frame it is in action 1 (Zombie_Move), step 13 (Zombie_ChaseAround), piece 2; you see it shuffle round
   towards the player.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ApproachDetourGoal(Thing *t) {
    f32 goalDist;
    s16 halfCone;

    if (Zombie_CanChaseTarget(t) != 0 &&
        Zombie_ChooseActionByTargetHeight(t) != 0) {
        return;
    }
    /* Walk on at its speed (its walk speed times unkC40, a speed it may build up); each time the motion reaches its
       end (answer 1), one walk fewer; the fast walk, motion 8, then gives way to its chase motion (timer0). */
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
        goalDist = 51.0f; /* no goal: count it as just too far, so this test never ends the walk */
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

/* The zombie stays at its post: 30 game units in front of its enemy set's place (D_006E5548, turned the way it
   faces), groaning now and then. When someone touches it (grabAnswer 1) and becomes its target, it growls (sound 0xE)
   and grabs them (action 2, step 8, Zombie_PlacedGrab).
   Runs every frame it is in action 2 (Zombie_RunGrab), step 7 (Zombie_HopToSetPlace), piece 2; you see it stand and
   moan until a player comes too close.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_HoldSetOffset(Thing *t) {
    Vec3 ofs;

    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    if (--t->timer2 <= 0) {
        /* every 6 seconds (360 sixtieths), one of its 16 groans (sounds 0x48 to 0x57), at random */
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

/* Hurt step 4: the zombie falls to the floor after a hit. With posture 2 (how it is lined up; posture is 0 standing
   on the floor, other numbers the other ways it can lie or lean) it plays motion 0x25, else 0x26. Past frame 100 of
   that motion (over 3 seconds in) on a slope, its body is tilted to the slope. When the motion ends it is down
   (action 4): with posture 2 at down step 0 (Zombie_LieDowned), else step 2 (Zombie_LieThenGetUp); when it is dead
   and will come back elsewhere (Zombie_IsDeadToRespawn), step 0xA or 0xB instead (Zombie_Relocate and
   Zombie_RelocateOtherPose: it fades away and reappears at another place). The name "stand up" is a fan's label: the
   code shows it going down.
   Runs every frame it is in action 3 (Zombie_MarkSetAndRunStep), step 4; you see it collapse.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_StandUp(Thing *t) {
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    gEnemySets[t->set].unk45 &= 0xF7; /* its enemy set's 8 mark off (what that mark is for is not known yet) */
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
        /* on a slope (unkD45 not 0), past frame 100: tilt the body to the slope */
        } else if (t->unkD45 != 0 && !(t->motionTracks[0].frame <= 100.0f)) {
            Zombie_AlignPoseToSlope(t, (s8)(t->act[3] & 1));
        }
        break;
    }
}

/* The zombie walks for a while (timer1, in frames at 30 a second), using the fast walk for the ground under it: 8 on
   the flat, 0xC uphill, 0xE downhill, changing as the slope under it (unkD45) changes. Then it walks its route
   (action 1, step 1, Zombie_WalkRoute). Its animation's move is not scaled and nothing can hit it (move marks 0xC).
   No caller has been found, in C, in the machine code or as an address in a table.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_SwitchIdleByIncline(Thing *t) {
    ZombieInclineView *z = (ZombieInclineView *)t;

    t->moveFlags = 0xC; /* for this frame: nothing can hit it (4), its animation's move is not scaled (8) */
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    if (--t->timer1 <= 0) {
        Enemy_EnterAction(t, 1, 1); /* to Zombie_WalkRoute */
        return;
    }
    /* slopeStep: the ground it walks on now (0 flat, 1 uphill, 2 downhill); change the walk when the ground does */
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

/* Hands back the number it is given. Zombie_HoldDoorAndStepToSpot passes a depth through it as it works out how far
   the zombie is from its spot.
   Code note: passing the number through makes the rebuilt program read it in the original's order; the game plays
   the same. Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
static inline f32 Z_F32(f32 v) {
    return v;
}

/* Carries out one command of a zombie's little script: some rooms give a zombie a list of commands to follow (wait,
   walk to a place, use a door). Called by Zombie_RunScriptCommand for each new command. In: t, the zombie; its
   command number (op) and the command's numbers (arg0, arg1). Out: 1 when the zombie goes on to act on the command,
   0 for command 7.
   The commands:
     0  wait arg0 frames (cmdTarget is the count)
     1  wait arg0 frames, or until event flag arg1 is set (cmdSub)
     2  walk to place arg0 from the table D_006E4E60 (the row for this zombie's variant, unkBA7)
     3  walk to door arg0's spot (Char_FindPosePlace); with no spot, go straight on to the next command
     4  the same for fixed pose arg0 (pose numbers start at 16)
     5  wait arg0 frames (as command 0)
     6  walk to place arg0 from the table D_0023AD48
     7  end the script: the zombie's variant (unk_4) becomes arg0
   Zombie_TickScriptWait checks each frame whether the command is done.
   Name: worked out from what it does.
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

/* Piece 7 of Zombie_GoThroughDoor (action 7, step 0): the zombie waits at a shut door, edging onto its spot.
   It keeps playing the motion an earlier piece started (it starts none here). When the door's
   state (Switch_GetStatus) is 1, 5 or 6, or the door zone 25 game units in front of it answers "open" (doorAction 7),
   it goes on (piece 8) with motion 0x59 and leaves hits and collision. When no door zone answers at all, it ends the
   action (Enemy_EndAction) and chooses what to do next. Each frame it steps 5 game units towards its spot (spotPos,
   moved by accel) until it is within 5.
   Runs every frame it is in that piece; you see it push at the door until it gives.
   Name: worked out from what it does (first given by a fan's label list).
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

    t->moveFlags = 5; /* for this frame: walls do not stop it (1) and nothing can hit it (4) */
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
    /* ask the zones within 50 game units of a point 25 game units ahead of it */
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

/* Piece 3 of Zombie_OpenDoor (action 7, step 1): the zombie walks through the open door for timer1 frames, with the
   fast walk for the ground under it (8 flat, 0xC uphill, 0xE downhill). Then, by the door's link (door number plus
   16: read_zone_link_endpoint): no link, it waits at the door (action 7, step 2, Zombie_DoorDelay); a link that leads
   nowhere now, it ends the action; else it follows its route through to the room the door leads to
   (Zombie_FinishRouteToDoor).
   Walls do not stop it, it keeps its floor, nothing can hit it and the players' aim and partners skip it.
   The ground it walks on is kept in act[3] here, but the code writes the new value into act[2]: the piece number
   itself. So when the ground changes the zombie jumps to piece 1 or 2 of Zombie_OpenDoor and piece 0 restarts it;
   on flat ground (0) it starts the door's opening again. Whether this is meant is not known.
   Runs every frame it is in that piece; you see it step through the doorway.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
// src: BEHAVIOUR (directional slope wait)
void Zombie_WaitSlopeAndCrossDoor(Thing *t) {
    ZombieStreamView *v = (ZombieStreamView *)t;
    u8 active;
    u8 bank;
    u8 id;

    t->moveFlags = 0xF; /* for this frame: walls do not stop it, it keeps its floor, nothing can hit it, its
                           animation's move is not scaled */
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

/* Chooses what a zombie of the ordinary kinds (rows 0, 8 and 10 of the choosers) does next about its target.
     Interest in the target under 4000 (interest builds up to 8191 as it sees and hears someone): idle (step 0).
     The target has status mark 0x20000000 (which state that is has not been checked) and is within 150 game units,
     and a door lock lies between them (Coll_DoorLockAhead, testing 120 game units ahead at a height of 110, answers
     2): it turns to that wall and takes step 0x1D (29, Zombie_GoToTargetNode).
     It can chase the target: it does (Zombie_ChooseActionByTargetHeight starts the chase).
     A door lock 150 game units straight ahead (answer 1): step 0x12 (18, Zombie_ApproachObstacle).
     Else, more than 150 game units from the target, the right go-to step (Zombie_ChooseGoToTargetStep); nearer,
     step 6 (Zombie_Pause).
   Then it sets its wait and clears its event code.
   Runs when a zombie's action ends or it starts to wander: rows 0, 8 and 10 of gZombieChoosersOnWander and
   gZombieChoosersAfterAction; you see it decide where to go.
   Name: worked out from what it does (first given by a fan's label list).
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

/* Chooses the zombie's next action by its plan (unkD60, a number its room set-up gives), for zombies of kind 1.
   Mostly it chases its target when it can; else:
     plans 0, 5 and 8: pause (action 1, step 6, Zombie_Pause);
     plan 1: with no target and little interest (under 4000), pause; else, when its target is in its zone and more
       than 50 game units away, go round to it (step 13, Zombie_ChaseAround); else pause;
     plan 2: go to a point (step 14, Zombie_GoToPoint);
     plans 3 and 4: within 50 game units of its goal (the place at 0xD48), use the door (action 7, ZOMBIE_ACT_USE_DOOR,
       step 0 to go through, step 1 to open it); else go to a point (step 14);
     plan 6: go round an obstacle (step 17, Zombie_GoAroundObstacle);
     plan 7: nothing changes.
   Then it sets its wait and clears its event code.
   Runs when a kind 1 zombie's action or move ends, or it starts to wander: row 1 of gZombieChoosersAfterAction,
   gZombieChoosersAfterMove and gZombieChoosersOnWander (run by Enemy_EndAction, Enemy_SaveOldActionAndEnd and
   Zombie_StartWander).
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

/* Answers whether event flag id is on. The event flags are kept 32 to a word in gWorldState.flagBanks[6], so flag id
   is in word id / 32, at mark id % 32. Called by Zombie_TickScriptWait.
   Code note: the word is read before the mark is worked out, as the original does; the game plays the same.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
static inline s32 Zombie_FlagSet(s16 id) {
    u32 word = gWorldState.flagBanks[6][id >> 5];

    return word & (1 << (id & 0x1F));
}

/* Each frame of a zombie's little room script: is its command done? When it is, the zombie goes on to the next
   command (Zombie_RunScriptCommand). Also when its enemy set's script has moved past this command (scriptStep beyond
   scriptSeq), it goes on at once. By the command (see Zombie_RunScriptOp):
     0      the wait (cmdTarget) has run out
     1, 5   the wait has run out; or the event flag the command names is set: then it goes on at once if the wait
            left is no longer than the command's second number, else the wait is cut to that number (once)
     2, 6   it is within 50 game units of the place
     3, 4   the door has been reached (cmdLatch set)
     7, 8   never: the script has ended
   No caller has been found, in C, in the machine code or as an address in a table.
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

/* Action 10, step 1: the zombie comes back into the room walking. It walks for its start delay (from the table
   gZombieWaitTimes, by its enemy set's startDelay, 0 to 7), with the fast walk for the ground under it (8 flat, 0xC
   uphill, 0xE downhill). Then it ends the action and chooses what to do (Enemy_SaveOldActionAndEnd). While it walks
   in, walls do not stop it, nothing can hit it, the players' aim and partners skip it.
   Runs every frame it is in action 10 (Zombie_ReenterRoom), step 1; you see it shamble in.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_WaitInitialIncline(Thing *t) {
    ZombieInitInclineView *z = (ZombieInitInclineView *)t;

    t->moveFlags = 0xD; /* for this frame: walls do not stop it, nothing can hit it, its move is not scaled */
    t->noHitTimer = 0xFF; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->enemyFlags |= 8; /* the 8 enemy mark on (what it does is not known yet) */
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
        /* the walk's length: its enemy set's start delay picks one of eight times; the pick is kept in the set's
           entry of D_0071A06E */
        D_0071A06E[t->set].waitIdx = gEnemySets[t->set].startDelay % 8;
        t->timer1 = gZombieWaitTimes[D_0071A06E[t->set].waitIdx];
        /* variant 1 (unk_4) follows a little room script: start it from the beginning */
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
