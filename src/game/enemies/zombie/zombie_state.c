/* BOTH GAMES | game > enemies > zombie > zombie_state.c */
/* Zombie (type 1), both games: changing the zombie's state and motion: entering an action and step, ending an action to
   go back to idling, starting a motion (Zombie_SetMotion and its variants), turning the zombie, telling the other
   players what it did and testing whether it can chase its target. Zombie_ChooseActionByTargetHeight picks a grab by
   where the target is.

   When the game runs them: the helpers here run whenever a zombie step changes what the zombie does.
   Times: a count set as N x gFrameStep or N / gFrameStep is in 60ths of a second (gFrameStep is 2 in normal play,
   which runs 30 frames a second); a plain count lowered by 1 a frame counts 30 a second. Distances are game units.
   Angles: 0x10000 is one full turn.
   Words used below: an enemy's action (act[0]) and step (act[1]) say what it is doing (docs/enemies/zombie.md
   lists them in words); a motion is one of its animations, by number (the two games number them differently). Its
   kind (unk4, from its enemy set) picks how it behaves: kind 1 follows a script, kind 6 stands at its set's place,
   kind 9 lies in wait. Online, one machine runs each enemy (Enemy_IsRunByThisMachine) and tells the others.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "options.h"
#include "object.h"
#include "effect.h"
#include "gamedecl.h"
#include "enemy_ai.h"
#include "enemy_update.h"
#include "actor_f2.h"
#include "avatar_scene_f1_decls.h"
#include "game_enemies_zombie_decls.h"
#include "enums/act_zombie.h"

/* A target as Zombie_CanChaseTarget sees it. */
typedef struct {
    u8 unk0[8];
    u8 act;             /* 0x008 */
    u8 unk9[0x38 - 0x9];
    f32 pos[3];         /* 0x038 */
    u8 unk44[0xBA0 - 0x44];
    s32 status;         /* 0xBA0 */
} Target;

extern void (*gZombieChoosersAfterAction[])(Thing *t);
extern void (*gZombieChoosersOnWander[])(Thing *t);
extern void (*gZombieChoosersAfterMove[])(Thing *t);

/* Zombie_SetWait (zombie_hit_and_wait.c) sets the new step's wait. */
void Zombie_SetWait();

void Zombie_PickStagger(Thing *t);
s8 Actor_AdvanceMotionTracks(Thing *t, f32 speed);   /* > 0: the motion has ended */
void Enemy_SetEventCode(Thing *t, s32 n);
void Zombie_ReadScriptCommand();
s32 Zombie_RunScriptOp(Thing *t);
s8 flGetHierarchySI(const f32 *pos, s8 group);
u8 Enemy_TurnYawLimited(Actor *t, s16 turn, s16 step);
void Enemy_StartMotionOnTrack(Thing *t, s16 motion, s8 layer, f32 start, f32 blend);

/* Moves a zombie to action `act`, step `step`, from its first piece: it keeps the old pair as the previous one, sets
   the new step's wait (Zombie_SetWait) and picks the news to send the other players (Enemy_SetEventCode): code 5 for
   one of its grabs (action 2, step 0, 1, 2 or 8), 4 when it was down coming back or moved elsewhere (action 4, step
   8, 10 or 11), 3 when it was down getting up, else 0.
   Called by Enemy_ChaseTarget, Enemy_StartAction1ByOnline, Zombie_AppearAtDoorWait and 119 others, whenever a zombie
   starts doing something new.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Enemy_EnterAction(Thing *t, s32 act, s32 step) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    Zombie_SetWait(t); /* the new step's wait */
    if ((u8)act == 2 && ((u32)(u8)step <= 2 || (u8)step == 8)) { /* one of its three grabs, or the placed grab */
        Enemy_SetEventCode(t, 5);
        return;
    }
    if (t->prevAct[0] == 4) { /* it was down */
        if (t->prevAct[1] == 8 || t->prevAct[1] == 10 || t->prevAct[1] == 11) { /* coming back, or moved elsewhere */
            Enemy_SetEventCode(t, 4);
        } else { /* getting up */
            Enemy_SetEventCode(t, 3);
        }
    } else { /* anything else */
        Enemy_SetEventCode(t, 0);
    }
}

#ifdef VERSION_F2
extern void (*gZombieChoosersOnWander[])(Thing *t);
#endif
/* What a zombie does when it starts wandering. On another player's machine it waits for the news of the machine
   that runs it: kind 6 stands at its set's place (action 1, step 24), kind 9 lies and waits (step 25), any other
   idles (step 0), and its old action is kept. On the machine that runs it, its kind's chooser picks
   (gZombieChoosersOnWander, one row per kind).
   Called by Zombie_HoldPoseRecheck, Zombie_LieWaitRecheck, Zombie_PatrolFinish and 7 others.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_StartWander(Thing *t) {
    if (Enemy_IsRunByThisMachine(t) == 0) {
        t->prevAct[0] = t->act[0];
        t->prevAct[1] = t->act[1];
        t->act[2] = 0;
        t->act[3] = 0;
        if (t->unk4 == 6) {
            t->act[0] = ZOMBIE_ACT_MOVE;
            t->act[1] = 0x18; /* step 24: stand at its set's place */
        } else if (t->unk4 == 9) {
            t->act[0] = ZOMBIE_ACT_MOVE;
            t->act[1] = 0x19; /* step 25: lie and wait */
        } else {
            t->act[0] = ZOMBIE_ACT_MOVE;
            t->act[1] = 0; /* step 0: idle */
        }
        Zombie_SetWait(t);
    } else { /* this machine runs it: its kind's own choice */
#ifdef VERSION_F2
        gZombieChoosersOnWander[t->unk4](t);
#else
        gZombieChoosersOnWander[t->unk4](t);
#endif
    }
}

