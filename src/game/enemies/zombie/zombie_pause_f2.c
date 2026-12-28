/* FILE 2 ONLY | game > enemies > zombie > zombie_pause_f2.c */
/* Zombie (type 1), File 2: resetting its head turn, the end of a rush, a pause, its placed grab and the grab's end,
   two door pieces, the move through a door, and clearing its turned-bone angles.

   When the game runs them: each piece runs every frame the zombie is in it, from the piece tables in substeps_f2.c
   and zombie_step_pairs_f2.c; the "Runs" line of each says where. Times: a plain count lowered by 1 a frame counts
   30 a second.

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
/* Code note: declared without its parameters, as the original was built, because Zombie_FinishGrab passes a third
   value (a flag word) that the function does not take. */
s32 Enemy_SendChangedMessage();

#pragma push
#pragma opt_propagation off
/* Turns a type 45 enemy's head back to the front at once: its head-turn switch (byte 0xD40) and its head-turn angles
   (the nine numbers from 0xD46 to 0xD57, which Zombie_UpdateHeadLook fills: the angles to turn to, the limit and
   the turn so far) are cleared.
   Called by Enemy45_HurryAfterTarget, Enemy45_WalkAfterTarget and Enemy45_WalkAfterTargetBriefly as they start.
   match: opt_propagation off (the #pragma above); with it on, the stores would use a register holding 0 instead of z.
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

/* The end of a File 2 zombie's rush: its motion speed drops by 0.02 a frame (D_249310) back to normal; once it has
   played the motion as many times as timer1 says (the piece before sets it), it ends the move
   (Enemy_SaveOldActionAndEnd). You see it lunge forward, then slow to a walk.
   Runs every frame it is in action 1, step 5 (the rush), piece 1 (row 1 of D_00249D60, zombie_step_pairs_f2.c).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_SlowToStop(ActorF2 *a) {
    f32 speed;
    s16 left;

    speed = a->unkC5C - D_249310; /* its motion speed (unkC5C) drops by 0.02 a frame */
    a->unkC5C = speed;
    if (speed <= 1.0f) { /* down to normal speed, no lower */
        a->unkC5C = 1.0f;
    }
    if ((s8)Actor_AdvanceMotionTracks(a, a->unkC5C) == 2) { /* 2: the motion came round to its start again */
        left = a->timer1 - 1; /* count the loops */
        a->timer1 = left;
        if (left <= 0) {
            Enemy_SaveOldActionAndEnd(a);
        }
    }
}

/* A File 2 zombie pauses: it stands for its pause (timer1, 2 to 5 seconds from Zombie_SetWait), then ends the action.
   After a one-second hold (timer0), at the end of each loop of its motion it grabs or attacks at once when it may
   and its target is close (f2_func_00687AD0). You see it stop, then lunge if you come near.
   Runs every frame it is in action 1, step 6 (the pause), piece 1 (row 1 of D_00249D68, zombie_step_pairs_f2.c).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_PauseTick(ActorF2 *a) {
    s16 left;

    left = a->timer0 - 1; /* the hold before it may attack (one second), stopping at 0 */
    a->timer0 = left;
    if (left <= 0) {
        a->timer0 = 0;
    }
    left = a->timer1 - 1; /* the pause itself (2 to 5 seconds) */
    a->timer1 = left;
    if (left < 0) {
        Enemy_EndAction(a);
        return;
    }
    /* after the hold, at the end of each loop of its motion: grab or attack when it may and the target is close */
    if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) == 2 && a->timer0 <= 0) {
        f2_func_00687AD0(a);
    }
}

/* Action 2, step 8, a File 2 zombie's placed grab (the grab from its set's place): it is carried along with the
   player it holds and carries enemy flag 0x2000. When the player breaks free (leaves their being-held motion 0xB0)
   during pieces 2 to 4 it hops back to its place (action 2, step 7); else it runs its current piece
   (gZombiePlacedGrabPieces): 0 Zombie_PlacedGrabStart, 1 Zombie_PlacedGrabWait, 2 Zombie_PlacedGrabHold, 3
   Zombie_HoldAtPlace, 4 Zombie_FinishGrab, 5 Zombie_CollapseWithShift. The severed arms' SeveredArms_HoldStep works
   the same way. You see it hold you where it stands.
   Runs every frame it is in action 2, step 8.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_PlacedGrab(ActorF2 *a) {
    ActorF2 *target = a->target;

    a->moveFlags = 0x2C; /* it is carried along with the player it holds (0x20), nothing hits it, its motion moves it */
    a->enemyFlags |= 0x2000; /* enemy flag 0x2000 while it holds someone (not known yet) */
    a->unkC9E = 1; /* its animation does not move it this frame */
    /* the player broke free (no longer in their being-held motion, 0xB0) during pieces 2 to 4: hop back to its
       place (action 2, step 7) */
    if (target->motionKind != 0xB0 && a->act[2] > 1 && a->act[2] < 5) {
        Enemy_EnterAction(a, 2, 7);
        a->enemyFlags &= ~0x2000;
    } else {
        gZombiePlacedGrabPieces[a->act[2]](a);
    }
}

