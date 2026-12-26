/* BOTH GAMES | game > enemies > zombie > zombie_placed_grab.c */
/* Zombie (type 1), both games: the grab of a zombie that is placed beside its target (action 2, step 8:
   Zombie_PlacedGrabHold, Zombie_HoldAtPlace), the hop to its enemy set's place before an attack
   (Zombie_HopToSetPlaceLoop) and the chase straight at its target (Zombie_ChaseDirectLoop).

   When the game runs them: each piece runs every frame the zombie is in it; the "Runs" line of each says where.
   Times: a count set as N / gFrameStep is N 60ths of a second (gFrameStep is 2 in normal play, which runs 30 frames
   a second); a plain count lowered by 1 a frame counts 30 a second. Distances are game units; angles 0x10000 a full
   turn. Motions differ by game: VER(a, b) is File 1's number a, File 2's b.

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

/* Whether flag number n is on in a flag array (32 flags to a word: word n / 32, switch n % 32).
   Zombie_ChooseActionKind6 uses it to test one of the game's event flags (switches the game keeps for the story,
   in bank 6).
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

/* A zombie walks straight at its target: it plays its chase motion at its chase rate, makes where the target stands
   its goal and turns toward it. When the target is in sight (within half its sight angle either side) and within 100
   units, or it has no target left, it ends the action (its kind then grabs or attacks, or picks another move). When
   its first motion ends it starts its chase motion and goes on to the next piece. You see it come straight at you.
   Runs every frame it is in action 1, step 19 (Zombie_ChaseDirect, File 2's Zombie_ChaseNearHome), piece 1.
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
    /* play its motion at its chase rate (kept at 0xC40 in File 1, 0xC5C in File 2) times its set's speed */
    r = Actor_AdvanceMotionTracks((DrawObjFull *)t, FIELD(t, f32, VER(0xC40, 0xC5C)) * gEnemySpeeds[idx].mult);
    target = t->target;
    /* its goal is where the target stands now; turn toward it */
    FIELD(t, Vec3, VER(0xC44, 0xC60)) = *(Vec3 *)target->pos;
    Enemy_TurnTowardPoint(t, (f32 *)((u8 *)t + VER(0xC44, 0xC60)), t->turnSpeed);
    lim = (u32)t->sightAngle >> 1; /* half its sight angle, to either side */
    err = t->targetAngle;
    if (err >= -lim && err <= lim && t->targetDist < 100.0f) { /* in sight and within 100 units: its next move */
        Enemy_EndAction(t);
        return;
    }
    if (!(t->enemyFlags & 0x800)) { /* enemy flag 0x800 gone: it has no target */
        Enemy_EndAction(t);
        return;
    }
    if (r == 1) { /* the motion ended: start its chase motion (kept at 0xD62 / 0xD7A) */
        t->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(t, FIELD(t, s16, VER(0xD62, 0xD7A)), 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    }
}

/* A zombie hops to its enemy set's place: it moves by its step each frame (set by the start piece) while its hop
   motion plays; at frame 18 (0.6 seconds in) it lands: it is put on its spot 30 units forward from the set's place,
   its contact goes on, any grab answer is cleared and it starts its waiting motion (0x6B in File 1, 0x3A in File 2);
   then the next piece. Nothing can hit it as it hops. You see it jump across to its spot.
   Runs every frame it is in action 2, step 7 (Zombie_HopToSetPlace; File 2's func_0067B130), piece 1.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_HopToSetPlaceLoop(Thing *t) {
    Vec3 v;

    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    /* move by its step a frame (across in unkCC, along in accel[2]; the start piece set them) */
    t->pos[0] = t->pos[0] + t->unkCC;
    t->pos[2] = t->pos[2] + t->accel[2];
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    if (!(t->layers[0].frame < 18.0f)) { /* frame 18 of the hop (0.6 seconds in): it lands */
        t->act[2]++; /* on to the next piece */
        t->grabAnswer = 0; /* no answer from anyone yet */
        t->parts[33] &= 0xFE; /* contact on: it can touch a player */
        Zombie_SetMotionBlend(t, VER(0x6B, 0x3A), 0); /* its waiting motion */
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        /* put it on its spot: 30 units forward (D_006E5548) from its set's place (D_0071A040 and D_0071A048, the
           set's x and z), turned the way it faces */
        v = D_006E5548;
        flvecRotY(&v.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
        t->pos[0] = v.x + D_0071A040[t->set].v;
        t->pos[2] = v.z + D_0071A048[t->set].v;
    }
}

