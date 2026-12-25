/* BOTH GAMES | game > enemies > zombie > zombie_state.c */
/* Zombie (type 1), both games: changing the zombie's state and motion: entering an action and step, ending an action to
   go back to idling, starting a motion (Zombie_SetMotion and its variants), turning the zombie, telling the other
   players what it did and testing whether it can chase its target. Zombie_ChooseActionByTargetHeight picks a grab by
   where the target is.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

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

/* Starts action act, step step on t (the old pair kept in unkBE8), and picks the motion change
   that suits it. */
void Zombie_SetWait();

void Zombie_PickStagger(Thing *t);
s8 Actor_AdvanceMotionTracks(Thing *t, f32 speed);   /* > 0: the motion has ended */
void Enemy_SetEventCode(Thing *t, s32 n);
void Zombie_ReadScriptCommand();
s32 Zombie_RunScriptOp(Thing *t);
s8 flGetHierarchySI(const f32 *pos, s8 group);
u8 Enemy_TurnYawLimited(Actor *t, s16 turn, s16 step);
void Enemy_StartMotionOnTrack(Thing *t, s16 motion, s8 layer, f32 start, f32 blend);

/* Enters action `act`, step `step`: keeps the old action as the previous one, clears its pieces and tells the
   other players.
   Called by Enemy_ChaseTarget, Enemy_StartAction1ByOnline, Zombie_AppearAtDoorWait and 119 others.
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
    Zombie_SetWait(t);
    if ((u8)act == 2 && ((u32)(u8)step <= 2 || (u8)step == 8)) {
        Enemy_SetEventCode(t, 5);
        return;
    }
    if (t->prevAct[0] == 4) {
        if (t->prevAct[1] == 8 || t->prevAct[1] == 10 || t->prevAct[1] == 11) {
            Enemy_SetEventCode(t, 4);
        } else {
            Enemy_SetEventCode(t, 3);
        }
    } else {
        Enemy_SetEventCode(t, 0);
    }
}

#ifdef VERSION_F2
extern void (*gZombieChoosersOnWander[])(Thing *t);
#endif
/* Starts wandering: when the zombie is not run by this console it goes to its idle step for its kind and sets its
   wait; otherwise it runs the start function of its kind.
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
            t->act[1] = 0x18;
        } else if (t->unk4 == 9) {
            t->act[0] = ZOMBIE_ACT_MOVE;
            t->act[1] = 0x19;
        } else {
            t->act[0] = ZOMBIE_ACT_MOVE;
            t->act[1] = 0;
        }
        Zombie_SetWait(t);
    } else {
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
/* Ends the current action: when the zombie is not run by this console it waits (a grab pose for kind 6, lying and
   waiting for kind 9, else idling); otherwise it runs the end function of its kind.
   Called by Enemy_ChaseTarget, Zombie_ActAtMarkDone, Zombie_ActAtMarkStart and 52 others.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Enemy_EndAction(Thing *t) {
    if (!Enemy_IsRunByThisMachine(t)) {
        t->prevAct[0] = t->act[0];
        t->prevAct[1] = t->act[1];
        t->act[2] = 0;
        t->act[3] = 0;
        if (t->unk4 == 6) {
            t->act[0] = ZOMBIE_ACT_RUN_GRAB;
            t->act[1] = 7;
        } else if (t->unk4 == 9) {
            t->act[0] = ZOMBIE_ACT_MOVE;
            t->act[1] = 0x19;
        } else {
            t->act[0] = ZOMBIE_ACT_MOVE;
            t->act[1] = 0;
        }
        Zombie_SetWait(t);
    } else {
#ifdef VERSION_F2
        gZombieChoosersAfterAction[t->unk4](t);
#else
        gZombieChoosersAfterAction[t->unk4](t);
#endif
    }
}

#ifdef VERSION_F2
/* Written this way so it rebuilds the original exactly; the game plays the same. match: static, as in the original's
   file: f2_func_00687AD0, defined after it, counts on it leaving a0 alone. */
static s32 Zombie_CanAttackTarget(ActorF2 *a);