/* The end of a File 2 zombie's placed grab: it plays its motion out, out of reach; then it tells the player it lets
   go (answer 2), goes hidden (action 5, step 17, Zombie_StayHidden), holds no one, notes its hidden step (17) and
   tells the other players (event 0x32). You see it let you go and vanish.
   Runs every frame it is in action 2, step 8 (Zombie_PlacedGrab), piece 4.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_FinishGrab(ActorF2 *a) {
    ActorF2 *target;
    u32 flags;

    target = a->target;
    a->unkC9E = 0; /* its animation moves it again */
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) == 1) { /* 1: the motion has ended */
        target->unkB36 = 2; /* tell the player: let go */
        Enemy_EnterAction(a, 5, 0x11); /* hidden (action 5, step 17, Zombie_StayHidden) */
        flags = a->enemyFlags;
        a->enemyFlags = flags & ~0x2000; /* it holds no one */
        a->unkC48 = 0x11; /* its hidden-step byte: step 17 */
        Enemy_SendChangedMessage(a, 0x32, flags); /* (online) tell the others (event 0x32) */
    }
}

/* A File 2 zombie at a door checks it again each frame: opened by the room's flags or a kind 2 door, it walks through
   (piece 3, Zombie_OpenDoorWalkStart); shut by the room's flags or an ordinary door (2, 3, 4), it waits at it (piece 6,
   Zombie_WaitForDoorB); with no such door or a kind 1 door it keeps checking. Door states are listed in
   zombie_enemy45_f2.c's top comment.
   Runs every frame it is in action 7, step 0 or 3 (Zombie_GoThroughDoor), piece 13.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_DoorRecheck(ActorF2 *a) {
    a->moveFlags = 5;
    Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
    switch (Switch_GetStatus(a->doorId)) {
    case 1: /* opened by the room's flags */
    case 6: /* a kind 2 door */
        a->act[2] = 3; /* piece 3, Zombie_OpenDoorWalkStart: walk through */
        break;
    case 2: /* shut by the room's flags */
    case 3:
    case 4: /* an ordinary door */
        a->act[2] = 6; /* piece 6, Zombie_WaitForDoorB: wait at it */
        break;
    case 0: /* no such door */
    case 5: /* a kind 1 door: keep checking */
    default:
        break;
    }
}

/* A File 2 zombie starts opening a door: it starts motion 0 (File 1's copy uses motion 4, its door-push; the code does
   not show why File 2 differs), marks itself as walking (unkC37) and goes on to the next piece
   (Zombie_TurnToDoorFacing).
   Runs once, as piece 0 of action 7, step 1 (Zombie_OpenDoor).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_OpenDoorStart(Thing *t) {
    t->act[2]++; /* on to the next piece */
    Zombie_SetMotionBlend(t, 0, 0);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    t->unkC37 = 1;
}

/* Sends a File 2 zombie through a door into another room: its set moves on along its route list, the other players
   are told (message 0x23) where it comes out, with one of eight offsets at random, and it waits by the door
   (action 7, step 2, Zombie_DoorDelay). It also reads the first point of route node `node` into pt, which nothing
   uses afterwards.
   Called by Zombie_OpenDoorLeave and Zombie_LeaveByDoor.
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
    Enemy_PickRoutePoint(&pt, node, (s8)((ActorAltF2 *)a)->unk1E2); /* read into pt, which nothing uses afterwards */
    EnemySet_MoveThroughLinkAndTell(a, rec, 0x23, /* 0x23: the message for a move by door */
                                                                                (s16)(random_number(1) & 7));
    Enemy_EnterAction(a, 7, 2);
}

#pragma push
#pragma opt_propagation off
/* Clears a File 2 zombie's turned-bone angles: its switch byte (0xD04) and the nine numbers from 0xCF2 to 0xD03,
   laid out as Zombie_ResetHeadLook's block (which bones they turn is not known yet), so its body is no longer bent
   by them.
   Called by Zombie_SetMotionBlend and Zombie_SetMotionFromFrame whenever a motion blends in, and by the test step
   Zombie_HeadTurnTestStep. match: opt_propagation off (the #pragma above); with it on, the stores would use a register
   holding 0 instead of z.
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