/* The catch of a zombie's placed grab: it stays 42 units forward from its set's place while its catch motion plays;
   then it starts its bite (0x70 in File 1, 0x3C in File 2) with a count of five bites (timer1) and goes on to the
   next piece (Zombie_HoldAtPlace). When the player breaks free (answer 6) it goes to piece 5 and falls back. You see
   it catch hold of you.
   Runs every frame it is in action 2, step 8 (Zombie_PlacedGrab), piece 2.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_PlacedGrabHold(Thing *t) {
    Vec3 v;

    /* stay 42 units forward (D_006E5568) from its set's place, turned the way it faces */
    v = D_006E5568;
    flvecRotY(&v.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
    t->pos[0] = v.x + gEnemySets[t->set].pos[0];
    t->pos[2] = v.z + gEnemySets[t->set].pos[2];
    if (t->grabAnswer == 6) { /* the player broke free (answer 6): piece 5, it falls back */
        t->act[2] = 5;
        Zombie_SetMotionBlend(t, VER(0x23, 0x3E), 0);
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        return;
    }
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) { /* its catch motion ended: hold on, five bites */
        t->act[2]++; /* on to the next piece */
        t->timer1 = 5;
        Zombie_SetMotionBlend(t, VER(0x70, 0x3C), 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    }
}

/* A zombie's placed grab holds on, 42 units forward from its set's place, and bites. Each frame it first reads the
   player's answer: 4, 5 or 6 (the player breaks free) send it at once to piece 5, where it falls back; 3 (not known
   yet) sends it to piece 4, the end of the grab. With no answer it bites again each time a bite ends, five in all
   (timer1); after the fifth it tells the player it is done (answer 0x63) and goes to piece 4. Nothing can hit it as
   it changes piece. You see it bite you until you break free.
   Runs every frame it is in action 2, step 8 (Zombie_PlacedGrab), piece 3.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_HoldAtPlace(Thing *t) {
    Thing *partner = t->target;
    Vec3 v = D_006E5568;

    flvecRotY(&v.x, kTwoPi * (f32)(s32)(u16)t->rot[1] / 65536.0f);
    t->pos[0] = v.x + gEnemySets[t->set].pos[0];
    t->pos[2] = v.z + gEnemySets[t->set].pos[2];
    if (t->grabAnswer == 5) { /* answer 5 (the player breaks free): piece 5, it falls back */
        t->act[2] = 5;
        Zombie_SetMotionBlend(t, VER(0x25, 0x3E), 0);
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        return;
    }
    if (t->grabAnswer == 3) { /* answer 3 (not known yet): piece 4, the end of the grab */
        t->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(t, VER(0x6C, 0x3D), 0);
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        return;
    }
    if (t->grabAnswer == 4 || t->grabAnswer == 6) { /* answers 4 and 6 (the player breaks free): piece 5 */
        t->act[2] = 5;
        Zombie_SetMotionBlend(t, VER(0x25, 0x3E), 0);
        t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        return;
    }
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) { /* no answer, and a bite is over */
        if (--t->timer1 <= 0) { /* the five bites are done: tell the player it is done (0x63), piece 4 */
            t->act[2] = 4;
            partner->grabAnswer = 0x63;
            Zombie_SetMotionBlend(t, VER(0x6C, 0x3D), 0);
            t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        } else { /* bite again */
            Zombie_SetMotionBlend(t, VER(0x70, 0x3C), 0);
        }
    }
}