/* Written this way so it rebuilds the original exactly; the game plays the same. match: an identity inline, for the
   operand order of one address sum. File 2 only.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static inline s32 IdS32(s32 v) {
    return v;
}

/* Picks the next action when there is a target: state 2 step 12 if Zombie_CanAttackTarget allows it and the enemy
   notices the target within 150; otherwise action 1 step 4 (Zombie_Chase) when it is well aware of the target (4000 or
   more in the table at 0xC00) and step 0 when not.
   Held in row 4 of gZombieChoosersAfterAction, which Enemy_EndAction runs.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_ChooseReactStep(ActorF2 *a) {
    ActorF2 *target;

    target = a->target;
    if (target != NULL) {
        a->unkBFC = a->act[0];
        a->unkBFD = a->act[1];
        a->act[2] = 0;
        a->act[3] = 0;
        if (Zombie_CanAttackTarget(a) && Enemy_Notices((Thing *)a, target, 0x10000, a->unkD6D, 150.0f)) {
            Enemy_EnterAction((Thing *)a, 2, 0xC);
            return;
        }
        /* Written this way so it rebuilds the original exactly; the game plays the same. match: integer sum with an
           identity inline, for the original's operand order */
        if (target != NULL && *(s16 *)(a->targetIndex * 2 + (a->unkC42 * 0x14 + IdS32((s32)a)) + 0xC00) >= 0xFA0) {
            Enemy_IsPointWithinRange(target->pos, a->pos, 150.0f); /* the original drops the answer */
            a->act[0] = ZOMBIE_ACT_MOVE;
            a->act[1] = 4;
        } else {
            a->act[0] = ZOMBIE_ACT_MOVE;
            a->act[1] = 0;
        }
        Zombie_SetWait((Thing *)a);
        Enemy_SetEventCode((Thing *)a, 0);
    }
}
#endif

/* Turns the zombie toward a heading by at most one step; returns 1 when it has reached the heading, else 0.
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

/* Kind 1 (scripted zombies): runs the next command of its script, trying again until one is accepted and counting
   the tries.
   Called by Zombie_RunScriptOp, Zombie_StartScript and Zombie_TickScriptWait.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_RunScriptCommand(Thing *t) {
    s8 done = 0;

    while (!done) {
        Zombie_ReadScriptCommand(t);
        done = Zombie_RunScriptOp(t);
        t->unkD7B++;
    }
    t->unkD78 = 0;
    gEnemySets[t->set].scriptStep = t->unkD7B;
    t->tellOthers = 0x34;
}

/* Starts a motion, blending into it over a time chosen by its action and the motions it goes between; the same
   motion just runs on. The two games number the zombie's motions differently; File 2 also calls func_00688410 first
   whenever it blends.
   Called by Enemy_HoldTarget, Enemy_SlideToSavedPos20, Zombie_ActAtMarkCycles and 210 others.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_SetMotionBlend(Thing *t, s32 motion, s8 mode) {
    f32 start;
    f32 blend = 10.0f * (f32)(u32)gFrameStep;
    s16 cur = t->motion;

    start = 0.0f;
    if (cur != motion) {
#ifdef VERSION_F2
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
        if (motion == 3 && t->unkC37) {
            start = 56.0f;
        }
        if (blend != 0.0f) {
            func_00688410(t);
        }
        switch (mode) {
        case 1:
            Enemy_StartMotionOnTrackF2(t, motion, 1, start, blend);
            break;
        default:
            Enemy_StartMotionLayers(t, motion, start, blend);
            break;
        }
#else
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
        if (cur == 7 && motion == 5) {
            start = 62.0f;
        } else if (motion == 8 && t->unkC37) {
            start = 56.0f;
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
#ifdef VERSION_F2
extern u8 D_0071A05A[];
#endif

/* Clears one flag of the zombie and tells the other players what it is doing. With flag 0 it sends event 0x32; with
   any other value it also reads the route node at its feet into its goal and sends event 0x1E. Both games do the same;
   they differ only in which field the clear touches (File 2 also clears the byte of its enemy set at D_0071A05A).
   File 1 only. */
