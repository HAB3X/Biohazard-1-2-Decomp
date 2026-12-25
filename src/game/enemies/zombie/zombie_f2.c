/* FILE 2 ONLY | game > enemies > zombie > zombie_f2.c */
/* Zombie (type 1) and, up to func_005EA0C0, enemy type 45.

   Type 45 is File 2's own and not identified. Its frame is func_005E4B60 (entry 30 of D_00719220, type 45's); it
   calls the functions of its actions through D_0071CC50. t->act[0] is the action, t->act[1] its step and t->act[2] the
   piece, where in the step it is. The zombie's actions are listed at the top of zombie.c; in File 2 its
   tables start at gZombieActions.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   The "Runs every frame it is in" and "Where it sits" lines give each function's place in the enemy's tables: act[0] is
   the action, act[1] the step of that action, act[2] the piece of that step (docs/GLOSSARY.md, "action"). Steps and
   pieces are numbered from 0.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "actord.h"
#include "enemy.h"
#include "gamedecl.h"
#include "vu0.h"
#include "savedtarget.h"
#include "actor_f2.h"
#include "type_45_steps.h"
#include "game_enemies_targeting_decls.h"
#include "gamma_hunter.h"
#include "game_enemies_zombie_decls.h"
#include "enums/act_zombie.h"

extern EnemySet gEnemySets[];
extern f32 D_0071CD50[];
extern void (*gZombieMoveSteps[])(Thing *);

s8 Actor_AdvanceMotionTracks(ActorD *a, f32 speed);
void Actor_SetTrackRestartMarks(ActorD *a);
void func_005E94F0(ActorD *a, s32 x, s32 y);
s32 Enemy_PickTarget(ActorD *a, s32 range);
s16 Enemy_RandomWaitFrames(void);
s16 Enemy_RollWaitFrames(u8 row);
void Enemy45_GoIdle(ActorD *a);
void Enemy45_SetStep();
void Char_StartDoorOrPose(s32 mode, s32 x, ActorD *a);
void Enemy_UpdateChaseGoal();
void Enemy_TurnTowardPoint(ActorD *a, f32 *pos, s16 step);
void Zombie_ResetHeadLook(Actor *a);
s32 try_probe_turn_to_target(ActorD *a);
void Zombie_UpdateHeadLook(ActorD *a, s32 x);
void func_005E8EF0(ActorD *a);
s32 Enemy_TurnYawLimited(Actor *a, s16 err, s32 step);
void Vec3_Add(f32 *out, const f32 *a, const f32 *b);
s32 Enemy_SwitchTargetToAttacker();
s8 flGetHierarchySI(const f32 *pos, s8 group);
void Nav_GetNodePos(u8 *route, u8 node);
void Enemy_SendChangedMessage(ActorD *a, s32 action);
void Enemy_SetFullColour();
s32 Geom_HeadingTo(const f32 *a, const f32 *b);
void Enemy_ClearHiddenStep(ActorD *a, u8 x, u8 y);
s32 Coll_DoorLockAhead(ActorD *a, f32 *off, s16 ang, f32 *hit, f32 *normal);
void move_actor_by_rotated_offset(Actor *a, f32 range, f32 *target, f32 *offset);
void Enemy45_SetStepTimers(ActorD *a);
s32 Enemy_IsRunByThisMachine();
s32 EnemySet_FindRouteList(EnemySet *set);
void EnemySet_AdvanceRouteCursor(EnemySet *set, s32 seq);
void Enemy_PickRoutePoint(Vec3 *out, s32 node, s8 scen);
void EnemySet_MoveThroughLinkAndTell(ActorD *a, s32 x, s32 c, s16 d);
void Vec3_Sub(f32 *out, const f32 *a, const f32 *b);
void Enemy_EndAction(Thing *t);
void Enemy_StartAction1ByOnline(Thing *t);
void Enemy_EnterAction(Thing *t, s32 act,
    s32 step);
void Actor_RotateVector(Thing *t, f32 *in, f32 *out, s32 flip);

/* Action 1, moving: keeps track of the players and runs the function of its current step.
   Where it sits: row 1 of D_0071CC50.
   Steps (D_0071CC80): 0 Enemy45_Idle, 1 Enemy45_WalkRoute, 2 Enemy45_StandAndWatch, 3 Enemy45_WalkAfterTarget, 4
   Enemy45_HurryAfterTarget, 5 func_005E57A0, 6 func_005E5A30, 7 Enemy45_WalkAfterTargetBriefly, 8
   glide_actor_to_stored_point.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_Move(Thing *t) {
    Enemy_UpdatePlayerInterest(t, t->sightRange, t->sightAngle, t->unkBD0, 0x1B);
    D_0071CC80[t->act[1]](t);
}

/* Action 1, step 0: idles in motion 0 until its wait, counted in loops of the motion, runs out. When it notices a
   target it goes for it after a short wait, if the target is still there.
   Where it sits: row 1 of D_0071CC50, step 0.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_Idle(ActorD *a) {
    a->visible = 1; /* drawn */
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->timer1 = Enemy_RandomWaitFrames();
        func_005E94F0(a, 0, 0);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(a, 1.0f) == 2) {
            if (--a->timer1 <= 0) {
                Enemy45_GoIdle(a);
            }
        } else if (Enemy_PickTarget(a, 0xFA) != 0) {
            a->act[2]++; /* on to the next piece */
            a->timer0 = Enemy_RollWaitFrames(a->unkCA2);
        }
        break;
    case 2:
        if (--a->timer0 <= 0) {
            if (Enemy_PickTarget(a, 0xFA) != 0) {
                Enemy45_GoWatchTarget(a);
            } else {
                a->act[2] = 1;
            }
        }
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Action 1, the walk: walks its route at its speed until its timer runs out (then idles); once it notices a target it
   waits a random time and goes to watch it, else walks on. As the alpha hunter's AlphaHunter_Roam, but it shows
   itself and keeps to its route while it waits.
   Where it sits: row 1 of D_0071CC50, step 1.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_WalkRoute(ActorD *a) {
    s16 left;
    s16 wait;

    a->visible = 1; /* drawn */
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        func_005E94F0(a, 1, 0);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        Enemy_UpdateRouteGoal((Thing *)a, 0, a->unkBB5);
        break;
    case 1:
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left <= 0) {
            Enemy45_GoIdle(a);
        } else {
            Enemy_UpdateRouteGoal((Thing *)a, 1, a->unkBB5);
            Enemy_TurnTowardPoint(a, a->unkC60, a->unkBF6);
            if (Enemy_PickTarget(a, 0xFA) != 0) {
                a->act[2]++; /* on to the next piece */
                a->timer0 = Enemy_RollWaitFrames(a->unkCA2);
            }
        }
        Actor_AdvanceMotionTracks(a, gEnemySpeeds[a->unkBB8.byte[1]][0]); /* move the animation on by one frame */
        break;
    case 2:
        wait = a->timer0 - 1;
        a->timer0 = wait;
        if (wait <= 0) {
            if (Enemy_PickTarget(a, 0xFA) != 0) {
                Enemy45_GoWatchTarget((Thing *)a);
            } else {
                a->act[2] = 1;
            }
        }
        Enemy_UpdateRouteGoal((Thing *)a, 1, a->unkBB5);
        Enemy_TurnTowardPoint(a, a->unkC60, a->unkBF6);
        Actor_AdvanceMotionTracks(a, gEnemySpeeds[a->unkBB8.byte[1]][0]); /* move the animation on by one frame */
        break;
    }
}