/* A zombie that waits in view: it plays an idle motion picked at random until its enemy set is released (a room
   script lets the set in), then waits the set's seconds (startDelay) and picks what to do next. The other players are
   told when it is released. Nothing can hit it while it waits. You see it stand there, then come at you.
   Runs every frame it is in action 5 (hidden or waiting), step 0 or 1, in both games.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_IdleUntilSetReleased(Thing *t) {
    s16 delay;

    t->moveFlags = 5; /* walls do not stop it, nothing can hit it */
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    switch (t->act[2]) {
    case 0: /* piece 0: start an idle motion picked at random */
        t->act[2]++; /* on to the next piece */
        t->posture = 0;
        Zombie_SetMotionBlend(t, Enemy_PickIdleMotion(t), 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        t->unkC37 = 0; /* not walking */
        break;
    case 1: /* piece 1: idle until its set is released; then the set's seconds, and the others are told */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            delay = gEnemySets[t->set].startDelay;
            t->timer1 = (delay * 0x3C) / gFrameStep; /* that many seconds */
            Enemy_ClearAndSendEvent(t, 0);
        }
        break;
    case 2: /* piece 2: idle on until the wait is over, then its next move */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            Enemy_SaveOldActionAndEnd(t);
        }
        break;
    }
}

/* Sets a zombie's step a frame (the three numbers at 0xCC) to 40 units forward along the heading kept at 0xAC8
   (standHeading, the way its door's spot faces). It is not sideways and not its own facing, despite the name.
   Called by Zombie_StartSidestepWhenDone.
   Name: worked out from what it does (an older reading; the code shows a step along the door's heading).
   Games: Both games.
   Versions: Japanese. */
void Zombie_SetSideSpeedFromFacing(Thing *t) {
    Vec3 off = D_006E56B8; /* 40 units forward */

    /* turned by the heading kept at 0xAC8 (standHeading: the way its door's spot faces); kTwoPi / 65536 turns the
       game's angle into radians */
    flvecRotY(&off.x, kTwoPi * (f32)(s32)FIELD(t, u16, 0xAC8) / 65536.0f);
    *(Vec3 *)&t->unkCC = off;
}

/* A zombie at a door turns to face the door's way (at most 0x80, 1/512 of a turn, a frame in File 1; 0x800, 1/32, in
   File 2); once it faces that way it is put on the door's spot and goes on to the next piece. You see it turn to
   the door.
   Runs every frame it is in action 7, step 1 (Zombie_OpenDoor), piece 1.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_TurnToDoorFacing(Thing *t) {
    /* turn at most 0x80 (1/512 of a turn) a frame in File 1, 0x800 (1/32) in File 2, to the door's way */
    if (Enemy_TurnYawLimited(&t->actor, t->standHeading - t->rot[1],
                                                                   VER(0x80, 0x800)) != 0) {
        t->act[2]++; /* on to the next piece */
        *(Vec3 *)t->pos = FIELD(t, Vec3, VER(0xD48, 0xD60)); /* onto the door's spot (0xD48 / 0xD60) */
    }
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
}

/* What a kind 6 zombie (one that stands at its set's place) does next, keeping its old action: while its event flag
   (bank 6, number params[3]) is off it stands at its set's place (action 1, step 24, Zombie_StandAtPlacement); once
   the flag is on it hops to the place to attack (action 2, step 7). It sets the step's wait and tells the others.
   Row 6 of the three gZombieChoosers tables, which Enemy_EndAction, Enemy_SaveOldActionAndEnd and Zombie_StartWander
   run.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_ChooseActionKind6(Thing *t) {
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (!FlagTest(gWorldState.flagBanks[6], t->params[3])) { /* its event flag (bank 6, number params[3]) is off */
        t->act[0] = ZOMBIE_ACT_MOVE;
        t->act[1] = 0x18; /* stand at its set's place (action 1, step 24) */
    } else { /* on */
        t->act[0] = ZOMBIE_ACT_RUN_GRAB;
        t->act[1] = 7; /* hop to its set's place (action 2, step 7) */
    }
    Zombie_SetWait(t); /* the new step's wait */
    Enemy_SetEventCode(t, 0); /* tell the other players */
}