#ifdef VERSION_F2
extern void (*gZombieChoosersAfterAction[])(Thing *t);
#endif
/* Ends a zombie's current action. On another player's machine it waits for the news of the machine that runs it:
   kind 6 hops back to its set's place (action 2, step 7, Zombie_HopToSetPlace), kind 9 lies and waits (action 1,
   step 25), any other idles (action 1, step 0); its old action is kept. On the machine that runs it, its kind's
   chooser picks what comes next (gZombieChoosersAfterAction, one row per kind).
   Called by Enemy_ChaseTarget, Zombie_ActAtMarkDone, Zombie_ActAtMarkStart and 52 others, when an action is over.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Enemy_EndAction(Thing *t) {
    if (!Enemy_IsRunByThisMachine(t)) { /* another machine runs it: wait here for its news */
        t->prevAct[0] = t->act[0];
        t->prevAct[1] = t->act[1];
        t->act[2] = 0;
        t->act[3] = 0;
        if (t->unk4 == 6) {
            t->act[0] = ZOMBIE_ACT_RUN_GRAB;
            t->act[1] = 7; /* action 2, step 7: hop back to its set's place */
        } else if (t->unk4 == 9) {
            t->act[0] = ZOMBIE_ACT_MOVE;
            t->act[1] = 0x19; /* step 25: lie and wait */
        } else {
            t->act[0] = ZOMBIE_ACT_MOVE;
            t->act[1] = 0; /* step 0: idle */
        }
        Zombie_SetWait(t);
    } else { /* this machine runs it: its kind's own choice */
#ifdef VERSION_F2
        gZombieChoosersAfterAction[t->unk4](t);
#else
        gZombieChoosersAfterAction[t->unk4](t);
#endif
    }
}

#ifdef VERSION_F2
/* Code note: declared static (kept in this file), as in the original, so f2_func_00687AD0 below rebuilds exactly. */
static s32 Zombie_CanAttackTarget(ActorF2 *a);

/* Gives back the number it is given. Code note: written as a function so one sum is added up in the original's
   order and the original rebuilds exactly.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static inline s32 IdS32(s32 v) {
    return v;
}

/* What a File 2 kind 4 zombie does when an action ends and it has a target: it turns and swipes (action 2, step 12)
   when it may attack (Zombie_CanAttackTarget) and notices the target within 150 units; else it chases (action 1,
   step 4) when its interest in the target is 4000 or more (out of 8191), or idles (step 0). The others are told.
   Row 4 of gZombieChoosersAfterAction, which Enemy_EndAction runs.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_ChooseReactStep(ActorF2 *a) {
    ActorF2 *target;

    target = a->target;
    if (target != NULL) {
        a->unkBFC = a->act[0]; /* keep the old action and step */
        a->unkBFD = a->act[1];
        a->act[2] = 0;
        a->act[3] = 0;
        /* close enough to attack, and it notices the target within 150 units all round (0x10000: a full turn) */
        if (Zombie_CanAttackTarget(a) && Enemy_Notices((Thing *)a, target, 0x10000, a->unkD6D, 150.0f)) {
            Enemy_EnterAction((Thing *)a, 2, 0xC); /* turn and swipe (action 2, step 12) */
            return;
        }
        /* its interest in the target (interest table at 0xC00, 0 to 8191) is 4000 or more: chase, else idle.
           Code note: the table is read by address, with IdS32, so the original rebuilds exactly. */
        if (target != NULL && *(s16 *)(a->targetIndex * 2 + (a->unkC42 * 0x14 + IdS32((s32)a)) + 0xC00) >= 0xFA0) {
            Enemy_IsPointWithinRange(target->pos, a->pos, 150.0f); /* the original drops the answer */
            a->act[0] = ZOMBIE_ACT_MOVE;
            a->act[1] = 4;
        } else {
            a->act[0] = ZOMBIE_ACT_MOVE;
            a->act[1] = 0;
        }
        Zombie_SetWait((Thing *)a); /* the new step's wait */
        Enemy_SetEventCode((Thing *)a, 0); /* tell the other players */
    }
}
#endif

/* Turns an enemy toward a heading by at most `step` a frame (angles: 0x10000 is a full turn); returns 1 when it has
   reached the heading, else 0. You see the enemy turn to face something.
   Called by AlphaHunter_AttackUnarmedTarget, AlphaHunter_AttackWeakTargetF2, AlphaHunter_CloseAttack and 20 others.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
u8 Enemy_TurnYawLimited(Actor *t, s16 turn, s16 step) {
    u8 r;

    if (turn <= step && turn >= -step) {
        t->rot[1] += turn;
        r = 1;
    } else {
        if (turn > 0) {
            t->rot[1] += step;
        } else {
            t->rot[1] -= step;
        }
        r = 0;
    }
    return r;
}

/* A kind 1 zombie (one that follows a script, a list of commands such as walk to a mark or wait for a flag) reads
   and runs its script's commands one after another until one says to stop for now, counting every command it
   reads; its enemy set keeps the count so it can pick up there later, and the other players are told.
   Called by Zombie_RunScriptOp, Zombie_StartScript and Zombie_TickScriptWait.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_RunScriptCommand(Thing *t) {
    s8 done = 0;

    while (!done) { /* read and run commands until one says to stop for now */
        Zombie_ReadScriptCommand(t);
        done = Zombie_RunScriptOp(t);
        t->unkD7B++; /* one more command read */
    }
    t->unkD78 = 0; /* the new command's count starts at 0 */
    gEnemySets[t->set].scriptStep = t->unkD7B; /* its set keeps how far it has got, to pick up there later */
    t->tellOthers = 0x34; /* (online) tell the other players: message 0x34, its script moved on */
}