#ifdef VERSION_F2
/* Clears the enemy's event bytes and records its state change: code 0x32 when the flag is 0, or, after setting its goal
   position from the node under it, code 0x1E.
   Called by Zombie_AppearAfterDelay, Zombie_AppearLaterAction, Zombie_AppearSequence and 41 others.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_ClearAndSendEvent(Thing *t, s32 flag) {
    FIELD(t, u8, 0xC48) = 0;
    D_0071A05A[t->set * 0x60] = 0;
    if (flag == 0) {
        Enemy_SendChangedMessage(t, 0x32);
    } else {
        Nav_GetNodePos(t->goalPos, (u8)flGetHierarchySI(t->pos, -1));
        Enemy_SendChangedMessage(t, 0x1E);
    }
}
#else
/* Clears the enemy's event byte, then sends the changed message: 0x32 if found is 0, otherwise 0x1E after
   looking up the node position of its goal.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Enemy_ClearAndSendEvent(Thing *t, s32 found) {
    t->unkC2B = 0;
    if (found == 0) {
        Enemy_SendChangedMessage(t, 0x32);
    } else {
        Nav_GetNodePos(t->goalPos, (u8)flGetHierarchySI(t->pos, -1));
        Enemy_SendChangedMessage(t, 0x1E);
    }
}
#endif

/* Tells whether the zombie is in its down action (action 4) and has played its motion past frame 90.
   Called by Zombie_ReactToHit.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Zombie_HasFinishedActionFourMotion(Thing *t) {
    if (t->act[0] != ZOMBIE_ACT_DOWNED) {
        return 0;
    }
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

/* 1 when the zombie has no health left and its enemy set's respawn byte is 1: it will fade out and come back at a
   respawn point (action 4, step 10 or 11) instead of lying where it fell.
   Called by Enemy_Wither, Zombie_EnterDown, Zombie_ReactByHitSide and 3 others.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Zombie_IsDeadToRespawn(Thing *t) {
    if (FIELD(t, s16, 0x544) > 0) {
        return 0;
    }
    return gEnemySets[t->set].respawn == 1;
}

/* Puts the enemy's colour back to opaque white (all four colour bytes 255).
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

/* Like the function above that ends an action, but keeps the zombie's old action first so it can come back to it.
   Called by Enemy_WalkToGoal, Zombie_AppearTimedOrSkip, Zombie_ComeOutOfDoor and 29 others.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Enemy_SaveOldActionAndEnd(Thing *t) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (!Enemy_IsRunByThisMachine(t)) {
        if (t->unk4 == 6) {
            t->act[0] = ZOMBIE_ACT_MOVE;
            t->act[1] = 0x18;
        } else if (t->unk4 == 9) {
            t->act[0] = ZOMBIE_ACT_MOVE;
            t->act[1] = 0x19;
        } else {
            t->act[0] = ZOMBIE_ACT_MOVE;
            t->act[1] = 0;
        }
        Zombie_SetWait(t);
    } else {
        gZombieChoosersAfterMove[t->unk4](t);
    }
}

/* The zombie starts the action that suits where its target is (higher, level or lower) when the target is in range,
   and returns 1 when it started one.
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
    height = target->pos[1] - t->pos[1];
    /* Written this way so it rebuilds the original exactly; the game plays the same. match: the comparisons keep
       their original form, as their other order changes what a not-a-number height does */
    if (t->unk_4 == 9) {
        if (Enemy_BothOnUnmarkedFloor(t) && !(t->targetDist <= 30.0f) && height <= 25.0f &&
            !(height < -25.0f) && Enemy_Notices(t, target, 0x2AA8, t->unkD55, 100.0f)) {
            Enemy_EnterAction(t, 2, 5); /* to Zombie_ReachGrab */
            changed = 1;
        }
        return changed;
    }
    step = -1;
    if (t->floorKind == 1) {
        roll = random_number(1) % 100;
        if (roll >= 50) {
            distance = 150.0f;
            step = 12;
        } else {
            distance = 100.0f;
            step = 3;
        }
    } else if (height <= 150.0f) {
        if (!(height <= 25.0f)) {
            distance = 150.0f;
            step = 12;
        } else if (!(height < -25.0f)) {
            if (!Enemy_BothOnUnmarkedFloor(t)) {
                if (random_number(1) & 1) {
                    distance = 150.0f;
                    step = 12;
                } else {
                    distance = 150.0f;
                    step = 9;
                }
            } else {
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
        } else {
            step = 3;
            distance = 100.0f;
        }
    }
    if (step >= 0 && Enemy_Notices(t, target, 0x10000, t->unkD55, distance)) {
        Enemy_EnterAction(t, 2, (u8)step);
        changed = 1;
    }
    return changed;
}

