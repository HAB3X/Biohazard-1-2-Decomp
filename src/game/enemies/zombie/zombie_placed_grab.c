/* BOTH GAMES | game > enemies > zombie > zombie_placed_grab.c */
/* Zombie (type 1), both games: the grab of a zombie that is placed beside its target (action 2, step 8:
   Zombie_PlacedGrabHold, Zombie_HoldAtPlace), the hop to its enemy set's place before an attack
   (Zombie_HopToSetPlaceLoop) and the chase straight at its target (Zombie_ChaseDirectLoop).

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "ver.h"
#include "thing.h"
#include "vu0.h"
#include "gamma_hunter_f1.h"
#include "actor_step.h"
#include "game_enemies_zombie_decls.h"
#include "shared_decls.h"
#include "game_enemies_zombie_types.h"
#include "regis_licker.h"
#include "game_enemies_zombie_file_types.h"
#include "enums/act_zombie.h"


extern PlacedActorSpeed gEnemySpeeds[];

void Enemy_TurnTowardPoint(Thing *t, f32 *pos, s16 a);
void Enemy_EndAction(Thing *t);
void Zombie_SetMotionBlend(Thing *t, s32 motion, s8 mode);


extern I60 D_0071A040[];
extern I60 D_0071A048[];
void Zombie_SetWait();
void Enemy_SetEventCode(Thing *t, s32 a);

/* Returns bit n of a flag array.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static inline u32 FlagTest(u32 *flags, s32 n) {
    u32 w = flags[n >> 5];

    return w & (1 << (n & 0x1F));
}
s8 Enemy_PickIdleMotion(Thing *t);
void Enemy_ClearAndSendEvent(Thing *t, s32 a);
void Enemy_SaveOldActionAndEnd(Thing *t);
s32 Enemy_TurnYawLimited(Actor *t, s16 turn, s16 step);

/* Action 1, step 19, piece 1: steps its motion and turns toward its target; picks what to do next when it
   faces the target close by or has lost its target.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_ChaseDirectLoop(Thing *t) {
    s16 err;
    s16 lim;
    s8 r;
    Thing *target;
    u8 idx;

    idx = t->speedRow;
    r = Actor_AdvanceMotionTracks(t, FIELD(t, f32, VER(0xC40, 0xC5C)) * gEnemySpeeds[idx].mult);
    target = t->target;
    FIELD(t, Vec3, VER(0xC44, 0xC60)) = *(Vec3 *)target->pos;
    Enemy_TurnTowardPoint(t, (f32 *)((u8 *)t + VER(0xC44, 0xC60)), t->turnSpeed);
    lim = (u32)t->sightAngle >> 1;
    err = t->targetAngle;
    if (err >= -lim && err <= lim && t->targetDist < 100.0f) {
        Enemy_EndAction(t);
        return;
    }
    if (!(t->enemyFlags & 0x800)) {
        Enemy_EndAction(t);
        return;
    }
    if (r == 1) {
        t->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(t, FIELD(t, s16, VER(0xD62, 0xD7A)), 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    }
}

/* Action 2, step 7, piece 1: moves along its offset while its motion plays and, at frame 18, starts the next
   motion at its saved place.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_HopToSetPlaceLoop(Thing *t) {
    Vec3 v;

    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->pos[0] = t->pos[0] + t->unkCC;
    t->pos[2] = t->pos[2] + t->accel[2];
    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    if (!(t->layers[0].frame < 18.0f)) {
        t->act[2]++; /* on to the next piece */
        t->grabAnswer = 0;
        t->parts[33] &= 0xFE;
        Zombie_SetMotionBlend(t, VER(0x6B, 0x3A), 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        v = D_006E5548;
        flvecRotY(&v.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
        t->pos[0] = v.x + D_0071A040[t->set].v;
        t->pos[2] = v.z + D_0071A048[t->set].v;
    }
}