/* Starts a zombie motion, blending the old one into it over a time chosen by its action and the two motions (a third
   of a second as a rule; none during set-up; two thirds, a quarter or a sixth for some pairs); the same motion just
   runs on. A walk started again while it was walking picks up at frame 56. The two games number the zombie's
   motions differently; File 2 also clears its turned-bone angles (func_00688410) first whenever it blends.
   Called by Enemy_HoldTarget, Enemy_SlideToSavedPos20, Zombie_ActAtMarkCycles and 210 others.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_SetMotionBlend(Thing *t, s32 motion, s8 mode) {
    f32 start;
    f32 blend = 10.0f * (f32)(u32)gFrameStep; /* the usual blend: a third of a second (blends are in 60ths) */
    s16 cur = t->motion;

    start = 0.0f;
    if (cur != motion) {
#ifdef VERSION_F2
        /* File 2: set-up (action 0) cuts straight to the motion; moving about (action 1) blends longer into and out
           of motion 1 (two thirds of a second), shorter into the walk 3 (a sixth), and a quarter of a second for
           3 to 4 or 5 and back to 2; down (action 4) blends a third or a sixth of a second (plain 20 and 10); a
           zombie that was moved elsewhere cuts straight to its lying motion; three grab motions run on with no
           blend. */
        if (t->act[0] == 0) {
            blend = 0.0f;
        } else if (t->act[0] == ZOMBIE_ACT_MOVE) {
            if (motion == 1 || cur == 1) {
                blend = 20.0f * (f32)(u32)gFrameStep;
            } else if (motion == 3) {
                blend = 5.0f * (f32)(u32)gFrameStep;
            } else if (t->act[1] == 6 && cur == 3) {
                blend = 20.0f * (f32)(u32)gFrameStep;
            } else if (cur == 3 && (motion == 4 || motion == 5)) {
                blend = 15.0f * (f32)(u32)gFrameStep;
            } else if ((cur == 4 || cur == 5) && motion == 2) {
                blend = 15.0f * (f32)(u32)gFrameStep;
            }
        } else if (t->act[0] == ZOMBIE_ACT_DOWNED) {
            if ((cur == 0x14 && motion == 0x13) || (cur == 0x15 && motion == 0x12)) {
                blend = 20.0f;
            } else {
                blend = 10.0f;
            }
        } else if (t->act[0] == ZOMBIE_ACT_WAIT_TO_APPEAR) {
            if (t->prevAct[0] == 4 && (t->prevAct[1] == 10 || t->prevAct[1] == 11) && (cur == 0x12 || cur == 0x13)) {
                blend = 0.0f;
            } else if ((cur == 0x32 && motion == 0x33) || (cur == 0x33 && motion == 0x37)) {
                blend = 10.0f;
            }
        } else if (t->act[0] == ZOMBIE_ACT_RUN_GRAB) {
            if (cur == 0x3A && motion == 0x3B) {
                blend = 0.0f;
            }
            if (cur == 0x3B && motion == 0x3C) {
                blend = 0.0f;
            }
            if (cur == 0x3C && motion == 0x3D) {
                blend = 0.0f;
            }
        }
        if (motion == 3 && t->unkC37) { /* back to the walk while it was walking: pick it up at frame 56 */
            start = 56.0f;
        }
        if (blend != 0.0f) {
            func_00688410(t); /* clear its turned-bone angles before blending */
        }
        switch (mode) {
        case 1: /* on track 1 only */
            Enemy_StartMotionOnTrackF2(t, motion, 1, start, blend);
            break;
        default: /* on every track */
            Enemy_StartMotionLayers(t, motion, start, blend);
            break;
        }
#else
        /* File 1: the same rules with File 1's motion numbers (1 to 3 in place of 1, the walk 8 in place of 3, and
           so on). */
        if (t->act[0] == ZOMBIE_ACT_INIT) {
            blend = 0.0f;
        } else if (t->act[0] == ZOMBIE_ACT_MOVE) {
            if ((motion > 0 && motion <= 3) || (cur > 0 && cur < 4)) {
                blend = 20.0f * (f32)(u32)gFrameStep;
            } else if (motion == 8) {
                blend = 5.0f * (f32)(u32)gFrameStep;
            } else if (t->act[1] == 6 && (cur == 8 || cur == 12 || cur == 14)) {
                blend = 20.0f * (f32)(u32)gFrameStep;
            } else if (cur == 8 && (motion == 0x66 || motion == 0x67)) {
                blend = 15.0f * (f32)(u32)gFrameStep;
            } else if ((cur == 0x66 || cur == 0x67) && motion == 5) {
                blend = 15.0f * (f32)(u32)gFrameStep;
            }
        } else if (t->act[0] == ZOMBIE_ACT_DOWNED) {
            if ((cur == 0x36 && motion == 0x33) || (cur == 0x37 && motion == 0x32)) {
                blend = 20.0f;
            } else {
                blend = 10.0f;
            }
        } else if (t->act[0] == ZOMBIE_ACT_RUN_SPECIAL_STEP) {
            if (t->prevAct[0] == 4 && (t->prevAct[1] == 10 || t->prevAct[1] == 11) && (cur == 0x32 || cur == 0x33)) {
                blend = 0.0f;
            } else if ((cur == 0x57 && motion == 0x58) || (cur == 0x58 && motion == 0x68)) {
                blend = 10.0f;
            }
        } else if (t->act[0] == ZOMBIE_ACT_RUN_GRAB) {
            if (cur == 0x6B && motion == 0x6F) {
                blend = 0.0f;
            }
            if (cur == 0x6F && motion == 0x70) {
                blend = 0.0f;
            }
            if (cur == 0x70 && motion == 0x6C) {
                blend = 0.0f;
            }
        }
        if (cur == 7 && motion == 5) { /* 7 straight into 5: start 5 at frame 62 */
            start = 62.0f;
        } else if (motion == 8 && t->unkC37) { /* back to the walk while it was walking: pick it up at frame 56 */
            start = 56.0f;
        }
        switch (mode) {
        case 1: /* on track 1 only */
            Enemy_StartMotionOnTrack(t, motion, 1, start, blend);
            break;
        default: /* on every track */
            Enemy_StartMotion(t, motion, start, blend);
            break;
        }
#endif
    } else { /* the same motion: let it run on */
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    }
}
#ifdef VERSION_F2
extern u8 D_0071A05A[];
#endif