/* Action 1, step 2: stands in motion 0, looking at its target, until its wait runs out; after 30 frames func_005E9800
   may end it sooner.
   Where it sits: row 1 of D_0071CC50, step 2.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_StandAndWatch(ActorD *a) {
    a->visible = 1; /* drawn */
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->timer0 = 0x1E;
        func_005E94F0(a, 0, 0);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        Zombie_UpdateHeadLook(a, 0);
        break;
    case 1:
        if (a->timer0 != 0) {
            if (--a->timer0 <= 0) {
                a->timer0 = 0;
            }
        } else if (func_005E9800(a) != 0) {
            Zombie_UpdateHeadLook(a, 0);
            return;
        }
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        Zombie_UpdateHeadLook(a, 1);
        if (--a->timer1 <= 0) {
            func_005E8EF0(a);
        }
        break;
    }
}

/* Action 1, step 3: goes after its target in motion 1, looking at it. It idles when it has no target left, turns to a
   door in its way, and starts step 4 when the target is still 300 or more away after 60 frames; after 30 frames
   func_005E9800 may end it sooner.
   Where it sits: row 1 of D_0071CC50, step 3.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_WalkAfterTarget(ActorD *a) {
    a->visible = 1; /* drawn */
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->timer0 = 0x1E;
        a->timer2 = 0x3C;
        Enemy_UpdateChaseGoal(a, 0);
        func_005E94F0(a, 1, 0);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        Zombie_ResetHeadLook(&a->actor);
        break;
    case 1:
        if (a->timer0 != 0) {
            if (--a->timer0 <= 0) {
                a->timer0 = 0;
            }
        } else if (func_005E9800(a) != 0) {
            Zombie_ResetHeadLook(&a->actor);
            return;
        }
        Enemy_UpdateChaseGoal(a, 1);
        Enemy_TurnTowardPoint(a, a->unkC60, a->unkBF8);
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        Zombie_UpdateHeadLook(a, 1);
        if (!(Enemy_PickTarget(a, 0xFA) & 0xFF)) {
            Enemy45_GoIdle(a);
            return;
        }
        if (try_probe_turn_to_target(a) == 0) {
            if (a->timer2 <= 0) {
                if (!(a->unkBEC < 300.0f)) {
                    Enemy45_SetStep(a, 1, 4);
                    return;
                }
            } else {
                a->timer2--;
            }
        }
        break;
    }
}

/* Action 1, step 4: goes after its target in motion 2, looking at it. It idles when it has no target left, turns to a
   door in its way, and starts step 3 within 100 of the target; after 30 frames func_005E9800 may end it sooner.
   Where it sits: row 1 of D_0071CC50, step 4.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_HurryAfterTarget(ActorD *a) {
    a->visible = 1; /* drawn */
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->timer0 = 0x1E;
        a->timer1 = 0x3C;
        Enemy_UpdateChaseGoal(a, 0);
        func_005E94F0(a, 2, 0);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        Zombie_ResetHeadLook(&a->actor);
        break;
    case 1:
        if (a->timer1 > 0) {
            a->timer1--;
        }
        if (a->timer0 != 0) {
            if (--a->timer0 <= 0) {
                a->timer0 = 0;
            }
        } else if (func_005E9800(a) != 0) {
            Zombie_ResetHeadLook(&a->actor);
            return;
        }
        Enemy_UpdateChaseGoal(a, 1);
        Enemy_TurnTowardPoint(a, a->unkC60, a->unkBF8);
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        Zombie_UpdateHeadLook(a, 1);
        if (!(Enemy_PickTarget(a, 0xFA) & 0xFF)) {
            Enemy45_GoIdle(a);
            return;
        }
        if (try_probe_turn_to_target(a) == 0 && a->unkBEC <= 100.0f) {
            Enemy45_SetStep(a, 1, 3);
        }
        break;
    }
}

