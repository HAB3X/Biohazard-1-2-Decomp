/* FILE 1 ONLY | game > enemies > leechman > leechman_choose_action_f1.c */
/* The Leech Man (enemy type 27), File 1: choosing what to do next, and the small jobs that go with it (starting a
   motion, starting an action, and two tests).

   The list of the Leech Man's actions and steps, and the words used, are at the top of leechman_steps_f1.c.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"
#include "vu0.h"
#include "enemy_update.h"
#include "gamma_hunter.h"
#include "regis_licker.h"
#include "game_enemies_leechman_decls.h"
#include "game_enemies_leechman_file_types.h"
#include "game_enemies_leechman_types.h"
#include "enums/act_leechman.h"



u8 Leechman_FindTargetOrItem(Thing *t);
s32 Leechman_CanAttackNearTarget(Thing *t);
s32 Coll_DoorLockAhead(Thing *t, f32 *off, s16 ang, f32 *hit,
                                                                  f32 *normal);
void Leechman_ChooseIdleStep(Thing *t);
void Leechman_StartAction(Thing *t, s32 act, s32 step);
void Leechman_SetStepTimers(Thing *t);
s8 Actor_AdvanceMotionTracks(Thing *t, f32 speed); /* > 0: the motion has ended */

/* Starts a motion (an animation) for the Leech Man.

   In: t, the Leech Man; motion, the motion's number; start, the frame to start it at.
   Out: nothing. If that motion is playing already, it is moved on by one frame instead.

   How the change looks: the old animation fades into the new one over 40 animation frames (about 1.3 seconds at 30 a
   second), except that these start at once: motion 5 (coming out of hiding), 0x21 and 0x22 (the turns while lying
   down), motions 15 to 22 (the two grabs), and motion 6 when it follows motion 5. Coming out of a walk or run (2 or 3)
   into standing (0) or motion 14, two settings go on the main animation first (bits 2 and 0x80; what they change is not
   known yet).

   When the game runs it: from the Leech Man's steps, whenever it changes what it does.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Leechman_PlayMotion(Thing *t, s32 motion, f32 start) {
    f32 blend = 40.0f; /* how many frames the change takes */
    s16 cur = t->motion; /* the motion playing now */

    if (cur != motion) {
        if (motion == 5 || motion == 0x21 || motion == 0x22) {
            blend = 0.0f;
        } else if (motion >= 15 && motion <= 22) {
            blend = 0.0f;
        } else if (motion == 6 && cur == 5) {
            blend = 0.0f;
        }
        if ((cur == 2 || cur == 3) && (motion == 14 || motion == 0)) {
            or_primary_motion_track_flags_82(t); /* the two settings (bits 2 and 0x80) */
        }
        Enemy_StartMotion(t, motion, start, blend);
    } else {
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    }
}

/* Chooses the Leech Man's next idle step.

   What the player sees: an idle Leech Man mostly wanders; now and then it stands, listens or turns instead. With
   nothing left to do in the room, it leaves.
   When the game runs it: when an idle step ends, and when another step finds nothing to do.
   In: t, the Leech Man. Out: nothing; the new step is set, with its timers, and (online) the others are told.

   How it chooses:
      it should leave the room (Leechman_ShouldLeaveRoom)   step 11, walking to the leaving point
      it was in an idle step (0 to 3)                       one time in 16 each: step 0 (stand), 1 (listen) or
                                                            2 (turn); else step 3 (wander)
      it was doing something else                           step 0, and its minimum stay of a minute starts again

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Leechman_ChooseIdleStep(Thing *t) {
    /* Remember what it was doing; the new step starts from its first piece; the time spent on a target is cleared. */
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    ((Leechman *)t)->chaseTime = 0;
    if ((s8)Leechman_ShouldLeaveRoom(t)) {
        Leechman_StartAction(t, 1, 11);
        return;
    }
    if (t->act[0] == 1 && t->act[1] >= 0 && t->act[1] < 4) {
        /* A random number from 0 to 15. */
        switch (random_number(1) & 0xF) {
        case 0:
            t->nextStep = 0;
            break;
        case 1:
            t->nextStep = 1;
            break;
        case 2:
            t->nextStep = 2;
            break;
        default:
            t->nextStep = 3;
            break;
        }
    } else {
        ((Leechman *)t)->wait = 3600 / gFrameStep;
        t->nextStep = 0;
        /* Coming from certain motions, the standing step first plays a short motion that leads into it: piece 10
           (motion 11) after the reach (motion 0xE) or the end of a grab (0x12 ends the first grab, 0x16 the second);
           piece 5 (motion 10) after the run (3). */
        switch (t->motion) {
        case 0xE:
        case 0x12:
        case 0x16:
            t->act[2] = 10;
            break;
        case 3:
            t->act[2] = 5;
            break;
        }
    }
    t->act[0] = 1;
    t->act[1] = t->nextStep;
    Leechman_SetStepTimers(t);
    t->tellOthers = 1; /* (online) tell the other players' machines */
}