#ifdef VERSION_F2
/* A hidden File 2 zombie comes into play: its hidden-step byte and its enemy set's copy go back to 0 (not hidden),
   and the other players are told: event 0x32 when flag is 0; otherwise its goal becomes the route node it stands in
   and the event is 0x1E.
   Called by Zombie_AppearAfterDelay, Zombie_AppearLaterAction, Zombie_AppearSequence and 41 others, as a hidden
   zombie appears.
   How the games differ: File 1's copy (below) clears only the zombie's own byte.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_ClearAndSendEvent(Thing *t, s32 flag) {
    FIELD(t, u8, 0xC48) = 0; /* its hidden-step byte (0xC48): 0, not hidden */
    D_0071A05A[t->set * 0x60] = 0; /* and its enemy set's copy (byte 0x2A) */
    if (flag == 0) {
        Enemy_SendChangedMessage(t, 0x32); /* (online) tell the others: event 0x32 */
    } else {
        Nav_GetNodePos(t->goalPos, (u8)flGetHierarchySI(t->pos, -1)); /* goal: the route node it stands in */
        Enemy_SendChangedMessage(t, 0x1E); /* (online) tell the others: event 0x1E, with the goal */
    }
}
#else
/* File 1's copy of the function above: a hidden zombie comes into play; its hidden-step byte goes back to 0 and the
   other players are told: event 0x32 when found is 0; otherwise its goal becomes the route node it stands in and
   the event is 0x1E.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Enemy_ClearAndSendEvent(Thing *t, s32 found) {
    t->unkC2B = 0; /* its hidden-step byte (0xC2B): 0, not hidden */
    if (found == 0) {
        Enemy_SendChangedMessage(t, 0x32); /* (online) tell the others: event 0x32 */
    } else {
        Nav_GetNodePos(t->goalPos, (u8)flGetHierarchySI(t->pos, -1)); /* goal: the route node it stands in */
        Enemy_SendChangedMessage(t, 0x1E); /* (online) tell the others: event 0x1E, with the goal */
    }
}
#endif

/* 1 when a zombie is getting up (action 4, steps 1, 3, 4, 5, 6 or 12, in that step's get-up motion) and its
   motion is past frame 90 (3 seconds at 30 a second); else 0. Zombie_ReactToHit lets a zombie that far through
   getting up be hit into a new reaction.
   Called by Zombie_ReactToHit.
   Name: worked out from what it does (it tests frame 90, near the end of the motion).
   Games: Both games.
   Versions: Japanese. */
s32 Zombie_HasFinishedActionFourMotion(Thing *t) {
    if (t->act[0] != ZOMBIE_ACT_DOWNED) {
        return 0;
    }
    /* each get-up step with its get-up motion (File 1's number, File 2's) */
    if (t->act[1] == 1 && t->motion == VER(0x37, 0x15) && !(t->motionTracks[0].frame < 90.0f)) {
        return 1;
    }
    if ((t->act[1] == 3 || t->act[1] == 12) && t->motion == VER(0x36, 0x14) && !(t->motionTracks[0].frame < 90.0f)) {
        return 1;
    }
    if (t->act[1] == 4 && t->motion == VER(0x52, 0x2E) && !(t->motionTracks[0].frame < 90.0f)) {
        return 1;
    }
    if (t->act[1] == 5 && t->motion == VER(0x38, 0x16) && !(t->motionTracks[0].frame < 90.0f)) {
        return 1;
    }
    if (t->act[1] == 6 && (t->motion == VER(0x3A, 0x17) || t->motion == VER(0x3B, 0x18)) &&
        !(t->motionTracks[0].frame < 90.0f)) {
        return 1;
    }
    return 0;
}