/* Action 1, step 7: goes after its target in motion 1, looking at it, for 60 frames, and then picks what to do about
   it. It idles when it has no target left; after 30 frames func_005E9800 may end it sooner.
   Where it sits: row 1 of D_0071CC50, step 7.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_WalkAfterTargetBriefly(ActorD *a) {
    a->visible = 1; /* drawn */
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->timer0 = 0x1E;
        a->timer1 = 0x3C;
        Enemy_UpdateChaseGoal(a, 0);
        func_005E94F0(a, 1, 0);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        Zombie_ResetHeadLook(&a->actor);
        break;
    case 1:
        if (a->timer0 > 0) {
            if (--a->timer0 <= 0) {
                a->timer0 = 0;
            }
        } else if (func_005E9800(a) != 0) {
            Zombie_ResetHeadLook(&a->actor);
            return;
        }
        Enemy_UpdateChaseGoal(a, 1);
        Enemy_TurnTowardPoint(a, a->unkC60, a->unkBF8);
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        Zombie_UpdateHeadLook(a, 1);
        if (!(Enemy_PickTarget(a, 0xFA) & 0xFF)) {
            Enemy45_GoIdle(a);
            return;
        }
        if (--a->timer1 <= 0) {
            func_005E8EF0(a);
        }
        break;
    }
}

/* Action 1, step 8: slides to a saved place over 20 frames (position and heading in equal parts), in motion 1, or 2
   when it is far, then goes back to the saved action, step and timers.
   Where it sits: row 1 of D_0071CC50, step 8.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void glide_actor_to_stored_point(ActorD *a) {
    a->visible = 1; /* drawn */
    a->moveFlags = 5;
    a->unkC9E = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->unkCD4 = 20;
        a->unkCC8[0] /= a->unkCD4;
        a->unkCC8[1] /= a->unkCD4;
        a->unkCC8[2] /= a->unkCD4;
        a->unkCD8 /= a->unkCD4;
        if (a->unkCE2 != 0) {
            func_005E94F0(a, 2, 0);
            Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        } else {
            func_005E94F0(a, 1, 0);
            Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        }
        break;
    case 1:
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        Vec3_Add(a->pos, a->unkCC8, a->pos);
        a->rot[1] += a->unkCD8;
        if (--a->unkCD4 <= 0) {
            *(Vec3 *)a->pos = *(Vec3 *)((SavedTargetThing *)a)->savedPos;
            a->rot[1] = a->unkCD6;
            a->act[0] = a->unkCDA;
            a->act[1] = a->unkCDB;
            a->act[2] = a->unkCDC;
            a->act[3] = a->unkCDD;
            a->timer0 = a->unkCDE;
            a->timer1 = a->unkCE0;
        }
        break;
    }
}

/* Action 2, attacking: shows it and runs the function of its current step.
   Where it sits: row 2 of D_0071CC50.
   Steps (jtbl_0071CCB0): 0 turn_to_target_then_play_motion, 1 Enemy45_AttackFirst, 2 Zombie_PlayHalfTurn, 3
   Zombie_PlayShortMotion7, 4 Enemy45_AttackSecond, 5 func_005E6450.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void dispatch_step_5E5ED0(ActorD *a) {
    a->visible = 1; /* drawn */
    jtbl_0071CCB0[a->act[1]](a);
}

/* Action 2, step 0: attacks in motion 0xF, or 6 by its random variant (0xC), turning to its target between frames 6
   and 16; then starts action 1, step 7.
   Where it sits: row 2 of D_0071CC50, step 0.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void turn_to_target_then_play_motion(ActorD *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->timer2 = a->unkBF4 + a->rot[1];
        a->contactFlags &= 0xFE;
        if (a->timer0 != 0) {
            func_005E94F0(a, 6, 0);
        } else {
            func_005E94F0(a, 0xF, 0);
        }
        break;
    case 1:
        if (a->unk1E4 >= 6.0f) {
            if (a->unk1E4 <= 16.0f) {
                if (Enemy_TurnYawLimited(&a->actor, a->timer2 - a->rot[1], 0xA00) != 0) {
                    a->act[2]++; /* on to the next piece */
                }
            } else {
                a->act[2]++; /* on to the next piece */
            }
        }
    case 2:
        if (Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            a->contactFlags |= 1;
            Enemy45_SetStep(a, 1, 7);
        }
        break;
    }
}

