/* FILE 2 ONLY | game > enemies > zombie > zombie_thrown_off_f2.c */
/* Zombie (type 1).

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   The "Runs every frame it is in" and "Where it sits" lines give each function's place in the enemy's tables: act[0] is
   the action, act[1] the step of that action, act[2] the piece of that step (docs/GLOSSARY.md, "action"). Steps and
   pieces are numbered from 0.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "actor_f2.h"
#include "object.h"
#include "gamedecl.h"
#include "options.h"
#include "enemy.h"
#include "item.h"
#include "vu0.h"
#include "actor_step.h"
#include "game_enemies_zombie_decls.h"
#include "enemy_update.h"
#include "hit_shapes_decls.h"
#include "room_model_turn.h"
#include "thanatos.h"
#include "enums/scenario.h"

extern EnemySet gEnemySets[];
extern u8 gFrameStep;
s32 Actor_AdvanceMotionTracks(ActorF2 *a, f32 speed);
void Actor_SetTrackRestartMarks(ActorF2 *a);
void Enemy_EndAction(ActorF2 *a);
void Enemy_EnterAction(ActorF2 *a, s32 act,
    s32 step);
void Zombie_SetMotionBlend();
void Zombie_SetMotionFromFrame(ActorF2 *a, s32 motion, s8 mode, f32 frame);
void Zombie_ShowBiteEffect(ActorF2 *a);
void Actor_StartFollowEffect(ActorF2 *a, s32 n);
void Enemy_ClearAndSendEvent(ActorF2 *a, s32 found);
void Zombie_SetMotion();
void Enemy_SaveOldActionAndEnd(ActorF2 *a);
s32 Zombie_IsDeadToRespawnB(ActorF2 *a);

/* Tells whether event flag id is set in the global event-flag table (a bit array of 32 flags per word).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static inline s32 EvFlagIsSet(s32 id) {
    u8 b = id;
    u32 word = gWorldState.flagBanks[6][b >> 5];
    return (word & (1 << (b & 0x1F))) != 0;
}
extern u8 D_007267C8[];
void func_00615DB0(ActorF2 *a, f32 x, f32 *pos, void *table);
void Zombie_PickStagger();
void Zone_Trigger(f32 radius, f32 *pos, ActorF2 *o, s32 kind);

/* Action handler for a hit reaction: step 0 starts motion 0x2C (when the timer at 0xE is set) or 0x21; step 1 runs the
   animation and, when it ends, enters action 4 step 1 (health left), 0xA (Zombie_IsDeadToRespawnB true) or 0; when the
   motion reaches the frame in 0x10 the actor loses 500 health, down to 1, and the effect starts.
   Runs every frame it is in action 3 (Zombie_MarkSetAndRunStep), step 5.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_ThrownOff(ActorF2 *a) {
    s16 value;

    a->moveFlags = 0xC;
    a->enemyFlags |= 0x2000;
    if (a->hp <= 0) {
        a->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
        a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    }
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        if (a->timer1 != 0) {
            Zombie_SetMotionBlend(a, 0x2C, 0);
        } else {
            Zombie_SetMotionBlend(a, 0x21, 0);
        }
        break;
    case 1:
        a->moveFlags &= 0xFFDF;
        if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            a->enemyFlags &= ~0x2000;
            if (a->hp > 0) {
                Enemy_EnterAction(a, 4, 1); /* to Zombie_GetUpPoseA */
            } else if (Zombie_IsDeadToRespawnB(a) != 0) {
                Enemy_EnterAction(a, 4, 0xA);
            } else {
                Enemy_EnterAction(a, 4, 0); /* to Zombie_LieDowned */
            }
        } else if (a->timer2 != 0 && !(a->motionTracks < (f32)a->timer2)) {
            a->timer2 = 0;
            value = a->hp;
            if (value > 0) {
                a->hp = value - 0x1F4;
                if (a->hp <= 0) {
                    a->hp = 1;
                }
            }
            Zombie_ShowBiteEffect(a);
        }
        break;
    }
}