/* Tells whether the zombie can go for its target: it has been interested for long enough, it is not idle or
   attacking, the target is not more than 100 game units above it, is not in a state that rules it out and the zombie is
   not in action 5.
   Called by Zombie_ApproachDetourGoal, Zombie_ApproachObstacleProbe, Zombie_ChaseAroundLoop and 19 others.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Zombie_CanChaseTarget(Thing *t) {
    Target *p = t->target;

    if (p == NULL) {
        return 0;
    }
    if (t->interest[(u8)t->targetIsNpc][t->targetIndex] <= 3999) {
        return 0;
    }
    if (t->act[0] == 0) {
        return 0;
    }
    if (t->act[0] == ZOMBIE_ACT_RUN_GRAB) {
        return 0;
    }
    if ((s32)(t->pos[1] + 100.0f) < (s32)p->pos[1]) {
        return 0;
    }
    if ((p->status & 0x22000178) || p->act == 5) {
        return 0;
    }
    return 1;
}

/* Turns the zombie toward a point by at most one step; returns 1 when it faces it.
   Called by AlphaHunter_Roam, Enemy45_HurryAfterTarget, Enemy45_WalkAfterTarget and 32 others.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Enemy_TurnTowardPoint(Thing *t, f32 *pos, s16 a) {
    Enemy_TurnYawLimited(&t->actor, Geom_HeadingTo(t->pos, pos) - t->rot[1], a);
}

#ifdef VERSION_F2
/* Returns 1 when the actor has a target no more than a hundred units above it, without any of the flags 0x8DC8 and with
   a score (0xC00) of at least 4000, and is in neither action 0 nor 2; otherwise 0.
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
    /* Written this way so it rebuilds the original exactly; the game plays the same. match: the integer sum with an
       identity inline gives the original's operand order; the array member swaps two operands. */
    if (*(s16 *)(a->targetIndex * 2 + (a->unkC42 * 0x14 + IdS32((s32)a)) + 0xC00) < 0xFA0) {
        return 0;
    }
    if (a->act[0] == 0) {
        return 0;
    }
    if (a->act[0] == ZOMBIE_ACT_RUN_GRAB) {
        return 0;
    }
    if ((s32)(100.0f + a->pos[1]) < (s32)target->pos[1]) {
        return 0;
    }
    /* Written this way so it rebuilds the original exactly; the game plays the same. match: the answer is narrowed
       to a byte (sign-extended) before it is returned as an int; its callers test it as an int. */
    return (s8)!((target->unkBB8 & 0x8DC8) != 0);
}