#ifdef NON_MATCHING   /* 2 of 74 instructions differ: the next piece is in v1 (v0 in the original) */
/* Action 2, step 1: attacks in motion 5, turning to its target between frames 6 and 16; then starts action 1, step
   7.
   Where it sits: row 2 of D_0071CC50, step 1.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_AttackFirst(ActorD *a) {
    f32 dist;
    u8 step = a->act[2];
    s32 next;

    switch (step) {
    case 0:
        a->act[2] = step + 1;
        a->timer2 = a->unkBF4 + a->rot[1];
        a->contactFlags &= 0xFE;
        func_005E94F0(a, 5, 0);
        return;
    case 1:
        dist = a->unk1E4;
        if (!(dist < 6.0f)) {
            next = step + 1;
            if (dist <= 16.0f) {
                if (Enemy_TurnYawLimited(&a->actor, a->timer2 - a->rot[1], 0xA00) != 0) {
                    a->act[2] = a->act[2] + 1;
                }
            } else {
                a->act[2] = next;
            }
        }
    case 2:
        if (Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            a->contactFlags |= 1;
            Enemy45_SetStep(a, 1, 7);
        }
        return;
    }
}
#endif

#ifdef NON_MATCHING   /* 2 of 74 instructions differ: the next piece is in v1 (v0 in the original) */
/* Action 2, step 4: attacks in motion 8, turning to its target between frames 6 and 16; then starts action 1, step
   2.
   Where it sits: row 2 of D_0071CC50, step 4.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_AttackSecond(ActorD *a) {
    f32 dist;
    u8 step = a->act[2];
    s32 next;

    switch (step) {
    case 0:
        a->act[2] = step + 1;
        a->timer2 = a->unkBF4 + a->rot[1];
        a->contactFlags &= 0xFE;
        func_005E94F0(a, 8, 0);
        return;
    case 1:
        dist = a->unk1E4;
        if (!(dist < 6.0f)) {
            next = step + 1;
            if (dist <= 16.0f) {
                if (Enemy_TurnYawLimited(&a->actor, a->timer2 - a->rot[1], 0xA00) != 0) {
                    a->act[2] = a->act[2] + 1;
                }
            } else {
                a->act[2] = next;
            }
        }
    case 2:
        if (Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            a->contactFlags |= 1;
            Enemy45_SetStep(a, 1, 2);
        }
        return;
    }
}
#endif

/* Action 3, hurt: sets flag 0x10 of its enemy set and runs the function of its current step.
   Where it sits: row 3 of D_0071CC50.
   Steps (jtbl_0071CCC8): 0 Zombie_TurnAndRecoil, 1 Enemy45_Hurt, 2 Enemy45_HurtSecondSlot.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void dispatch_step_5E6640(ActorD *a) {
    gEnemySets[a->set].dead |= 0x10;
    jtbl_0071CCC8[a->act[1]](a);
}

/* Action 3, step 0: turns to whoever hit it and plays motion 0xA; then it dies (action 4, step 0) when it has no
   health left, goes for a target it can reach, or idles.
   Where it sits: row 3 of D_0071CC50, step 0.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_TurnAndRecoil(ActorD *a) {
    gEnemySets[a->set].dead &= 0xEF;
    a->visible = 1; /* drawn */
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        Enemy_SwitchTargetToAttacker(a, a->unkC41);
        func_005E94F0(a, 0xA, 1);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            if (a->hp <= 0) {
                Enemy45_SetStep(a, 4, 0);
            } else if (Enemy_TakeNoticedTarget(a, 0x1B) != 0) {
                func_005E8EF0(a);
            } else {
                Enemy45_GoIdle(a);
            }
        }
        break;
    }
}

/* Action 3, step 2: the same as step 1.
   Where it sits: row 3 of D_0071CC50, step 2.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_HurtSecondSlot(Thing *t) {
    Enemy45_Hurt(t);
}

/* Action 4, dying or down: runs the function of its current step.
   Where it sits: row 4 of D_0071CC50.
   Steps (jtbl_0071CCE0): 0 func_005E68C0, 1 Zombie_RunUnhittablePhase, 2 func_005E6D50, 3 func_005E7090, 4
   f2_func_005E7280, 5 Enemy45_StayDownHidden.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void dispatch_step_5E68A0(ActorD *a) {
    jtbl_0071CCE0[a->act[1]](a);
}

/* Action 4, step 1, piece 4: plays its motion until its wait runs out, then starts step 4 when its enemy set's
   respawn byte is 1 (it comes back), else step 5.
   Where it sits: row 4 of D_0071CC50, step 1 (Zombie_RunUnhittablePhase), piece 4.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_DownedWait(ActorD *a) {
    Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
    if (--a->timer1 <= 0) {
        if (gEnemySets[a->set].respawn == 1) {
            Enemy45_SetStep(a, 4, 4);
        } else {
            Enemy45_SetStep(a, 4, 5);
        }
    }
}

/* Action 4, step 5: stays hidden.
   Where it sits: row 4 of D_0071CC50, step 5.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_StayDownHidden(ActorF2 *a) {
    a->visible = 0; /* not drawn */
}

/* Action 5, steps 0 and 1: stays hidden and out of play.
   Where it sits: row 5 of D_0071CC50, steps 0 and 1.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_StayHidden(ActorF2 *a) {
    a->visible = 0; /* not drawn */
    a->moveFlags = 0x1F;
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->noFloor = 1; /* it is not put on the floor */
    a->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    a->enemyFlags |= 8;
}

/* Action 5, step 2: hidden in motion 0, having taken its enemy set's byte 0x43 as the door to come out of (byte
   0x24), until the set may start (byte 0x2E); then it waits that set's seconds (byte 0x41) and starts action 7, step
   2.
   Where it sits: row 5 of D_0071CC50, step 2.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_WaitToComeOutOfDoor(ActorD *a) {
    u8 slot;

    a->moveFlags = 5;
    a->unkBBC.byte[1] = 1;
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->unkCB0 |= 0x209;
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->unkBB8.byte[3] = 0;
        a->visible = 0; /* not drawn */
        slot = a->set;
        gEnemySets[slot].unk23[1] = gEnemySets[slot].unk43[0];
        func_005E94F0(a, 0, 0);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    case 1:
        if (gEnemySets[a->set].released != 0) {
            a->act[2]++; /* on to the next piece */
            slot = a->set;
            a->timer1 = (s16)gEnemySets[slot].startDelay * 0x1E;
            Enemy_ClearHiddenStep(a, 1, slot);
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        if (--a->timer1 <= 0) {
            a->act[0] = ZOMBIE_ACT_USE_DOOR;
            a->act[1] = 2;
            a->act[2] = 0;
            a->act[3] = 0;
        }
        break;
    }
}

/* Action 5, step 3: hidden until its enemy set may start (byte 0x2E) and that set's seconds (byte 0x41) are over;
   then it shows itself in motion 0xD, setting byte 0x54F from frame 400, and idles when that ends.
   Where it sits: row 5 of D_0071CC50, step 3.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_WaitThenAppearB(ActorD *a) {
    u8 slot;

    a->moveFlags = 5;
    a->unkBBC.byte[1] = 1;
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->unkCB0 |= 0x209;
    switch (a->act[2]) {
    case 0:
        a->visible = 0; /* not drawn */
        a->unk54F = 0;
        if (gEnemySets[a->set].released != 0) {
            a->act[2]++; /* on to the next piece */
            slot = a->set;
            a->timer1 = (s16)gEnemySets[slot].startDelay * 0x1E;
            Enemy_ClearHiddenStep(a, 1, slot);
        }
        break;
    case 1:
        if (--a->timer1 <= 0) {
            a->act[2]++; /* on to the next piece */
            a->visible = 1; /* drawn */
            a->timer0 = 0;
            func_005E94F0(a, 0xD, 0);
            break;
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            Enemy45_SetStep(a, 1, 0);
            break;
        }
        if (!(a->unk1E4 < 400.0f)) {
            a->unk54F = 1;
        }
        break;
    }
}