/* Action handler: step 0 starts motion 0x18, step 1 waits for the flag of the actor's enemy set and takes its delay
   from the set, step 2 counts the delay down, and step 3 waits for the animation, turns the actor half a circle, starts
   motion 0 and saves its prior state.
   Runs every frame it is in action 5 (Zombie_WaitToAppear), step 8.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_WaitThenTurnAround(ActorF2 *a) {
    s16 delay;

    a->moveFlags = 5;
    a->noFloor = 1; /* it is not put on the floor */
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->enemyFlags |= 0x209;
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        ((ActorAltF2 *)a)->unkBBB = 4;
        Zombie_SetMotionBlend(a, 0x18, 0);
        break;
    case 1:
        Actor_AdvanceMotionTracks(a, 0.0f); /* speed 0: hold the animation on its frame */
        if (gEnemySets[a->set].released != 0) {
            a->act[2]++; /* on to the next piece */
            delay = gEnemySets[a->set].startDelay;
            a->timer1 = delay * 0x3C / gFrameStep;
            Enemy_ClearAndSendEvent(a, 0);
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(a, 0.0f); /* speed 0: hold the animation on its frame */
        if (--a->timer1 <= 0) {
            a->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
        if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            a->act[2]++; /* on to the next piece */
            a->rot[1] += -0x8000;
            Zombie_SetMotion(a, 0, 0);
            Enemy_SaveOldActionAndEnd(a);
        }
        break;
    }
}

/* Action handler: step 0 hides the actor and starts motion 0x2F at a random frame below 70; step 1 waits for the flag
   of the actor's enemy set, then shows the actor, starts the attached effect and takes its delay from the set; step 2
   counts the delay down and enters action 4 step 4 (Zombie_GetUpPoseB).
   Runs every frame it is in action 5 (Zombie_WaitToAppear), step 9.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_AppearWithEffect(ActorF2 *a) {
    s16 delay;

    a->moveFlags = 5;
    a->noFloor = 1; /* it is not put on the floor */
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        ((ActorAltF2 *)a)->unkBBB = 6;
        a->visible = 0; /* not drawn */
        Zombie_SetMotionFromFrame(a, 0x2F, 0, (f32)(random_number(1) % 70));
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    case 1:
        if (gEnemySets[a->set].released != 0) {
            a->act[2]++; /* on to the next piece */
            a->visible = 1; /* drawn */
            Actor_StartFollowEffect(a, 3);
            delay = gEnemySets[a->set].startDelay;
            a->timer1 = delay * 0x3C / gFrameStep;
            Enemy_ClearAndSendEvent(a, 0);
        }
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        break;
    case 2:
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        if (--a->timer1 <= 0) {
            Enemy_EnterAction(a, 4, 4); /* to Zombie_GetUpPoseB */
        }
        break;
    }
}

/* Action handler: step 0 starts motion 0x42 and puts the actor at z 9410; step 1 waits for the flag of the actor's
   enemy set and takes its delay from the set; step 2 counts the delay down; step 3 clears flag 8, runs the animation
   and saves the actor's prior state when it ends.
   Runs every frame it is in action 5 (Zombie_WaitToAppear), step 10.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_WaitAtFixedSpot(ActorF2 *a) {
    s16 delay;

    a->moveFlags = 5;
    a->noFloor = 1; /* it is not put on the floor */
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->enemyFlags |= 0x209;
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->unkC9E = 1;
        Zombie_SetMotionFromFrame(a, 0x42, 0, 0.0f);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        a->pos[2] = 0x24C2;
        break;
    case 1:
        a->unkC9E = 1;
        if (gEnemySets[a->set].released != 0) {
            a->act[2]++; /* on to the next piece */
            delay = gEnemySets[a->set].startDelay;
            a->timer1 = delay * 0x3C / gFrameStep;
            Enemy_ClearAndSendEvent(a, 1);
        }
        break;
    case 2:
        a->unkC9E = 1;
        if (--a->timer1 <= 0) {
            a->act[2]++; /* on to the next piece */
        }
        break;
    case 3:
        a->enemyFlags &= ~8;
        if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            Enemy_SaveOldActionAndEnd(a);
        }
        break;
    }
}