/* 1 when the zombie has no health left (FIELD 0x544, its health) and its enemy set says it comes back (respawn 1):
   it will fade out and come back at a respawn point (action 4, step 10 or 11) instead of lying where it fell.
   Called by Enemy_Wither, Zombie_EnterDown, Zombie_ReactByHitSide and 3 others, when a zombie falls.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Zombie_IsDeadToRespawn(Thing *t) {
    if (FIELD(t, s16, 0x544) > 0) {
        return 0;
    }
    return gEnemySets[t->set].respawn == 1;
}

/* Puts the enemy's colour back to opaque white (all four colour bytes 255), after a fade-out, as it comes back.
   Called by Zombie_AppearSequence, Zombie_AppearTimedOrSkip, Zombie_ComeInFourCycles and 4 others.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Enemy_ResetColour(Thing *t) {
    t->color[2] = 0xFF;
    t->color[1] = 0xFF;
    t->color[0] = 0xFF;
    t->color[3] = 0xFF;
}

/* Ends a zombie's move. It differs from Enemy_EndAction in two ways: it always keeps the old action first, and it
   picks the next with the after-a-move choosers (gZombieChoosersAfterMove, one row per kind). On another player's
   machine kind 6 stands at its set's place (action 1, step 24), kind 9 lies and waits (step 25), any other idles.
   Called by Enemy_WalkToGoal, Zombie_AppearTimedOrSkip, Zombie_ComeOutOfDoor and 29 others.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Enemy_SaveOldActionAndEnd(Thing *t) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (!Enemy_IsRunByThisMachine(t)) { /* another machine runs it: wait here for its news */
        if (t->unk4 == 6) {
            t->act[0] = ZOMBIE_ACT_MOVE;
            t->act[1] = 0x18; /* step 24: stand at its set's place */
        } else if (t->unk4 == 9) {
            t->act[0] = ZOMBIE_ACT_MOVE;
            t->act[1] = 0x19; /* step 25: lie and wait */
        } else {
            t->act[0] = ZOMBIE_ACT_MOVE;
            t->act[1] = 0; /* step 0: idle */
        }
        Zombie_SetWait(t);
    } else { /* this machine runs it: its kind's after-a-move choice */
        gZombieChoosersAfterMove[t->unk4](t);
    }
}

/* A zombie close to its target picks a grab or attack by how much higher or lower the target stands, and starts it
   when it notices the target within reach; returns 1 when it started one. Kind 9 only reaches (action 2, step 5).
   Others, by height: 25 to 150 units above, a swipe (step 12, within 150); level (within 25), a swipe or turn
   attack (step 9), or on plain floor 20% swipe, 20% turn attack, 60% half-turn grab (step 6); more than 25 below, a
   turn grab (step 3, within 100). On floor kind 1 it is half swipe, half turn grab. You see it lunge, grab or swipe.
   Only the machine that runs the zombie decides.
   Called by Zombie_ApproachDetourGoal, Zombie_ApproachObstacleProbe, Zombie_ChaseAroundLoop and 18 others.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Zombie_ChooseActionByTargetHeight(Thing *t) {
    Thing *target = t->target;
    s32 changed = 0;
    f32 height;
    f32 distance;
    s8 step;
    s8 roll;

    if (!Enemy_IsRunByThisMachine(t)) {
        return 0;
    }
    if (target == NULL) {
        return 0;
    }
    height = target->pos[1] - t->pos[1]; /* how much higher the target stands (game units) */
    /* Code note: the tests keep the original's form (written another way they would differ for a height that is
       not a number), so the original rebuilds exactly. */
    if (t->unk_4 == 9) { /* kind 9: only a reaching grab, at a target more than 30 units off and level with it
                            (within 25), on plain floor, that it sees within 100 units and 0x2AA8 (60 degrees) */
        if (Enemy_BothOnUnmarkedFloor(t) && !(t->targetDist <= 30.0f) && height <= 25.0f &&
            !(height < -25.0f) && Enemy_Notices(t, target, 0x2AA8, t->unkD55, 100.0f)) {
            Enemy_EnterAction(t, 2, 5); /* to Zombie_ReachGrab */
            changed = 1;
        }
        return changed;
    }
    step = -1; /* none yet */
    if (t->floorKind == 1) { /* on floor kind 1: half the time a swipe (150 units), else a turn grab (100) */
        roll = random_number(1) % 100;
        if (roll >= 50) {
            distance = 150.0f;
            step = 12;
        } else {
            distance = 100.0f;
            step = 3;
        }
    } else if (height <= 150.0f) { /* a target more than 150 above is out of reach */
        if (!(height <= 25.0f)) { /* higher (25 to 150 above): a swipe */
            distance = 150.0f;
            step = 12;
        } else if (!(height < -25.0f)) { /* level (within 25) */
            if (!Enemy_BothOnUnmarkedFloor(t)) { /* on marked floor: swipe or turn attack, half and half */
                if (random_number(1) & 1) {
                    distance = 150.0f;
                    step = 12;
                } else {
                    distance = 150.0f;
                    step = 9;
                }
            } else { /* on plain floor: swipe 20%, turn attack 20%, half-turn grab 60% */
                roll = random_number(1) % 100;
                if (roll < 20) {
                    distance = 150.0f;
                    step = 12;
                } else if (roll < 40) {
                    distance = 150.0f;
                    step = 9;
                } else {
                    distance = 150.0f;
                    step = 6;
                }
            }
        } else { /* lower (more than 25 below): a turn grab */
            step = 3;
            distance = 100.0f;
        }
    }
    /* go ahead when it notices the target within that distance, all round (0x10000: a full turn) */
    if (step >= 0 && Enemy_Notices(t, target, 0x10000, t->unkD55, distance)) {
        Enemy_EnterAction(t, 2, (u8)step);
        changed = 1;
    }
    return changed;
}