/* Action 7, at a door: runs the function of its current step.
   Where it sits: row 7 of D_0071CC50.
   Steps (jtbl_0071CD10): 0 dispatch_step_5E77B0, 1 func_005E8020, 2 func_005E8310, 3 Enemy45_ComeOutOfDoor.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void dispatch_step_5E7790(ActorD *a) {
    jtbl_0071CD10[a->act[1]](a);
}

/* Action 7, step 0: runs the function of its current piece.
   Where it sits: row 7 of D_0071CC50, step 0.
   Pieces: the 13 in jtbl_0071CE20 (type_45_steps_f2.c, numbered there).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void dispatch_step_5E77B0(ActorD *a) {
    jtbl_0071CE20[a->act[2]](a);
}

/* Piece 0 of action 4 step 1 and of action 7 step 0: shows it and starts motion 1.
   Where it sits: row 4 of D_0071CC50, step 1 (Zombie_RunUnhittablePhase), piece 0; row 7 of D_0071CC50, step 0
   (dispatch_step_5E77B0), piece 0.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void advance_substep_and_start_tracks(ActorD *a) {
    a->act[2]++; /* on to the next piece */
    a->visible = 1; /* drawn */
    a->unkC9E = 1;
    func_005E94F0(a, 1, 0);
    Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
}

/* Piece 0xC of action 4 step 1 and of action 7 step 0: walks to the standing place for the door (0xABC), and goes on
   to piece 9 when its motion ends.
   Where it sits: row 4 of D_0071CC50, step 1 (Zombie_RunUnhittablePhase), piece 12; row 7 of D_0071CC50, step 0
   (dispatch_step_5E77B0), piece 12.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_WalkToDoor(ActorD *a) {
    a->moveFlags = 5;
    a->unkC9E = 1;
    a->unkCB0 |= 0x201;
    if (Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
        a->act[2] = 9;
    }
    move_actor_by_rotated_offset(&a->actor, 5.0f, a->standPos, D_0071CD50);
}

/* Action 7, step 3: comes out of a door (its enemy set's byte 0x24): stands where the door puts it and walks in
   motion 1 for 40 frames, then idles.
   Where it sits: row 7 of D_0071CC50, step 3.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_ComeOutOfDoor(ActorD *a) {
    a->moveFlags = 0xF;
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->unkCB0 |= 0x200;
    a->unkBBC.byte[1] = 0;
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->visible = 1; /* drawn */
        Char_StartDoorOrPose(
            2, (gEnemySets[a->set].unk23[1] - 0x10) & 0xFF, a);
        a->rot[1] = a->standHeading;
        *(Vec3 *)a->pos = *(Vec3 *)a->standPos;
        a->timer1 = 0x28;
        func_005E94F0(a, 1, 0);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    case 1:
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        if (--a->timer1 <= 0) {
            Enemy45_SetStep(a, 1, 0);
        }
        break;
    }
}

/* Action 10, coming back into the room: runs the function of its current step.
   Where it sits: row 10 of D_0071CC50.
   Steps (jtbl_0071CD20): 0 Zombie_ReturnThroughDoor, 1 Enemy45_ReturnWalking, 2 Zombie_AppearAndRoute.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void dispatch_step_5E8AB0(ActorD *a) {
    jtbl_0071CD20[a->act[1]](a);
}

/* Action 10, step 0: hidden in motion 0, takes its enemy set's byte 0x43 as the door to come out of (byte 0x24),
   heads its route for the nearest node, tells the others and starts action 7, step 2.
   Where it sits: row 10 of D_0071CC50, step 0.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_ReturnThroughDoor(ActorD *a) {
    a->moveFlags = 5;
    a->unkBBC.byte[1] = 1;
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->unkCB0 |= 0x209;
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->unkBB8.byte[3] = 0;
        a->visible = 0; /* not drawn */
        gEnemySets[a->set].unk23[1] = gEnemySets[a->set].unk43[0];
        func_005E94F0(a, 0, 0);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        a->unkC48 = 0;
        Nav_GetNodePos((u8 *)a->unkC60, flGetHierarchySI(a->pos, -1));
        Enemy_SendChangedMessage(a, 0x1E);
        Enemy_SetFullColour(a);
        a->act[0] = ZOMBIE_ACT_USE_DOOR;
        a->act[1] = 2;
        a->act[2] = 0;
        a->act[3] = 0;
        break;
    }
}