/* Action handler: step 0 hides the actor and starts motion 1; step 1 waits for the flag of the actor's enemy set, then
   shows the actor, starts the attached effect and takes its delay in seconds from the set; step 2 counts the delay down
   and starts motion 3 for a time set by the byte at 0xBC9; step 3 runs the animation and counts down before handing
   over to the category control handler.
   Runs every frame it is in action 5 (Zombie_WaitToAppear), step 14.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_WaitThenWalkIn(ActorF2 *a) {
    s16 delay;

    a->moveFlags = 5;
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    a->noFloor = 1; /* it is not put on the floor */
    a->enemyFlags |= 8;
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->visible = 0; /* not drawn */
        Zombie_SetMotionBlend(a, 1, 0);
        break;
    case 1:
        if (gEnemySets[a->set].released != 0) {
            a->act[2]++; /* on to the next piece */
            a->visible = 1; /* drawn */
            Actor_StartFollowEffect(a, 3);
            delay = gEnemySets[a->set].startDelay;
            a->timer1 = delay * 0x3C / gFrameStep;
            Enemy_ClearAndSendEvent(a, 1);
        }
        break;
    case 2:
        if (--a->timer1 <= 0) {
            a->act[2]++; /* on to the next piece */
            a->timer1 = ((ActorAltF2 *)a)->unkBC9 * 10;
            Zombie_SetMotionBlend(a, 3, 0);
            Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        }
        break;
    case 3:
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        if (--a->timer1 <= 0) {
            Enemy_EndAction(a);
        }
        break;
    }
}

/* Action handler: like Zombie_WaitThenWalkIn with the hiding step starting motion 0 and the effect started at the end
   of the delay; step 3 saves the actor's prior state when its time is up.
   Runs every frame it is in action 5 (Zombie_WaitToAppear), step 25.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_WaitStandingThenWalkIn(ActorF2 *a) {
    s16 delay;

    a->moveFlags = 5;
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    a->noFloor = 1; /* it is not put on the floor */
    a->enemyFlags |= 8;
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->visible = 0; /* not drawn */
        ((ActorAltF2 *)a)->unkBBB = 0;
        Zombie_SetMotionBlend(a, 0, 0);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    case 1:
        if (gEnemySets[a->set].released != 0) {
            a->act[2]++; /* on to the next piece */
            delay = gEnemySets[a->set].startDelay;
            a->timer1 = delay * 0x3C / gFrameStep;
            Enemy_ClearAndSendEvent(a, 1);
        }
        break;
    case 2:
        if (--a->timer1 <= 0) {
            a->act[2]++; /* on to the next piece */
            a->visible = 1; /* drawn */
            Actor_StartFollowEffect(a, 3);
            a->timer1 = ((ActorAltF2 *)a)->unkBC9 * 10;
            Zombie_SetMotionBlend(a, 3, 0);
            Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        }
        break;
    case 3:
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        if (--a->timer1 <= 0) {
            Enemy_SaveOldActionAndEnd(a);
        }
        break;
    }
}

/* Action handler: step 0 hides the actor and, once the flag of its enemy set is raised, takes the delay from the set
   and publishes the action record; step 1 counts the delay down, then sets a time from the byte at 0xBC9, shows the
   actor and starts the attached effect and motion 6; step 2 saves the actor's prior state when its time is up.
   Runs every frame it is in action 5 (Zombie_WaitToAppear), step 29.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_WaitThenSlowWalkIn(ActorF2 *a) {
    s16 delay;

    a->moveFlags = 5;
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    switch (a->act[2]) {
    case 0:
        a->visible = 0; /* not drawn */
        if (gEnemySets[a->set].released != 0) {
            a->act[2]++; /* on to the next piece */
            delay = gEnemySets[a->set].startDelay;
            a->timer1 = delay * 0x3C / gFrameStep;
            Enemy_ClearAndSendEvent(a, 1);
        }
        break;
    case 1:
        if (--a->timer1 <= 0) {
            a->act[2]++; /* on to the next piece */
            a->timer1 = ((ActorAltF2 *)a)->unkBC9 * 0x3C / gFrameStep;
            a->visible = 1; /* drawn */
            Actor_StartFollowEffect(a, 3);
            Zombie_SetMotionBlend(a, 6, 0);
            Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        if (--a->timer1 <= 0) {
            Enemy_SaveOldActionAndEnd(a);
        }
        break;
    }
}