/* Chooses what the Leech Man does about its target.

   What the player sees: the Leech Man attacks someone in reach, comes after someone further off, turns round to someone
   behind it, or loses interest and idles.
   When the game runs it: when a step that deals with the target ends. Nothing happens without a target.
   In: t, the Leech Man. Out: nothing; the new action and step are set, with their timers, and the others are told.

   How it chooses, in this order:
      it finds no target or item any more                     idle (Leechman_ChooseIdleStep)
      it is going for an item (step 8)                        nothing changes
      the target has status bit 0x20000000 (not known yet),
      is within 350 units, and a test 120 units ahead
      towards it meets a surface of kind 2 (not known yet)    step 14: it beats on what is in the way
      the target is within 100 units and can be attacked      attack: the grab (step 1) if the two are at the same
                                                              height (within 20 units), else the swipe (step 0)
      the target can be reached within 350 units              the swipe, if it did not just attack and its timer
                                                              is at 0; else chase (step 5), or wait (step 4)
                                                              within 100 units
      otherwise                                               chase, or wait within 100 units
   Then two changes: after the reach (0xE) or the end of a grab (0x12, 0x16) the standing and waiting steps start at
   piece 10; and a chase or wait towards a target more than a quarter turn to the side becomes a turn on the spot (step
   6).

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Leechman_ChooseAction(Thing *t) {
    f32 hit[3]; /* where a wall was found */
    f32 normal[3]; /* which way that wall faces */
    ActorV3 off = D_006D7008; /* where the test starts: 110 up and 120 ahead of it (action_offsets_f1.c) */
    DrawObjFull *p = t->target; /* who it is after */

    if (p == NULL) {
        return;
    }
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    /* Nothing to go for any more: idle. Going for an item (step 8): keep at it. */
    if ((u8)Leechman_FindTargetOrItem(t) == 0) {
        Leechman_ChooseIdleStep(t);
        return;
    }
    if (t->act[0] == 1 && t->act[1] == 8) {
        return;
    }
    /* Something stands in the way of a target close by: beat on it (step 14). */
    if ((p->status & 0x20000000) && t->targetDist <= 350.0f &&
        Coll_DoorLockAhead(
            t, off.v, (s16)Enemy_GetBearingToPlayer(t, p->kind), hit, normal) == 2) {
        Leechman_StartAction(t, 1, 14);
        return;
    }
    /* In reach: the grab (attack step 1) at the same height, else the swipe (attack step 0). */
    if (Leechman_CanAttackNearTarget(t)) {
        if (flAbs(p->pos[1] - t->pos[1]) < 20.0f) {
            t->act[0] = LEECHMAN_ACT_ATTACK;
            t->act[1] = 1;
        } else {
            t->act[0] = LEECHMAN_ACT_ATTACK;
            t->act[1] = 0;
        }
    /* In front of it (a half turn wide, seen from bone 0x15) within 350 units: the swipe, unless it has just
       attacked or its first timer is still running; else chase (step 5), or wait (step 4) within 100 units. */
    } else if (Npc_MayInteractWith(t, p, 0x8000, 0x15, 350.0f)) {
        if (t->prevAct[0] != 2 && t->timer0 == 0) {
            t->act[0] = LEECHMAN_ACT_ATTACK;
            t->act[1] = 0;
        } else if (!(t->targetDist <= 100.0f)) {
            t->act[0] = 1;
            t->act[1] = 5;
        } else {
            t->act[0] = 1;
            t->act[1] = 4;
        }
    /* Further off or behind it: chase, or wait within 100 units. */
    } else if (!(t->targetDist <= 100.0f)) {
        t->act[0] = 1;
        t->act[1] = 5;
    } else {
        t->act[0] = 1;
        t->act[1] = 4;
    }
    /* The two changes from the opening comment: the lead-in piece 10, or the turn on the spot (0x4000 is a quarter
       turn). */
    if (t->motion == 0xE || t->motion == 0x12 || t->motion == 0x16) {
        if (t->act[0] == 1 && (t->act[1] == 0 || t->act[1] == 4)) {
            t->act[2] = 10;
        }
    } else if (t->act[0] == 1 && (t->act[1] == 4 || t->act[1] == 5) && (t->targetAngle < -0x4000
            || t->targetAngle > 0x4000)) {
        t->act[0] = 1;
        t->act[1] = 6;
    }
    /* An attack clears the time spent on this target. */
    if (t->act[0] == LEECHMAN_ACT_ATTACK) {
        ((Leechman *)t)->chaseTime = 0;
    }
    Leechman_SetStepTimers(t);
    t->tellOthers = 1; /* (online) tell the other players' machines */
}