/* Idles: keeps the old action and step and starts action 1 at random step 0 or 1, or sometimes 5 with byte 0xBB2 set.
   One that is not ours to run always takes step 0.
   Called by Enemy45_HurryAfterTarget, Enemy45_Hurt, Enemy45_Idle and 7 others.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_GoIdle(ActorD *a) {
    a->unkBFC = a->act[0];
    a->unkBFD = a->act[1];
    a->act[2] = 0;
    a->act[3] = 0;
    if (Enemy_IsRunByThisMachine() == 0) {
        a->act[0] = ZOMBIE_ACT_MOVE;
        a->act[1] = 0;
        Enemy45_SetStepTimers(a);
        return;
    }
    if (a->unkBB2 != 0 && !(random_number(1) & 3)) {
        a->unkBB8.byte[0] = 5;
    } else if (random_number(1) & 3) {
        a->unkBB8.byte[0] = 1;
    } else {
        a->unkBB8.byte[0] = 0;
    }
    a->act[0] = ZOMBIE_ACT_MOVE;
    a->act[1] = a->unkBB8.byte[0];
    Enemy45_SetStepTimers(a);
    a->unkC54 = 1;
}

/* Sets how long the step it is starting waits: at random 60 to 150 frames for action 1 step 1 and 30 or 60 for step
   2; step 6 takes the heading to turn to (0x9A), and action 2 step 0 a random variant, 0 or 1.
   Called by Enemy45_GoIdle, Enemy45_GoWatchTarget and Enemy45_SetStep.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_SetStepTimers(ActorD *a) {
    a->timer1 = 0;
    a->timer0 = 0;
    switch (a->act[0]) {
    case ZOMBIE_ACT_MOVE:
        switch (a->act[1]) {
        case 1:
            a->timer1 = (random_number(1) & 3) * 0x1E + 0x3C;
            break;
        case 2:
            a->timer1 = (random_number(1) & 1) * 0x1E + 0x1E;
            break;
        case 6:
            a->timer0 = a->unk9A;
            break;
        }
        break;
    case ZOMBIE_ACT_RUN_GRAB:
        switch (a->act[1]) {
        case 0:
            a->timer0 = random_number(1) & 1;
            break;
        }
        break;
    case 3:
    case ZOMBIE_ACT_DOWNED:
    case ZOMBIE_ACT_WAIT_TO_APPEAR:
        break;
    }
}

/* Starts action 3 after a hit: step 0 for a hit of kind 0 (byte 0x140), step 1 for kinds 1 and 2. Always returns
   0.
   Called only from code still in assembly.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Enemy45_StartHurt(Thing *t) {
    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    switch (t->hitStrength) {
    case 0:
        t->act[1] = 0;
        break;
    case 1:
    case 2:
        t->act[1] = 1;
        break;
    }
    return 0;
}

/* Sends it through door x into another room: moves its set on along its route, takes the point of route node `node`
   there, stores where it comes out, with one of eight offsets at random, and starts action 5, step 1 (hidden).
   Called by Enemy45_LeaveByDoor.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_MoveThroughDoor(ActorD *a, s8 node, s32 x) {
    Vec3 pos;
    s32 seq;

    seq = EnemySet_FindRouteList(&gEnemySets[a->set]);
    if (seq != 0) {
        EnemySet_AdvanceRouteCursor(&gEnemySets[a->set], seq);
    }
    Enemy_PickRoutePoint(&pos, node, a->room);
    EnemySet_MoveThroughLinkAndTell(a, x, 0x23, random_number(1) & 7);
    Enemy45_SetStep(a, 5, 1);
}

#ifdef NON_MATCHING   /* 18 instructions against 19, 16 differ: the original sets the result before it tests the step */
/* Whether it is in action 3, step 0, after a hit of any kind but 0 (byte 0x140).
   Called only from code still in assembly.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Enemy45_IsStrongerHit(ActorD *a) {
    if (a->act[0] == 3) {
        if (a->act[1] == 1) {
            return 0;
        }
        if (a->act[1] == 0) {
            return a->hitStrength > 0;
        }
    }
    return 0;
}
#endif

/* 1 when the zombie has no health left and its enemy set's respawn byte is 1: it will fade out and come back at a
   respawn point instead of lying where it fell.
   Called only from code still in assembly.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Zombie_IsDeadToRespawnF2(ActorF2 *a) {
    if (a->hp > 0) {
        return 0;
    }
    return gEnemySets[a->set].respawn == 1;
}

/* When the saved action is 1, at step 0 to 5, works out the way and the turn to the saved place, and whether it is
   more than 200 away. Returns 1 when it is more than 100 and less than 500 away.
   Held in row 45 of gEnemyPoseChecks, which Enemy_CanSlideToSavedPose runs.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Zombie_CanApproachSavedSpot(ActorD *a) {
    f32 dist;
    s32 ret = 0;

    if (a->unkCDA == 1) {
        switch (a->unkCDB) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                    Vec3_Sub(a->unkCC8, (f32 *)&a->unkCBC, a->pos);
                    dist = flvecCalcLength(a->unkCC8);
                    a->unkCD8 = a->unkCD6 - a->rot[1];
                    if (!(dist < 500.0f)) {
                        return 0;
                    }
                    if (dist <= 100.0f) {
                        return 0;
                    }
                    if (dist <= 200.0f) {
                        a->unkCE2 = 0;
                    } else {
                        a->unkCE2 = 1;
                    }
                    ret = 1;
                    break;
                }
    }
    return ret;
}

/* Starts action 1, step 8: sliding to the saved place.
   Held in row 45 of gEnemySlideStarts, which Enemy_StartSlideToSavedPose runs.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_StartSlideToSavedPlace(ActorF2 *a) {
    a->act[0] = ZOMBIE_ACT_MOVE;
    a->act[1] = 8;
    a->act[2] = 0;
}

/* With track set, keeps its head turned to its target while that is within 2000 and less than 0x6000 to either side;
   otherwise turns it back to the front.
   Called by Enemy45_HurryAfterTarget, Enemy45_StandAndWatch, Enemy45_WalkAfterTarget and
   Enemy45_WalkAfterTargetBriefly.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_UpdateHeadLook(ActorD *a, s32 track) {
    s16 v[3];
    ActorD *target = a->target;
    s32 ok;

    if (track != 0) {
        if (target == NULL || !(a->unkBEC < 2000.0f) || !(a->unkBF4 < 0x6000) || !(a->unkBF4 >= -0x5FFF)) {
            a->unkD40 = 0;
            ok = 0;
        } else {
            ok = 1;
        }
    } else {
        ok = 0;
    }
    if (ok != 0) {
        a->unkD52 = 0x1200;
        a->unkD4C = 0x1200;
        a->unkD54 = a->unkBF4;
        a->unkD56 = 0;
    } else {
        a->unkD52 = 0x1200;
        a->unkD4C = 0x1200;
        a->unkD54 = 0;
        a->unkD56 = 0;
        a->unkD40 = 0;
    }
    if (a->unkD40 == 0) {
        a->unkD44 = 8;
        a->unkD40 = 1;
    }
    v[0] = a->unkD52;
    v[1] = a->unkD54;
    v[2] = a->unkD56;
    func_005E9D30(a, v);
}

/* When its target has status 0x800 and is within 150, looks for a door between them; one in state 2 makes it turn to
   the door (action 1, step 6, its heading in 0x9A). Returns 1 then.
   Called by Enemy45_HurryAfterTarget and Enemy45_WalkAfterTarget.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 try_probe_turn_to_target(ActorD *a) {
    f32 hit[3];
    f32 normal[3];
    f32 probe[3];
    ActorD *t = a->target;
    Vec3 origin = {0.0f, 0.0f, 0.0f};

    if (t != NULL) {
        if ((t->unkBB8.word & 0x800) && a->unkBEC <= 150.0f) {
            probe[0] = 0.0f;
            probe[1] = 110.0f;
            probe[2] = 120.0f;
            if (Coll_DoorLockAhead(a, probe, Geom_HeadingTo(a->pos, t->pos),
                                                                              hit, normal) == 2) {
                a->unk9A = Geom_HeadingTo(normal, (f32 *)&origin);
                Enemy45_SetStep(a, 1, 6);
                return 1;
            }
        }
    }
    return 0;
}

/* Clears the countdown at 0xD58.
   Called only from code still in assembly.
   Games: File 2 only.
   Versions: Japanese. */
