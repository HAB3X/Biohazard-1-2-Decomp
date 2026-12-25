/* BOTH GAMES | game > enemies > scissortail > scissortail_reactions.c */
/* Scissortail (type 36).

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "options.h"
#include "relation.h"
#include "room.h"
#include "thing.h"
#include "game.h"
#include "talkcond.h"
#include "enemy.h"
#include "effect.h"
#include "hurt_terminal_step.h"
#include "player_movement.h"

/* The target's direction relative to the actor's heading (Thing.unkBD8), which object.h names differently. */
typedef struct {
    u8 pad0[VER(0xBD8, 0xBF4)];
    s16 targetDir;
} TargetView;

void Scissortail_ReactToTarget(DrawObjFull *o);
void Scissortail_StartMotion(DrawObjFull *o, s32 motion);
void Scissortail_SetAction();
void Scissortail_MaybeHide(DrawObjFull *o);
void Scissortail_ChooseAfterReaction(DrawObjFull *o);

/* The members of the base actor's states that object.h does not name yet. */
typedef struct {
    u8 pad0[VER(0xC2B, 0xC48)];
    u8 unkC2B;
} BaseView;

extern u8 gFrameStep;
extern EnemySet gEnemySets[];

s32 Enemy_PickTarget(DrawObjFull *o, s32 range);
void Enemy_ForgetTargets();
void Enemy_SendChangedMessage(DrawObjFull *o, s32 a);
void Scissortail_StartIdle(DrawObjFull *o);

/* Plays motion 3 plus its last action byte until its wait ends or the target is more than a quarter turn off its
   heading, then picks a new response to the target.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Scissortail_WaitFacingTarget(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        Scissortail_StartMotion(o, o->act[3] + 3);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        if (o->act[3] != 0) {
            o->act[2] = 2;
        }
        break;
    case 1:
        if (--o->timer1 < 0) {
            Scissortail_ReactToTarget(o);
        } else if (((TargetView *)o)->targetDir > 0x4000 || ((TargetView *)o)->targetDir < -0x4000) {
            Scissortail_ReactToTarget(o);
        }
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            Scissortail_ReactToTarget(o);
        }
        break;
    case 5:
        o->act[2]++; /* on to the next piece */
        Scissortail_StartMotion(o, 3);
        break;
    case 6:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            Scissortail_ReactToTarget(o);
        }
        break;
    case 10:
        o->act[2] = 0;
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/player/player_32_f2.c. */
/* Plays motion 0x20 to its end, then recovers by the health left.
   Name: worked out from what it does.

   How the games differ: File 2 has its own, in player_32_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_RecoilThenRecover(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        Scissortail_StartMotion(o, 0x20);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            Scissortail_ChooseAfterReaction(o);
        }
        break;
    }
}

/* NOT USED BY FILE 2: its own is in game/player/player_36_f2.c. */
/* Plays motion 0x21 to its end, then starts action 4, step 0.
   Name: worked out from what it does.

   How the games differ: File 2 has its own, in player_36_f2.c.

   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_RecoilThenFall(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        Scissortail_StartMotion(o, 0x21);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(o, 1.0f) > 0) {
            Scissortail_SetAction(o, 4, 0);
        }
        break;
    }
}

/* Plays motion 8 for three seconds with full health restored, then picks the next action by whether a target is
   near.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_WakeUp(DrawObjFull *o) {
    BaseView *v = (BaseView *)o;

    switch (o->act[2]) {
    case 0:
        o->act[2]++; /* on to the next piece */
        o->visible = 1; /* drawn */
        Scissortail_StartMotion(o, 8);
        Actor_SetTrackRestartMarks(o); /* mark every animation layer to start over */
        o->timer1 = 180 / gFrameStep;
        o->hp = o->maxHp;
        Enemy_ForgetTargets(o);
        break;
    case 1:
        if (--o->timer1 < 0) {
            if (Enemy_PickTarget(o, 0xFA)) {
                Scissortail_ReactToTarget(o);
            } else {
                Scissortail_StartIdle(o);
            }
            v->unkC2B = 0;
            gEnemySets[o->character].hiddenStep = 0;
            Enemy_SendChangedMessage(o, 0x32);
        }
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* After a reaction: a dead actor starts action 4, step 2, one in step 1 goes back to action 1, step 0, any other may
   flinch.
   Name: from a community label, not checked against the game.
   Games: File 1 only.
   Versions: Japanese. */
void Scissortail_ChooseAfterReaction(DrawObjFull *o) {
    if (o->hp <= 0) {
        Scissortail_SetAction(o, 4, 2);
    } else if (o->act[1] == 1) {
        Scissortail_SetAction(o, 1, 0);
    } else {
        Scissortail_MaybeHide(o);
    }
}