/* Action handler: step 0 hides the actor and, once the flag of its enemy set is raised, takes the delay from the set
   and publishes the action record; step 1 counts the delay down, then shows the actor and either jumps to step 3 (room
   1, variant 1 with unk1E 1) or starts motion 3 with a time from the byte at 0xBC9; steps 2 to 5 run the animation and
   chain motion 3, motion 0x37 and the return to action 4 step 12 (Zombie_GetUpBlendF2).
   Runs every frame it is in action 5 (Zombie_WaitToAppear), step 33.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_HideThenWalkAndGetUp(ActorF2 *a) {
    s16 delay;

    a->moveFlags = 5;
    a->noFloor = 1; /* it is not put on the floor */
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    a->enemyFlags |= 8;
    switch (a->act[2]) {
    case 0:
        a->visible = 0; /* not drawn */
        if (gEnemySets[a->set].released != 0) {
            a->act[2]++; /* on to the next piece */
            delay = gEnemySets[a->set].startDelay;
            a->timer1 = delay * 0x3C / gFrameStep;
            Enemy_ClearAndSendEvent(a, 1);
        }
        break;
    case 1:
        if (--a->timer1 <= 0) {
            a->visible = 1; /* drawn */
            if (gOptions.scenario == SCENARIO_OUTBREAK && gOptions.room == 1 && gOptions.roomVariant == 1) {
                a->act[2] = 3;
                Zombie_SetMotionBlend(a, 0x14, 0);
            } else {
                a->act[2]++; /* on to the next piece */
                a->timer1 = ((ActorAltF2 *)a)->unkBC9 * 0x3C / gFrameStep;
                Zombie_SetMotion(a, 3, 0);
                Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
            }
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        if (--a->timer1 <= 0) {
            Enemy_SaveOldActionAndEnd(a);
        }
        break;
    case 3:
        if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            a->act[2]++; /* on to the next piece */
            Zombie_SetMotionBlend(a, 3, 0);
        }
        break;
    case 4:
        if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            a->act[2]++; /* on to the next piece */
            Zombie_SetMotionBlend(a, 0x37, 0);
        }
        break;
    case 5:
        if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            Enemy_EnterAction(a, 4, 0xC);
        }
        break;
    }
}

/* Action handler: step 0 shows the actor, jumps to step 3 when its event flag is already set, otherwise starts motion
   0x33 at a random frame; step 1 waits for the flag of its enemy set, then sets the timer from the set; step 2 counts
   the timer down, raises the event flag and starts motion 0x34; step 3 waits for the animation, then enters action 1
   step 1.
   Runs every frame it is in action 5 (Zombie_WaitToAppear), step 36.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_StandThenRaiseFlag(ActorF2 *a) {
    s32 id;

    a->moveFlags = 0xD;
    a->noFloor = 1; /* it is not put on the floor */
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    a->enemyFlags |= 8;
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->visible = 1; /* drawn */
        if (((ActorAltF2 *)a)->unkBC9 != 0) {
            if (EvFlagIsSet(((ActorAltF2 *)a)->unkBC9)) {
                a->act[2] = 3;
                Zombie_SetMotionBlend(a, 0, 0);
                Enemy_ClearAndSendEvent(a, 1);
                break;
            }
        }
        Zombie_SetMotionFromFrame(a, 0x33, 0, (f32)(s32)(random_number(1) % 0x50));
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    case 1:
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        if (gEnemySets[a->set].released != 0) {
            a->act[2]++; /* on to the next piece */
            a->timer1 = (s16)gEnemySets[a->set].startDelay * 0x3C / gFrameStep;
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        if (--a->timer1 <= 0) {
            a->act[2]++; /* on to the next piece */
            id = ((ActorAltF2 *)a)->unkBC9;
            if (id != 0) {
                if (!EvFlagIsSet(id)) {
                    EvFlag_PutAsOurs((u8)id, 1);
                }
            }
            Enemy_ClearAndSendEvent(a, 1);
            Zombie_SetMotionBlend(a, 0x34, 0);
        }
        break;
    case 3:
        if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            Enemy_EnterAction(a, 1, 1); /* to Zombie_WalkRoute */
        }
        break;
    }
}
#ifdef NON_MATCHING