void func_005EA0B0(ActorF2 *a) {
    *(s16 *)&a->unkD54[1] = 0;
}

/* Counts the countdown at 0xD58 down to 0.
   Called only from code still in assembly.
   Games: File 2 only.
   Versions: Japanese. */
void func_005EA0C0(Thing *t) {
    /* Written this way so it rebuilds the original exactly; the game plays the same. match: the first read goes
       through an integer address so the store does not share its base register. */
    s16 n = *(s16 *)((s32)t + 0xD58);

    if (n > 0) {
        FIELD(t, s16, 0xD58) = n - 1;
    }
}

/* Action 1 of kind 7: runs the function of its current step and sets byte 0xBA5.
   Runs every frame it is in action 1.
   Steps: the 38 in gZombieMoveSteps (step_tables_f2.c, numbered there).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_MoveKind7(Thing *t) {
    gZombieMoveSteps[t->act[1]](t);
    t->noFloor = 1; /* it is not put on the floor */
}

/* Action 1, step 7: does nothing in File 2.
   Runs every frame it is in action 1 (Zombie_Move), step 7.
   Games: File 2 only.
   Versions: Japanese. */
void func_006762D0(void) {
}

/* Action 1, step 8: does nothing in File 2.
   Runs every frame it is in action 1 (Zombie_Move), step 8.
   Games: File 2 only.
   Versions: Japanese. */
void func_006762E0(void) {
}

/* Action 1, step 10: runs the function of its current piece.
   Runs every frame it is in action 1 (Zombie_Move), step 10.
   Pieces (gZombiePatrolPieces): 0 Zombie_PatrolStart, 1 Zombie_PatrolSetOff, 2 Zombie_PatrolLoop, 3
   Zombie_PatrolFinish.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_Patrol(Thing *t) {
    gZombiePatrolPieces[t->act[2]](t);
}

/* Action 1, step 15: does nothing in File 2.
   Runs every frame it is in action 1 (Zombie_Move), step 15.
   Games: File 2 only.
   Versions: Japanese. */
void func_00677170(void) {
}

/* Action 1, step 16: does nothing in File 2.
   Runs every frame it is in action 1 (Zombie_Move), step 16.
   Games: File 2 only.
   Versions: Japanese. */
void func_00677180(void) {
}