/* Action 2, step 8: keeps the zombie at a fixed offset, turned to its heading, from its enemy set's place while its
   entry motion plays, then starts its next motion.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_PlacedGrabHold(Thing *t) {
    Vec3 v;

    v = D_006E5568;
    flvecRotY(&v.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
    t->pos[0] = v.x + gEnemySets[t->set].pos[0];
    t->pos[2] = v.z + gEnemySets[t->set].pos[2];
    if (t->grabAnswer == 6) {
        t->act[2] = 5;
        Zombie_SetMotionBlend(t, VER(0x23, 0x3E), 0);
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        return;
    }
    if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
        t->act[2]++; /* on to the next piece */
        t->timer1 = 5;
        Zombie_SetMotionBlend(t, VER(0x70, 0x3C), 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    }
}

/* The zombie stays at its enemy set's place plus a fixed offset until its target has answered, then tells it it is
   done.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_HoldAtPlace(Thing *t) {
    Thing *partner = t->target;
    Vec3 v = D_006E5568;

    flvecRotY(&v.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
    t->pos[0] = v.x + gEnemySets[t->set].pos[0];
    t->pos[2] = v.z + gEnemySets[t->set].pos[2];
    if (t->grabAnswer == 5) {
        t->act[2] = 5;
        Zombie_SetMotionBlend(t, VER(0x25, 0x3E), 0);
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        return;
    }
    if (t->grabAnswer == 3) {
        t->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(t, VER(0x6C, 0x3D), 0);
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        return;
    }
    if (t->grabAnswer == 4 || t->grabAnswer == 6) {
        t->act[2] = 5;
        Zombie_SetMotionBlend(t, VER(0x25, 0x3E), 0);
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        return;
    }
    if (Actor_AdvanceMotionTracks(t, 1.0f) == 1) {
        if (--t->timer1 <= 0) {
            t->act[2] = 4;
            partner->grabAnswer = 0x63;
            Zombie_SetMotionBlend(t, VER(0x6C, 0x3D), 0);
            t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        } else {
            Zombie_SetMotionBlend(t, VER(0x70, 0x3C), 0);
        }
    }
}

/* Plays a motion picked at random until its enemy set may start, waits the set's seconds, then picks what to do
   next.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_IdleUntilSetReleased(Thing *t) {
    s16 delay;

    t->moveFlags = 5;
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->posture = 0;
        Zombie_SetMotionBlend(t, Enemy_PickIdleMotion(t), 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        t->unkC37 = 0;
        break;
    case 1:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            delay = gEnemySets[t->set].startDelay;
            t->timer1 = (delay * 0x3C) / gFrameStep;
            Enemy_ClearAndSendEvent(t, 0);
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            Enemy_SaveOldActionAndEnd(t);
        }
        break;
    }
}

/* Sets the zombie's speed sideways, 40 game units, turned by the direction it faces.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_SetSideSpeedFromFacing(Thing *t) {
    Vec3 off = D_006E56B8;

    flvecRotY(&off.x, kTwoPi * (f32)(s32)FIELD(t, u16, 0xAC8) / 65536.0f);
    *(Vec3 *)&t->unkCC = off;
}

/* Turns the zombie to the facing of its door and, when it is there, puts it on the door's spot and goes on to the
   next piece.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_TurnToDoorFacing(Thing *t) {
    if (Enemy_TurnYawLimited(&t->actor, t->standHeading - t->rot[1],
                                                                   VER(0x80, 0x800)) != 0) {
        t->act[2]++; /* on to the next piece */
        *(Vec3 *)t->pos = FIELD(t, Vec3, VER(0xD48, 0xD60));
    }
    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
}

/* Picks the next action for kind 6 zombies: it saves its action and goes to action 1, step 24 or action 2, step
   7, by its event flag.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_ChooseActionKind6(Thing *t) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (!FlagTest(gWorldState.flagBanks[6], t->params[3])) {
        t->act[0] = ZOMBIE_ACT_MOVE;
        t->act[1] = 0x18;
    } else {
        t->act[0] = ZOMBIE_ACT_RUN_GRAB;
        t->act[1] = 7;
    }
    Zombie_SetWait(t);
    Enemy_SetEventCode(t, 0);
}