/* Returns 1 when the zombie may attack its target and has started the action that suits where the target is;
   otherwise 0.
   Called by Enemy_ChaseTarget, Enemy_WalkToGoal, Zombie_ChaseAroundSlowDown and 9 others.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 f2_func_00687AD0(ActorF2 *a) {
    if (Zombie_CanAttackTarget(a) && Zombie_ChooseActionByTargetHeight((Thing *)a)) {
        return 1;
    }
    return 0;
}
#endif

/* Sets the code that tells the other players which event just happened to this zombie (0 only for ours, by kind),
   unless events are switched off.
   Called by Enemy_EnterAction, Enemy_Wither, Zombie_ChooseActionKind4 and 22 others.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Enemy_SetEventCode(Thing *t, s32 n) {
    u8 m;

    switch ((s8)n) {
    case 0:
        if (Enemy_IsRunByThisMachine(t) && t->scripted == 0) {
            if (t->targetChoice != 0) {
                if (t->unk4 == 6) {
                    m = 0x2C;
                } else {
                    m = 0x29;
                }
            } else {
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
    case 3:
        if (t->scripted != 0) {
            return;
        }
        m = 0xA;
        break;
    case 4:
        if (t->scripted != 0) {
            return;
        }
        if (t->unk4 == 6) {
            m = 0x21;
        } else {
            m = 0x1F;
        }
        break;
    case 5:
        if (t->scripted != 0) {
            return;
        }
        if (t->unk4 == 6) {
            m = 0x2F;
        } else {
            m = 0x2E;
        }
        break;
    default:
        return;
    }
    t->tellOthers = m;
}

/* Starts a motion at a chosen frame, or lets it run on if it is already playing. It blends in over 10 frames (none at
   action 2 step 10 (Zombie_Drop); File 1: 10 frames from motion 0x5B to 5; File 2: none at action 5 step 10, 6 frames
   into motion 0x1B, and it calls func_00688410 first whenever it blends).
   Called by Zombie_AppearWithEffect, Zombie_ComeOutOfDoor, Zombie_DropStart and 11 others.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_SetMotionFromFrame(Thing *t, s32 motion, s8 mode, f32 start) {
    f32 blend = 10.0f * (f32)gFrameStep;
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
            func_00688410(t);
        }
        switch (mode) {
        case 1:
            Enemy_StartMotionOnTrackF2(t, motion, 1, start, blend);
            break;
        default:
            Enemy_StartMotionLayers(t, motion, start, blend);
            break;
        }
#else
        if (t->act[0] == ZOMBIE_ACT_RUN_GRAB) {
            if (t->act[1] == 10) {
                blend = 0.0f;
            }
        } else if (t->act[0] == ZOMBIE_ACT_RUN_SPECIAL_STEP && cur == 0x5B && motion == 5) {
            blend = 10.0f;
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

/* Starts a motion without blending into it, at frame 56 for the motion after unkC37 is set (File 1 also starts
   motion 5 at frame 62 straight after motion 7).
   Called by Zombie_AppearSequence, Zombie_AppearTimedOrSkip, Zombie_ComeInFourCycles and 29 others.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_SetMotion(Thing *t, s32 motion, s8 mode) {
    f32 start = 0.0f;
    s16 cur = t->motion;

    if (cur != motion) {
#ifdef VERSION_F2
        if (motion == 3 && t->unkC37) {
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
        if (cur == 7 && motion == 5) {
            start = 62.0f;
        } else if (motion == 8 && t->unkC37) {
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

/* Starts the hit reaction (action 3) at the step that suits its kind: step 6 for kind 6, 8 for kind 9, otherwise by
   how hard it was hit.
   Called by Zombie_ReactToHit.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_EnterHitReaction(Thing *t) {
    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->unk4 == 6) {
        t->act[1] = 6;
        t->posture = 2;
    } else if (t->unk4 == 9) {
        t->act[1] = 8;
        t->posture = 1;
    } else {
        switch (t->hitStrength) {
        case 0:
            t->act[1] = 2;
            t->posture = 1;
            break;
        case 1:
            t->act[1] = 3;
            t->posture = 1;
            break;
        case 2:
            Zombie_PickStagger(t);
            if (t->hitWhere == 0) {
                t->posture = 2;
            } else {
                t->posture = 1;
            }
            break;
        }
    }
}

/* Picks what a zombie does after getting up: ends its action when the target test says so, otherwise it idles
   (lying and waiting for kind 9).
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

/* Brings both of the zombie's pushes back toward zero, 200 a frame, in the direction the slope sets.
   Called by Zombie_GetUpBlend, Zombie_GetUpBlendF2, Zombie_GetUpNoBlend and 2 others.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_DecayPushes(Thing *t) {
    if (t->unkD45 == 1) {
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
/* Tells whether the zombie is in a hit reaction step (action 3, step 2, 3, 4, 6 or 8).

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
/* Tells whether the zombie is in none of the hit reaction steps (action 3, step 2, 3, 4, 6, 8) and none of the down
   steps (action 4, step 0, 2, 7 to 11).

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