/* 1 when a File 1 zombie may go for its target: it has one, its interest in it is 4000 or more (out of 8191), it is
   neither being set up (action 0) nor already grabbing or attacking (action 2), the target is not more than 100
   units above it, the target's status has none of the bits 0x22000178, and the target's own action is not 5.
   Called by Zombie_ApproachDetourGoal, Zombie_ApproachObstacleProbe, Zombie_ChaseAroundLoop and 19 others.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Zombie_CanChaseTarget(Thing *t) {
    Target *p = t->target;

    if (p == NULL) {
        return 0;
    }
    if (t->interest[(u8)t->targetIsNpc][t->targetIndex] <= 3999) { /* interest (0 to 8191) under 4000 */
        return 0;
    }
    if (t->act[0] == 0) { /* still being set up */
        return 0;
    }
    if (t->act[0] == ZOMBIE_ACT_RUN_GRAB) { /* already grabbing or attacking */
        return 0;
    }
    if ((s32)(t->pos[1] + 100.0f) < (s32)p->pos[1]) { /* the target is more than 100 units above it */
        return 0;
    }
    /* the target's status (0x20000000: it has left the room; the other bits not known yet), or the target's own
       action is 5 */
    if ((p->status & 0x22000178) || p->act == 5) {
        return 0;
    }
    return 1;
}

/* Turns an enemy toward a point by at most `a` a frame (0x10000 is a full turn). It returns nothing: the answer of
   Enemy_TurnYawLimited (whether it now faces the point) is dropped.
   Called by AlphaHunter_Roam, Enemy45_HurryAfterTarget, Enemy45_WalkAfterTarget and 32 others.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Enemy_TurnTowardPoint(Thing *t, f32 *pos, s16 a) {
    Enemy_TurnYawLimited(&t->actor, Geom_HeadingTo(t->pos, pos) - t->rot[1], a);
}

#ifdef VERSION_F2
/* 1 when a File 2 zombie may attack its target: it has one, its interest in it (the table at 0xC00) is 4000 or more
   (out of 8191), it is neither being set up (action 0) nor already grabbing or attacking (action 2), the target is
   not more than 100 units above it, and the target's status has none of the bits 0x8DC8; else 0.
   Called by Zombie_ChooseReactStep and f2_func_00687AD0.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static s32 Zombie_CanAttackTarget(ActorF2 *a) {
    ActorF2 *target;

    target = a->target;
    if (target == NULL) {
        return 0;
    }
    /* its interest in the target (the interest table at 0xC00, 0 to 8191) is under 4000.
       Code note: the table is read by address, with IdS32, so the original rebuilds exactly. */
    if (*(s16 *)(a->targetIndex * 2 + (a->unkC42 * 0x14 + IdS32((s32)a)) + 0xC00) < 0xFA0) {
        return 0;
    }
    if (a->act[0] == 0) { /* still being set up */
        return 0;
    }
    if (a->act[0] == ZOMBIE_ACT_RUN_GRAB) { /* already grabbing or attacking */
        return 0;
    }
    if ((s32)(100.0f + a->pos[1]) < (s32)target->pos[1]) { /* the target is more than 100 units above it */
        return 0;
    }
    /* 1 when the target's status has none of the bits 0x8DC8 (not known yet).
       Code note: the answer is cut to one byte and widened again, as in the original. */
    return (s8)!((target->unkBB8 & 0x8DC8) != 0);
}

/* Returns 1 when a File 2 zombie may attack its target (Zombie_CanAttackTarget) and has started the grab or attack
   that suits where the target stands (Zombie_ChooseActionByTargetHeight); otherwise 0.
   Called by Enemy_ChaseTarget, Enemy_WalkToGoal, Zombie_ChaseAroundSlowDown and 9 others, as a zombie closes in.
   Games: File 2 only.
   Versions: Japanese. */
s32 f2_func_00687AD0(ActorF2 *a) {
    if (Zombie_CanAttackTarget(a) && Zombie_ChooseActionByTargetHeight((Thing *)a)) {
        return 1;
    }
    return 0;
}
#endif

