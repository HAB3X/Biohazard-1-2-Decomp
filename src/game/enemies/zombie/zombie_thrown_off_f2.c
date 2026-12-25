/* FILE 2 ONLY | game > enemies > zombie > zombie_thrown_off_f2.c */
/* Zombie (type 1), File 2 only: being pushed off a grab (Zombie_ThrownOff), the timed entrances of zombies that wait
   hidden or standing for their enemy set, the check ahead at a door (Zombie_ProbeAhead), the walk back into a room
   and the choice of hit reaction (Zombie_StartHurtStep).

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   The "Runs every frame it is in" and "Where it sits" lines give each function's place in the enemy's tables: act[0] is
   the action, act[1] the step of that action, act[2] the piece of that step (docs/GLOSSARY.md, "action"). Steps and
   pieces are numbered from 0. Motion numbers are rows of the zombie's motion list; most have no name yet.
   unkBBB is File 2's place for the zombie's pose (posture), and unkBC9 for its entrance byte (a wait in seconds or
   an event flag number, as in zombie_timed_entrances_f1.c).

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

/* Tells whether event flag id is on. The event flags are flag bank 6 of gWorldState: one on/off mark per flag, 32 to a
   word. Zombie_StandThenRaiseFlag asks it before it raises its flag.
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

/* The zombie is pushed off the character it held: a grab enters this when the character answers 5 (GRAB_KICKED_OFF,
   "I pushed you off"). Piece 0 starts one of two thrown-off motions (0x2C when its timer1 is set, else 0x21). Piece 1
   plays it; when the motion reaches the frame its timer2 names, the zombie loses 500 health (but keeps at least 1)
   and the contact effect shows (Zombie_ShowBiteEffect). When the motion ends it gets up (action 4 step 1,
   Zombie_GetUpPoseA) if it has health left; else it fades out to come back elsewhere (action 4 step 10) when its set
   respawns (Zombie_IsDeadToRespawnB), or goes to action 4 step 0 (not named yet). Meanwhile nothing can hit it and
   it moves by its motion's own distance (moveFlags 0xC), and it sets enemy flag 0x2000 (not known yet). A zombie with
   no health left is also skipped by aim.
   Runs every frame it is in action 3 (Zombie_MarkSetAndRunStep), step 5; you see the zombie stagger back off you.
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

/* A waiting zombie that turns round. Piece 0 records its pose as 4 and starts motion 0x18, held on its first frame;
   piece 1 waits until its enemy set may start, tells the other players and takes the set's delay; piece 2 counts the
   delay down; piece 3 plays the motion out, turns the zombie half a turn, starts its idle motion and ends
   the action to pick its next one (Enemy_SaveOldActionAndEnd). Meanwhile walls do not stop it, nothing can hit it
   (moveFlags 5) and aim skips it (enemy flags 0x209: 1 and 0x200, and 8, not known yet).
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

/* A hidden zombie that appears lying and gets up. Piece 0 records its pose as 6, hides it and starts motion 0x2F at a
   random frame from 0 to 69; piece 1 waits until its enemy set may start, then shows it, starts the effect that
   follows it (Actor_StartFollowEffect, effect 3), tells the other players and takes the set's delay; piece 2 counts
   the delay down and gets up (action 4 step 4, Zombie_GetUpPoseB).
   Runs every frame it is in action 5 (Zombie_WaitToAppear), step 9; you see a zombie appear on the floor and rise.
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

/* A zombie that waits at one fixed spot. Piece 0 starts motion 0x42 and puts it at z = 9410 game units (a place fixed
   in the code, not taken from its enemy set); piece 1 waits until its enemy set may start, tells the other players
   and takes the set's delay; piece 2 counts the delay down; piece 3 clears enemy flag 8 (not known yet), plays the
   motion out and ends the action to pick its next one. Pieces 0 to 2 also keep its mark unkC9E at 1 (not known yet).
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

/* A hidden zombie that appears and walks in. Piece 0 hides it and starts motion 1; piece 1 waits until its enemy set
   may start, then shows it, starts the effect that follows it (effect 3), tells the other players and takes the set's
   delay in seconds; piece 2 counts the delay down and starts motion 3 for a third of a second per unit of its entrance
   byte (unkBC9 x 10 frames, at 30 a second); piece 3 walks until that time is up and then ends the action
   (Enemy_EndAction), so the zombie picks its next action by its kind.
   Runs every frame it is in action 5 (Zombie_WaitToAppear), step 14; you see a zombie appear and step forward.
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

/* A hidden zombie that appears and walks in, like Zombie_WaitThenWalkIn, with three differences: piece 0 records its
   pose as 0 and starts its idle motion; it shows itself and starts its effect only when the delay ends; and at the end
   of its walk (unkBC9 x 10 frames, a third of a second per unit) it ends the action through Enemy_SaveOldActionAndEnd.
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

/* A hidden zombie that appears and walks in slowly. Piece 0 hides it until its enemy set may start, then takes the
   set's delay and tells the other players; piece 1 counts the delay down, then shows it, starts the effect that
   follows it (effect 3) and motion 6 for the seconds its entrance byte names (unkBC9); piece 2 walks until that time is
   up and then ends the action to pick its next one.
   Runs every frame it is in action 5 (Zombie_WaitToAppear), step 29; you see a zombie appear and shuffle forward.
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

/* File 2's copy of the timed entrance in zombie_timed_entrances_f1.c. Piece 0 hides the zombie until its enemy set may
   start, then takes the set's delay and tells the other players; piece 1 counts the delay down and shows it. Usually
   it then walks (motion 3) for the seconds its entrance byte names, and piece 2 ends the action when the time is up.
   Only in the Outbreak scenario's room 1, variant 1 it skips the walk: pieces 3 to 5 play motions 0x14, 3 and 0x37 in
   turn, and then it gets up (action 4 step 12, Zombie_GetUpBlendF2).
   Runs every frame it is in action 5 (Zombie_WaitToAppear), step 33; you see a zombie appear and walk in.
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

/* File 2's copy of the entrance with an event flag. Piece 0 shows the zombie and starts motion 0x33 at a random frame
   from 0 to 79; it jumps to piece 3 at once only when it has a flag number (its entrance byte, unkBC9, not 0) and that
   flag is already raised. Piece 1 waits until its enemy set may start and takes the set's delay; piece 2 counts it
   down, raises the event flag, tells the other players and starts motion 0x34; piece 3 plays the motion out, then
   walks its route (action 1 step 1, Zombie_WalkRoute).
   Runs every frame it is in action 5 (Zombie_WaitToAppear), step 36; you see a standing zombie start to move.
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

/* A zombie at a door checks what is in its way. When its door's switch status (Switch_GetStatus) is 1 (locked from
   this side), 5 or 6 (the door's open byte is 1 or 2), it goes on to the next piece, marks its contact flag 1 and
   starts motion 0x34. Otherwise it feels 25 game units ahead (a zone check of kind 4 with a 50-unit radius); when that
   finds a door whose door action is 7 (the enemies' "locked from this side" action in door_zones.c), it does the same,
   and when it finds nothing it ends the action to pick its next one. Last it runs func_00615DB0 (not named yet) on its
   unkD60 place moved on by its speed, with the table D_007267C8.
   Code note: an unfinished draft that does not yet rebuild the original exactly (it keeps its two test points in
   other places of memory).
   Runs every frame it is in action 7 (Zombie_UseDoor), step 0 (Zombie_GoThroughDoor), piece 11; action 7
   (Zombie_UseDoor), step 3 (Zombie_GoThroughDoor), piece 11; you see it bump against a door it cannot open.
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

/* A zombie walks back into the room. Piece 0 shows it, starts the effect that follows it (effect 3), tells the other
   players and starts motion 3. It clears its mark unkC55 (not known yet) and sets the four bytes of its target list
   to 0xFF, none (reset_four_target_bytes_to_ff). Usually it walks for 6 seconds (0xB4 / gFrameStep, in 60ths of a
   second) and piece 1 then ends the action to pick its next one. Only in the Outbreak scenario's room 1, variant 1 it
   goes to piece 2 instead: it plays motion 3 out, then motion 0x37 (piece 3), and then gets up (action 4 step 12,
   Zombie_GetUpBlendF2).
   Runs every frame it is in action 10 (Zombie_ReturnToRoom), step 3; you see a zombie come back in through a door.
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

/* Starts the zombie's hit reaction (action 3) and picks its step and its pose (unkBBB, the posture). A zombie of kind 6
   gets step 7 (Zombie_StartDownMotion) and pose 2; kind 9 gets step 9 (Zombie_StartDownMotionLate) and pose 1. Any
   other kind goes by the hit's strength (hitStrength): 0 step 2 (Zombie_FallAction), 1 step 3
   (Zombie_FallActionFromStart), both pose 1; 2 a stagger that Zombie_PickStagger picks, with pose 2 for a hit on side
   0 (unkB37, the side it was hit on) and 1 for any other side.
   Called by Zombie_ReactToHit when a hit lands on a zombie (zombie_hit_and_wait.c calls it Zombie_EnterHitReaction);
   you see it reel from the hit.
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