/* Action 1, step 19: runs the function of its current piece.
   Runs every frame it is in action 1 (Zombie_Move), step 19.
   Pieces (gZombieChaseNearHomePieces): 0 Zombie_ChaseDirectStart, 1 Zombie_ChaseDirectLoop, 2 Zombie_ChaseInHomeCircle.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_ChaseNearHome(Thing *t) {
    gZombieChaseNearHomePieces[t->act[2]](t);
}

/* Action 2, step 1: holds its target: runs the function of its current piece, or picks another action when the
   target leaves motion 0xB0, being held, during pieces 2 to 5.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 1.
   Pieces (gZombieSecondGrabPieces): 0 Zombie_SecondGrabStart, 1 Zombie_SecondGrabConnect, 2 Zombie_SecondGrabPullIn, 3
   Zombie_SecondGrabHold, 4 Zombie_NextPhaseMotion29, 5 Zombie_SecondGrabHoldB, 6 Zombie_SecondGrabRelease, 7
   Zombie_StayBesideTargetB.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_SecondGrab(Thing *t) {
    DrawObjFull *target = t->target;

    t->moveFlags = 0x2C;
    t->enemyFlags |= 0x2000;
    if (target->motionKind != 0xB0 && t->act[2] > 1 && t->act[2] < 6) {
        Enemy_StartAction1ByOnline(t);
        t->enemyFlags &= ~0x2000;
    } else {
        gZombieSecondGrabPieces[t->act[2]](t);
    }
}

/* Shows contact effect 0 ten units in front of the bone others look at (0x15, or 0xE for the second form), facing
   back at the zombie.
   Called by Zombie_FadeOutAfterMotions, Zombie_GrabABite, Zombie_GrabBBite and 3 others.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_ShowBiteEffect(Thing *t) {
    f32 pos[3];
    f32 rotated[3];
    f32 fwd[3];
    s16 euler[3];
    Mat44 m;
    s32 flip;
    u8 node;
    s16 yaw;

    flip = t->unkB9B & 1;
    node = flip != 0 ? 0xE : 0x15;
    m = **(Mat44 **)((node << 2) + (s32)(u8 *)t->model + 0x820);
    pos[0] = m.m[3][0];
    pos[1] = m.m[3][1];
    pos[2] = m.m[3][2];
    fwd[2] = 10.0f;
    fwd[0] = 0.0f;
    fwd[1] = 0.0f;
    Actor_RotateVector(t, fwd, rotated, flip);
    pos[0] += rotated[0];
    pos[1] += rotated[1];
    pos[2] += rotated[2];
    euler[0] = 0;
    yaw = t->rot[1] - 0x8000;
    euler[2] = 0;
    euler[1] = yaw;
    Effect_StartContactEffect0(pos, euler);
}

/* Action 2, step 2: runs the function of its current piece, or starts action 1 step 28 (Zombie_LieAfterGrab) when the
   target leaves motion 0xB0, being held, during pieces 2 to 4.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 2.
   Pieces (gZombieThirdGrabPieces): 0 Zombie_ThirdGrabStart, 1 Zombie_ThirdGrabConnect, 2 Zombie_NextPhaseMotion25, 3
   Zombie_WaitWhileHolding, 4 Zombie_ThirdGrabRelease, 5 Zombie_ThirdGrabRelease.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_ThirdGrab(Thing *t) {
    DrawObjFull *target = t->target;

    t->moveFlags = 0x2C;
    t->enemyFlags |= 0x2000;
    if (target->motionKind != 0xB0 && t->act[2] > 1 && t->act[2] < 5) {
        Enemy_EnterAction(t, 1, 0x1C);
        t->enemyFlags &= ~0x2000;
    } else {
        gZombieThirdGrabPieces[t->act[2]](t);
    }
}

/* Action 2, step 4: does nothing in File 2.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 4.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_NoLungeStep(void) {
}

/* Action 2, step 7: sets its flags to 13, clears flag 0x2000 and runs the function of its current piece.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 7.
   Pieces (jtbl_00726B58): 0 Zombie_HopToSetPlaceStart, 1 Zombie_HopToSetPlaceLoop, 2 Zombie_HoldSetOffsetF2.
   Games: File 2 only.
   Versions: Japanese. */
void func_0067B130(Thing *t) {
    t->moveFlags = 0xD;
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    t->enemyFlags &= ~0x2000;
    jtbl_00726B58[t->act[2]](t);
}

/* Action 2, step 9: runs the function of its current piece.
   Runs every frame it is in action 2 (Zombie_RunGrab), step 9.
   Pieces (gZombieTurnAttackPieces): 0 Zombie_TurnAttackStart, 1 Zombie_TurnAttackHalfTurn, 2 Zombie_TurnAttackSettle, 3
   Zombie_TurnAttackFace, 4 Zombie_TurnAttackEnd.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_TurnAttack(Thing *t) {
    gZombieTurnAttackPieces[t->act[2]](t);
}

/* Action 4, down or getting up: runs the function of its current step.
   Runs every frame it is in action 4.
   Steps: the 13 in gZombieDownSteps (substeps_f2.c, numbered there).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_Downed(Thing *t) {
    gZombieDownSteps[t->act[1]](t);
}

/* For steps File 2 does not use: picks what to do next.
   Runs every frame it is in action 5 (Zombie_WaitToAppear), steps 31, 42, 43, 44, 45, 46, 47, 48 and 49.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_EndActionStep(Thing *t) {
    Enemy_EndAction(t);
}

/* Action 5, step 15: does nothing in File 2.
   Runs every frame it is in action 5 (Zombie_WaitToAppear), step 15.
   Games: File 2 only.
   Versions: Japanese. */
void func_0067FE80(void) {
}

/* Action 5, step 16: does nothing in File 2.
   Runs every frame it is in action 5 (Zombie_WaitToAppear), step 16.
   Games: File 2 only.
   Versions: Japanese. */
void func_0067FE90(void) {
}

/* Action 7, step 1: sets its flags to 8 and runs the function of its current piece.
   Runs every frame it is in action 7 (Zombie_UseDoor), step 1.
   Pieces (gZombieOpenDoorPieces): 0 Zombie_OpenDoorStart, 1 Zombie_TurnToDoorFacing, 2 Zombie_OpenDoorWait, 3
   Zombie_OpenDoorLeave.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_OpenDoor(Thing *t) {
    t->moveFlags = 8;
    gZombieOpenDoorPieces[t->act[2]](t);
}

/* Action 7, step 4: takes it out of play (flags, byte 0x32 at 0xFF) and runs the function of its current piece.
   Runs every frame it is in action 7 (Zombie_UseDoor), step 4.
   Pieces: the 13 in gZombieComeInByDoorPieces (substeps_f2.c, numbered there).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_ComeInByDoor(Thing *t) {
    t->moveFlags = 0xF;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    gZombieComeInByDoorPieces[t->act[2]](t);
}

/* Action 7, step 5: takes it out of play (flags, byte 0x32 at 0xFF) and runs the function of its current piece.
   Runs every frame it is in action 7 (Zombie_UseDoor), step 5.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_WalkOutOfDoor(Thing *t) {
    t->moveFlags = 0xF;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    jtbl_249DE8[t->act[2]](t);
}

/* Action 10, coming back into the room: runs the function of its current step.
   Runs every frame it is in action 10.
   Steps (gZombieReenterSteps): 0 Zombie_ReturnToRoomStart, 1 Zombie_EntranceWait, 2 Zombie_EntranceGetUp, 3
   Zombie_ReturnWalking, 4 Zombie_ReturnSlowWalk.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_ReturnToRoom(Thing *t) {
    gZombieReenterSteps[t->act[1]](t);
}