/* Probes the point 25 game units ahead of the actor: by the interaction status read from the room masks it either
   advances the action to motion 0x34 or checks the probe result, hands over to the category control handler when
   nothing is hit, and finishes with a second probe from the actor's speed. Draft, 55 words off: the probe vectors sit
   at other stack slots (REG-ONLY, 4 attempts); next: array locals for the two vectors.
   Runs every frame it is in action 7 (Zombie_UseDoor), step 0 (Zombie_GoThroughDoor), piece 11; action 7
   (Zombie_UseDoor), step 3 (Zombie_GoThroughDoor), piece 11.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_ProbeAhead(ActorF2 *a) {
    Vec3 probe;
    Vec3 hit;
    s32 status;

    a->moveFlags = 5;
    a->unkC9E = 1;
    Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
    status = Switch_GetStatus(a->doorId);
    if (status == 1 || status == 6 || status == 5) {
        a->act[2]++; /* on to the next piece */
        a->contactFlags |= 1;
        Zombie_SetMotionBlend(a, 0x34, 0);
        return;
    }
    probe.x = 0.0f;
    probe.y = 0.0f;
    probe.z = 25.0f;
    Actor_RotateVector((Enemy *)a, &probe.x, &hit.x);
    Vec3_Add(&probe.x, (f32 *)a->pos, &hit.x);
    a->doorPending = 0;
    a->doorAction = 0;
    Zone_Trigger(50.0f, &probe.x, a, 4);
    if (a->doorPending != 0) {
        if (a->doorAction == 7) {
            a->act[2]++; /* on to the next piece */
            a->contactFlags |= 1;
            Zombie_SetMotionBlend(a, 0x34, 0);
        }
    } else {
        Enemy_EndAction(a);
    }
    probe.x = ((ActorAltF2 *)a)->unkD60[0];
    probe.y = ((ActorAltF2 *)a)->unkD60[1];
    probe.z = ((ActorAltF2 *)a)->unkD60[2];
    probe.x += ((ActorAltF2 *)a)->accel[0];
    probe.z += ((ActorAltF2 *)a)->accel[2];
    func_00615DB0(a, 5.0f, &probe.x, D_007267C8);
}
#endif

/* Action handler: step 0 shows the actor, starts the attached effect and publishes the action record, then either skips
   ahead to step 2 (in room 1, variant 1 with unk1E 1) or starts motion 3 with a timer of 0xB4 over the frame divisor;
   step 1 counts the timer down and saves the prior state, step 2 starts motion 0x37 and step 3 enters action 4 step
   0xC.
   Runs every frame it is in action 10 (Zombie_ReturnToRoom), step 3.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_ReturnWalking(ActorF2 *a) {

    a->moveFlags = 5;
    a->noFloor = 1; /* it is not put on the floor */
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    a->enemyFlags |= 8;
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->visible = 1; /* drawn */
        Actor_StartFollowEffect(a, 3);
        Enemy_ClearAndSendEvent(a, 1);
        if (gOptions.scenario == SCENARIO_OUTBREAK && gOptions.room == 1 && gOptions.roomVariant == 1) {
            a->act[2] = 2;
            Zombie_SetMotion(a, 3, 0);
        } else {
            a->timer1 = 0xB4 / gFrameStep;
            Zombie_SetMotion(a, 3, 0);
            Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        }
        a->unkC55 = 0;
        reset_four_target_bytes_to_ff(a);
        break;
    case 1:
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        if (--a->timer1 <= 0) {
            Enemy_SaveOldActionAndEnd(a);
        }
        break;
    case 2:
        if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            a->act[2]++; /* on to the next piece */
            Zombie_SetMotionBlend(a, 0x37, 0);
        }
        break;
    case 3:
        if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            Enemy_EnterAction(a, 4, 0xC);
        }
        break;
    }
}

/* Sets the actor's action 3: step 7 for kind 6 (rank 2), step 9 for kind 9 (rank 1), otherwise a step by the byte at
   0x140 (rank 1 or 2); the rank is stored at 0xBBB.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_StartHurtStep(ActorF2 *a) {
    a->act[0] = 3;
    a->act[2] = 0;
    a->act[3] = 0;
    if (a->unk4 == 6) {
        a->act[1] = 7;
        ((ActorAltF2 *)a)->unkBBB = 2;
    } else if (a->unk4 == 9) {
        a->act[1] = 9;
        ((ActorAltF2 *)a)->unkBBB = 1;
    } else {
        switch (a->hitStrength) {
        case 0:
            a->act[1] = 2;
            ((ActorAltF2 *)a)->unkBBB = 1;
            break;
        case 1:
            a->act[1] = 3;
            ((ActorAltF2 *)a)->unkBBB = 1;
            break;
        case 2:
            Zombie_PickStagger(a);
            if (a->unkB37 == 0) {
                ((ActorAltF2 *)a)->unkBBB = 2;
            } else {
                ((ActorAltF2 *)a)->unkBBB = 1;
            }
            break;
        }
    }
}