/* Picks the message number that tells the other players' machines what a zombie just did (its next message carries
   it). Code 0, a new move (sent only from the machine that runs it): 0x28, or 0x29 when it may also pick
   computer-run characters as targets. Code 1: 0x2A. Code 3, it gets up: 0xA. Code 4, it comes back or was moved
   elsewhere: 0x1F. Code 5, it grabs: 0x2E. A kind 6 zombie uses its own numbers (0x2B, 0x2C, 0x2D, 0x21, 0x2F). A
   scripted zombie sends none (its script runs the same on every machine), nor does any other code.
   Called by Enemy_EnterAction, Enemy_Wither, Zombie_ChooseActionKind4 and 22 others.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Enemy_SetEventCode(Thing *t, s32 n) {
    u8 m;

    switch ((s8)n) {
    case 0: /* a new move: only from the machine that runs it */
        if (Enemy_IsRunByThisMachine(t) && t->scripted == 0) {
            if (t->targetChoice != 0) { /* it may also pick computer-run characters as targets */
                if (t->unk4 == 6) {
                    m = 0x2C;
                } else {
                    m = 0x29;
                }
            } else { /* players only */
                if (t->unk4 == 6) {
                    m = 0x2B;
                } else {
                    m = 0x28;
                }
            }
        } else {
            return;
        }
        break;
    case 1:
        if (t->scripted != 0) {
            return;
        }
        if (t->unk4 == 6) {
            m = 0x2D;
        } else {
            m = 0x2A;
        }
        break;
    case 3: /* it gets up */
        if (t->scripted != 0) {
            return;
        }
        m = 0xA;
        break;
    case 4: /* it comes back, or was moved elsewhere */
        if (t->scripted != 0) {
            return;
        }
        if (t->unk4 == 6) {
            m = 0x21;
        } else {
            m = 0x1F;
        }
        break;
    case 5: /* it grabs */
        if (t->scripted != 0) {
            return;
        }
        if (t->unk4 == 6) {
            m = 0x2F;
        } else {
            m = 0x2E;
        }
        break;
    default: /* 2 and any other code: nothing */
        return;
    }
    t->tellOthers = m; /* sent with its next message */
}

/* Starts a zombie motion at a chosen frame, or lets it run on if it is already playing. It blends in over a third
   of a second (10 x gFrameStep in 60ths), but cuts straight in while dropping (action 2, step 10). File 1 blends a
   sixth of a second (a plain 10) from motion 0x5B to 5 in action 5. File 2 cuts straight in at action 5 step 10,
   blends a tenth of a second (6) into motion 0x1B, and clears its turned-bone angles (func_00688410) first whenever
   it blends.
   Called by Zombie_AppearWithEffect, Zombie_ComeOutOfDoor, Zombie_DropStart and 11 others.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_SetMotionFromFrame(Thing *t, s32 motion, s8 mode, f32 start) {
    f32 blend = 10.0f * (f32)gFrameStep; /* the usual blend: a third of a second (blends are in 60ths) */
    s16 cur = t->motion;

    if (cur != motion) {
#ifdef VERSION_F2
        if (t->act[0] == ZOMBIE_ACT_RUN_GRAB) {
            if (t->act[1] == 10) {
                blend = 0.0f;
            }
        } else if (t->act[0] == ZOMBIE_ACT_WAIT_TO_APPEAR) {
            if (t->act[1] == 10) {
                blend = 0.0f;
            }
        } else if (motion == 0x1B) {
            blend = 6.0f;
        }
        if (blend != 0.0f) {
            func_00688410(t); /* clear its turned-bone angles before blending */
        }
        switch (mode) {
        case 1: /* on track 1 only */
            Enemy_StartMotionOnTrackF2(t, motion, 1, start, blend);
            break;
        default: /* on every track */
            Enemy_StartMotionLayers(t, motion, start, blend);
            break;
        }
#else
        if (t->act[0] == ZOMBIE_ACT_RUN_GRAB) {
            if (t->act[1] == 10) { /* dropping: cut straight to it */
                blend = 0.0f;
            }
        } else if (t->act[0] == ZOMBIE_ACT_RUN_SPECIAL_STEP && cur == 0x5B && motion == 5) {
            blend = 10.0f; /* a plain 10: a sixth of a second */
        }
        switch (mode) {
        case 1:
            Enemy_StartMotionOnTrack(t, motion, 1, start, blend);
            break;
        default:
            Enemy_StartMotion(t, motion, start, blend);
            break;
        }
#endif
    } else {
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    }
}

/* Starts a zombie motion with no blend (it cuts straight to it), or lets it run on if it is already playing. A walk
   started again while it was walking (unkC37 set: motion 3 in File 2, 8 in File 1) picks up at frame 56; File 1 also
   starts motion 5 at frame 62 straight after motion 7.
   Called by Zombie_AppearSequence, Zombie_AppearTimedOrSkip, Zombie_ComeInFourCycles and 29 others.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_SetMotion(Thing *t, s32 motion, s8 mode) {
    f32 start = 0.0f;
    s16 cur = t->motion;

    if (cur != motion) {
#ifdef VERSION_F2
        if (motion == 3 && t->unkC37) { /* back to the walk while it was walking: pick it up at frame 56 */
            start = 56.0f;
        }
        switch (mode) {
        case 1:
            Enemy_StartMotionOnTrackF2(t, motion, 1, start, 0.0f);
            break;
        default:
            Enemy_StartMotionLayers(t, motion, start, 0.0f);
            break;
        }
#else
        if (cur == 7 && motion == 5) { /* 7 straight into 5: start 5 at frame 62 */
            start = 62.0f;
        } else if (motion == 8 && t->unkC37) { /* back to the walk while it was walking: pick it up at frame 56 */
            start = 56.0f;
        }
        switch (mode) {
        case 1:
            Enemy_StartMotionOnTrack(t, motion, 1, start, 0.0f);
            break;
        default:
            Enemy_StartMotion(t, motion, start, 0.0f);
            break;
        }
#endif
    } else {
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    }
}