/* Starts an action at a step, from its first piece.

   When the game runs it: whenever a step of the Leech Man decides what comes next.
   In: t, the Leech Man; act, the action; step, the step.
   Out: nothing; the old action and step are remembered, the new step's timers are set, and the others are told.

   Games: File 1 only.
   Versions: Japanese. */
void Leechman_StartAction(Thing *t, s32 act, s32 step) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    Leechman_SetStepTimers(t);
    t->tellOthers = 1; /* (online) tell the other players' machines */
}

s32 Enemy_BothOnUnmarkedFloor(Thing *t);

/* May the Leech Man not come out in this room?

   When the game runs it: when the Leech Man looks for a room to go to.
   In: flag, the Leech Man's group (Enemy.group, from its set-up); room, the room asked about.
   Out: 1 when the room is closed to it, 0 when it may come out there. Online, no room is closed.

   Offline, room 0x1B (27) is closed to every Leech Man (Leechman_Init also clears its points), and room 0x20 to all
   but the Leech Man whose group is 2. The group is a number its enemy set gives it; which rooms of The Hive 0x1B and
   0x20 are is not known yet.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Leechman_IsRoomClosed(u8 flag, u16 room) {
    if (!is_session_offline()) {
        return 0;
    }
    if (room == 0x1B) {
        return 1;
    }
    if (flag != 2) {
        if (room == 0x20) {
            return 1;
        }
    }
    return 0;
}

/* Can the Leech Man attack its target from where it stands?

   In: t, the Leech Man.
   Out: 1 when it has a target, both stand on ordinary floor (Enemy_BothOnUnmarkedFloor: no special floor marks under
   either), and the target is within 100 units, in the half circle in front of it (0x8000 is half a turn), seen from
   bone 0x15. Otherwise 0.

   Code note: the three tests stay three separate "return" lines so it rebuilds exactly; the game plays the same.

   When the game runs it: from Leechman_ChooseAction, when it decides whether to attack.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Leechman_CanAttackNearTarget(Thing *t) {
    DrawObjFull *target = t->target; /* who it is after */

    if (target == NULL) {
        return 0;
    }
    if (!(s8)Enemy_BothOnUnmarkedFloor(t)) {
        return 0;
    }
    if ((s8)Npc_MayInteractWith(t, target, 0x8000, 0x15, 100.0f)) {
        return 1;
    }
    return 0;
}
