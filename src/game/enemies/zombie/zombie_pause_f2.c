/* FILE 2 ONLY | game > enemies > zombie > zombie_pause_f2.c */
/* Zombie (type 1).

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "options.h"
#include "actor_f2.h"
#include "ver.h"
#include "enemy.h"
#include "vu0.h"
#include "game_enemies_zombie_decls.h"
#include "thanatos.h"
#include "regis_licker.h"

void Zombie_SetMotionBlend(Thing *t, s32 motion, s8 mode);
void Actor_SetTrackRestartMarks(Thing *t);
s32 Actor_AdvanceMotionTracks(ActorF2 *a, f32 speed);
void Enemy_SaveOldActionAndEnd(ActorF2 *a);
s32 f2_func_00687AD0(ActorF2 *a);
void Enemy_EndAction(ActorF2 *a);

void *EnemySet_FindRouteList(void *rec);
void EnemySet_AdvanceRouteCursor(void *rec, void *seq);
void Enemy_PickRoutePoint(void *out, s32 node, s32 scen);
void EnemySet_MoveThroughLinkAndTell(ActorF2 *a, void *b, s32 c, s16 d);
void Enemy_EnterAction(ActorF2 *a, s32 state,
                                                                                                  s32 x);
/* Written this way so it rebuilds the original exactly; the game plays the same. match: no prototype,
   Zombie_FinishGrab passes a flag word as the third argument. */
s32 Enemy_SendChangedMessage();

#pragma push
#pragma opt_propagation off
/* Resets its head turn: clears byte 0xD40 and the nine halfwords from 0xD46 to 0xD57, the block Zombie_UpdateHeadLook
   fills.
   File 2 only. */
/* Written this way so it rebuilds the original exactly; the game plays the same. match: opt_propagation off; with it
   on, the stores use $zero instead of the masked u8.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_ResetHeadLook(Actor *t) {
    u8 z = 0;

    FIELD(t, u8, 0xD40) = z;
    FIELD(t, s16, 0xD4A) = z;
    FIELD(t, s16, 0xD48) = z;
    FIELD(t, s16, 0xD46) = z;
    FIELD(t, s16, 0xD56) = z;
    FIELD(t, s16, 0xD54) = z;
    FIELD(t, s16, 0xD52) = z;
    FIELD(t, s16, 0xD50) = z;
    FIELD(t, s16, 0xD4E) = z;
    FIELD(t, s16, 0xD4C) = z;
}
#pragma pop

/* Slows the actor's motion by D_249310 a frame down to normal speed; when the timer at 0xE has counted enough passes of
   it, saves the state and starts the next action.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_SlowToStop(ActorF2 *a) {
    f32 speed;
    s16 left;

    speed = a->unkC5C - D_249310;
    a->unkC5C = speed;
    if (speed <= 1.0f) {
        a->unkC5C = 1.0f;
    }
    if ((s8)Actor_AdvanceMotionTracks(a, a->unkC5C) == 2) {
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left <= 0) {
            Enemy_SaveOldActionAndEnd(a);
        }
    }
}

/* Counts two timers down. The end of the second picks the next action; until then, each pass of the motion after the
   first has ended lets f2_func_00687AD0 look for a target.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_PauseTick(ActorF2 *a) {
    s16 left;

    left = a->timer0 - 1;
    a->timer0 = left;
    if (left <= 0) {
        a->timer0 = 0;
    }
    left = a->timer1 - 1;
    a->timer1 = left;
    if (left < 0) {
        Enemy_EndAction(a);
        return;
    }
    if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) == 2 && a->timer0 <= 0) {
        f2_func_00687AD0(a);
    }
}

/* The same as SeveredArms_HoldStep for another enemy kind, which enters state 2 step 7 instead of running the handler.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese.
   */
void Zombie_PlacedGrab(ActorF2 *a) {
    ActorF2 *target = a->target;

    a->moveFlags = 0x2C;
    a->enemyFlags |= 0x2000;
    a->unkC9E = 1;
    if (target->motionKind != 0xB0 && a->act[2] > 1 && a->act[2] < 5) {
        Enemy_EnterAction(a, 2, 7);
        a->enemyFlags &= ~0x2000;
    } else {
        gZombiePlacedGrabPieces[a->act[2]](a);
    }
}

/* Plays the motion out, then answers the target with 2 (byte 0xB36), enters state 5 step 17, sets byte 0xC48 to match
   and sends the action record.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_FinishGrab(ActorF2 *a) {
    ActorF2 *target;
    u32 flags;

    target = a->target;
    a->unkC9E = 0;
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) == 1) {
        target->unkB36 = 2;
        Enemy_EnterAction(a, 5, 0x11);
        flags = a->enemyFlags;
        a->enemyFlags = flags & ~0x2000;
        a->unkC48 = 0x11;
        Enemy_SendChangedMessage(a, 0x32, flags);
    }
}

/* Plays the motion and picks the next step by the state of the door at 0xAD0: 3 for states 1 and 6, 6 for states 2 to
   4.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_DoorRecheck(ActorF2 *a) {
    a->moveFlags = 5;
    Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
    switch (Switch_GetStatus(a->doorId)) {
    case 1:
    case 6:
        a->act[2] = 3;
        break;
    case 2:
    case 3:
    case 4:
        a->act[2] = 6;
        break;
    case 0:
    case 5:
    default:
        break;
    }
}

/* Moves the enemy to its next step, starts motion 0 and sets unkC37.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_OpenDoorStart(Thing *t) {
    t->act[2]++; /* on to the next piece */
    Zombie_SetMotionBlend(t, 0, 0);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    t->unkC37 = 1;
}

/* Takes the first route point of a node for the actor, advances its set's route, stores the arrival with a random one
   of eight offsets and enters state 7 step 2.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_MoveThroughDoor(ActorF2 *a, s8 node, void *rec) {
    void *seq;
    Vec3 pt;

    seq = EnemySet_FindRouteList(&gEnemySets[a->set]);
    if (seq != NULL) {
        EnemySet_AdvanceRouteCursor(&gEnemySets[a->set], seq);
    }
    Enemy_PickRoutePoint(&pt, node, (s8)((ActorAltF2 *)a)->unk1E2);
    EnemySet_MoveThroughLinkAndTell(a, rec, 0x23,
                                                                                (s16)(random_number(1) & 7));
    Enemy_EnterAction(a, 7, 2);
}

#pragma push
#pragma opt_propagation off
/* Clears byte 0xD04 and the nine halfwords from 0xCF2 to 0xD03.
   File 2 only. */
/* Written this way so it rebuilds the original exactly; the game plays the same. match: opt_propagation off; with it
   on, the stores use $zero instead of the masked u8.
   Games: File 2 only.
   Versions: Japanese. */
void func_00688410(Thing *t) {
    u8 z = 0;

    FIELD(t, u8, 0xD04) = z;
    FIELD(t, s16, 0xCF6) = z;
    FIELD(t, s16, 0xCF4) = z;
    FIELD(t, s16, 0xCF2) = z;
    FIELD(t, s16, 0xD02) = z;
    FIELD(t, s16, 0xD00) = z;
    FIELD(t, s16, 0xCFE) = z;
    FIELD(t, s16, 0xCFC) = z;
    FIELD(t, s16, 0xCFA) = z;
    FIELD(t, s16, 0xCF8) = z;
}
#pragma pop