/* A File 1 zombie is hit: starts its hit reaction (action 3) at the step that suits it. Kind 6 falls (step 6,
   Zombie_StartDownMotion), kind 9 falls the other way (step 8). Any other picks by how hard the hit was: light,
   step 2 (Zombie_RecoverFromHit); harder, step 3 (Zombie_ReactByHitSide); hardest, a stagger (Zombie_PickStagger).
   It also sets its posture (1 or 2; what they change is not known yet).
   Called by Zombie_ReactToHit.
   How the games differ: File 2 uses Zombie_EnterHitReactionByKind (zombie_enemy45_f2.c) instead.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_EnterHitReaction(Thing *t) {
    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->unk4 == 6) { /* kind 6: step 6, Zombie_StartDownMotion */
        t->act[1] = 6;
        t->posture = 2;
    } else if (t->unk4 == 9) { /* kind 9: step 8, Zombie_StartDownMotionLate */
        t->act[1] = 8;
        t->posture = 1;
    } else {
        switch (t->hitStrength) {
        case 0: /* light: step 2, Zombie_RecoverFromHit */
            t->act[1] = 2;
            t->posture = 1;
            break;
        case 1: /* harder: step 3, Zombie_ReactByHitSide */
            t->act[1] = 3;
            t->posture = 1;
            break;
        case 2: /* hardest: a stagger, or back to idling */
            Zombie_PickStagger(t);
            if (t->hitWhere == 0) { /* posture by where the hit landed (what postures change is not known yet) */
                t->posture = 2;
            } else {
                t->posture = 1;
            }
            break;
        }
    }
}

/* What a zombie does after a hit reaction: when it notices its target's partner (Enemy_TakeNoticedTarget) it ends
   the action, so its kind goes for them; otherwise kind 9 lies and waits (action 1, step 25) and any other idles
   (action 1, step 0).
   Called by Zombie_Flinch, Zombie_LieForTenUpdates and Zombie_PlayFallBySide.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_ChooseAfterGetUp(Thing *t) {
    if (Enemy_TakeNoticedTarget(t, t->unkD55)) {
        Enemy_EndAction(t);
    } else if (t->unk4 == 9) {
        Enemy_EnterAction(t, 1, 0x19);
    } else {
        Enemy_EnterAction(t, 1, 0); /* to Zombie_Idle */
    }
}

/* Straightens a zombie that was tilted on a slope: its two pushes (small turns of the front and back of its body)
   move back toward 0 by 200 a frame each (0x10000 is a full turn, so about one degree), from the side the slope set.
   Called by Zombie_GetUpBlend, Zombie_GetUpBlendF2, Zombie_GetUpNoBlend and 2 others, as it gets up.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_DecayPushes(Thing *t) {
    if (t->unkD45 == 1) { /* the slope's side (unkD45): 1, the pushes are below 0 and rise; else they fall */
        t->pushA.v += 200;
        if (t->pushA.v > 0) {
            t->pushA.v = 0;
        }
        t->pushB.v += 200;
        if (t->pushB.v > 0) {
            t->pushB.v = 0;
        }
    } else {
        t->pushA.v -= 200;
        if (t->pushA.v < 0) {
            t->pushA.v = 0;
        }
        t->pushB.v -= 200;
        if (t->pushB.v < 0) {
            t->pushB.v = 0;
        }
    }
}

/* NOT USED BY FILE 2: its own is in game/enemies/zombie/zombie_enemy45_f2.c. */
/* 1 when a File 1 zombie is in the middle of a hit reaction (action 3) that a new hit should not cut short: step 2
   (recovering), 3 (staggering by side), 4 (standing up), 6 or 8 (falling to the floor); else 0.

   How the games differ: File 2 has its own, in zombie_enemy45_f2.c.

   Called by Zombie_IsNotInHitOrDownStep and Zombie_ReactToHit.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
static s32 Zombie_IsInHitStep(Thing *t) {
    if (t->act[0] != 3) {
        return 0;
    }
    if (t->act[1] == 2) {
        return 1;
    }
    if (t->act[1] == 3) {
        return 1;
    }
    if (t->act[1] == 4) {
        return 1;
    }
    if (t->act[1] == 6) {
        return 1;
    }
    return t->act[1] == 8;
}

/* NOT USED BY FILE 2: its own is in game/enemies/zombie/zombie_enemy45_f2.c. */
/* 1 when a File 1 zombie can start a new hit reaction: it is not in one of Zombie_IsInHitStep's steps, and not down
   (action 4) at step 0 (lying), 2 (lying until it gets up) or 7 to 11 (shrinking, coming back, fading out or being
   moved elsewhere); else 0.

   How the games differ: File 2 has its own, in zombie_enemy45_f2.c.

   Called by Zombie_ReactToHit.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Zombie_IsNotInHitOrDownStep(Thing *t) {
    if (Zombie_IsInHitStep(t)) {
        return 0;
    }
    if (t->act[0] == ZOMBIE_ACT_DOWNED) {
        if (t->act[1] == 0) {
            return 0;
        }
        if (t->act[1] == 2) {
            return 0;
        }
        if (t->act[1] == 7) {
            return 0;
        }
        if (t->act[1] == 8) {
            return 0;
        }
        if (t->act[1] == 9) {
            return 0;
        }
        if (t->act[1] == 10) {
            return 0;
        }
        if (t->act[1] == 11) {
            return 0;
        }
    }
    return 1;
}
