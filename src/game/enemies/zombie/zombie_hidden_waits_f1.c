/* FILE 1 ONLY | game > enemies > zombie > zombie_hidden_waits_f1.c */
/* Zombie (type 1), File 1 only: action 5, where the zombie waits hidden (the hide-then functions,
   Zombie_WaitForRelease),
   reappears (Zombie_Reappear, Zombie_ShrinkAndRelocate), fades out (Zombie_FadeOutBody), or drops in
   (Zombie_DropOnFlag, Zombie_DropToFloor) once its enemy set releases it.

   Most steps here follow one pattern: the zombie waits (hidden or in view) until its enemy set is released (a room
   script lets the set in: gEnemySets[set].released), then waits the set's seconds (startDelay), then comes into
   play. Nothing can hit it while it waits.

   When the game runs them: each piece runs every frame the zombie is in it. Times: a count set as N x 0x3C (60) /
   gFrameStep is N seconds (gFrameStep is 2 in normal play, which runs 30 frames a second); a plain count lowered by
   1 a frame counts 30 a second. Distances are game units; angles 0x10000 a full turn. Event flags are switches the
   game keeps for the story (bank 6 of the world's flags, by number).

   The "Runs every frame it is in" lines give each function's place in the enemy's tables: act[0] is the action,
   act[1] the step of that action, act[2] the piece of that step (docs/GLOSSARY.md, "action"; docs/enemies/zombie.md
   lists them in words). Steps and pieces are numbered from 0.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "vu0.h"
#include "enemy_ai.h"
#include "game_enemies_types.h"
#include "game_enemies_zombie_types.h"
#include "player_movement.h"
#include "giant_spider_f1_decls.h"
#include "avatar_scene_f1_decls.h"
#include "enums/act_zombie.h"

/* Whether story event flag `id` is on: always looked up in bank 6 of the world's flags, with the number cut to one
   byte (0 to 255), word id / 32, switch id % 32. The hidden steps below use it to wait for a story moment.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
static inline s32 EvFlag_IsSet(s32 id) {
    u8 flag = id;
    u32 word = gWorldState.flagBanks[6][flag >> 5];

    return (word & (1U << (flag & 0x1F))) != 0;
}

f32 Angle_Sin16(s16 a);

extern f32 gEnemySpeedsColumn1[];
void Enemy_UpdateChaseGoal(Thing *t, s32 restart);
s32 Zombie_CanChaseTarget(Thing *t);
s32 Zombie_ChooseActionByTargetHeight(Thing *t);
void Enemy_EndAction(Thing *t);

/* The wait at 0xC and the goal at 0xC44, which thing.h has as bytes. */
typedef struct {
    u8 pad0[0xC];
    s16 wait;
    u8 padE[0xC44 - 0xE];
    f32 goal[3];
} ChaseView;
extern Row60W D_0071A040[];
extern Row60W D_0071A044[];
extern Row60W D_0071A048[];
void Enemy_ResetColour(Thing *t);
extern Row60 D_0071A054[];
extern Row60 D_0071A073[];
extern Row60S D_0071A06E[];

/* Moves a zombie 5 units a frame straight toward a point, on the flat (its height is left alone), unless it is
   already within `threshold` units of it.
   Called by Zombie_GoToTargetNodeLoop, Zombie_GoToTargetNodeProbe and Zombie_GoToTargetNodeTurn.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_StepTowardPoint(Thing *t, f32 *goal, f32 threshold) {
    f32 dx;
    f32 dz;
    s16 angle;

    dx = goal[0] - t->pos[0];
    dz = goal[2] - t->pos[2];
    if (!(Math_SafeSqrt(dx * dx + dz * dz) < threshold)) {
        angle = Geom_HeadingTo(t->pos, goal);
        t->pos[0] += 5.0f * Angle_Sin16(angle);
        t->pos[2] += 5.0f * Angle_Cos16(angle);
    }
}

/* A File 1 zombie walks after its target: it walks at its set's walk speed toward its chase goal, turning at a
   quarter of its usual speed. Once its hold (the wait at 0xC) is over it grabs or attacks when it may and the target
   is close. With no target left it idles (action 1, step 0); on a slope it takes the slope chase (step 7 up, 8 down);
   on flat floor it walks on until its walk time (timer1) is up, then ends the action. You see it come after you.
   Runs every frame it is in action 1, step 31 (gZombieWalkAfterTargetPieces, in File 1's main program), piece 1.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ChaseGoalThenChooseStep(Thing *t) {
    ChaseView *v = (ChaseView *)t;

    /* walk at its set's walk speed, turning toward its goal at a quarter of its usual turn speed */
    Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeedsColumn1[t->speedRow * 3]);
    Enemy_UpdateChaseGoal(t, 1);
    Enemy_TurnTowardPoint(t, v->goal, t->turnSpeed / 4);
    if (v->wait <= 0) { /* its hold (the wait at 0xC) is over: it may grab or attack its target now */
        if (Zombie_CanChaseTarget(t) != 0 &&
            Zombie_ChooseActionByTargetHeight(t) != 0) {
            return;
        }
    } else { /* count the hold down */
        if (--v->wait <= 0) {
            v->wait = 0;
        }
    }
    if (!(t->enemyFlags & 0x800)) { /* no target left: idle */
        Enemy_EnterAction(t, 1, 0); /* to Zombie_Idle */
    } else if (t->unkD45 == 1) {
        Enemy_EnterAction(t, 1, 7); /* to Zombie_ChaseSlopePlus */
    } else if (t->unkD45 == -1) {
        Enemy_EnterAction(t, 1, 8); /* to Zombie_ChaseSlopeMinus */
    } else { /* on flat floor: walk on until its walk time (timer1) is up */
        if (--t->timer1 <= 0) {
            Enemy_EndAction(t);
        }
    }
}

/* A dead File 1 zombie comes back elsewhere: it lies down (motion 0x32, or 0x33 when it fell the other way) and
   forgets its targets, shrinks in height by 0.02 a frame until it is gone, then, hidden, it gets full health and its
   size back and is put at one of four places at random (D_006E3F30); 2 frames later it shows itself standing and
   idles. You see the body sink away and a zombie appear somewhere else.
   Runs every frame it is in action 4 (Zombie_Downed), step 7 (Zombie_SetWait sends a dead zombie here).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_ShrinkAndRelocate(Thing *t) {
    f32 scale;
    CrowdPlace *place;

    gEnemySets[t->set].dead &= 0xF7; /* its set's tint mark (bit 8) off */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    switch (t->act[2]) {
    case 0: /* pieces 0 and 1: lie down (0x32, or 0x33 for the other pose) and forget its targets, then piece 5 */
        t->act[2] = 5;
        Zombie_SetMotionBlend(t, 0x32, 0);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        Enemy_ForgetTargets(t);
        break;
    case 1:
        t->act[2] = 5;
        Zombie_SetMotionBlend(t, 0x33, 0);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        Enemy_ForgetTargets(t);
        break;
    case 5: /* piece 5: shrink in height by 0.02 a frame (D_00239E78); at 0.01 (D_00239CCC) of its size it is gone */
        t->scale[1] -= D_00239E78;
        if (t->scale[1] <= D_00239CCC) {
            t->act[2]++; /* on to the next piece */
            t->visible = 0; /* not drawn */
            t->hp = t->maxHp; /* full health */
            scale = Enemy_GetScale(t); /* its kind's size again */
            t->scale[2] = scale;
            t->scale[1] = scale;
            t->scale[0] = scale;
            /* one of four places at random, from the list in D_006E3F30 */
            place = D_006E3F30[0] + (random_number(1) & 3);
            *(Vec3 *)t->pos = *(Vec3 *)place->pos;
            t->timer0 = 2; /* 2 frames hidden before it shows */
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
        break;
    case 6: /* piece 6: after the 2 frames, show it standing and idle */
        if (--t->timer0 < 0) {
            t->visible = 1; /* drawn */
            t->posture = 0;
            Enemy_EnterAction(t, 1, 0); /* to Zombie_Idle */
        }
        break;
    }
}

/* A File 1 kind 6 zombie that went down comes back: hidden and standing at its enemy set's place, it waits until,
   on the machine that runs it, its set's timer slot is free (gEnemySetTimer 0xFF; the get-up steps free it too);
   then it is shown at full health and stands at its set's place again (action 1, step 24,
   Zombie_StandAtPlacement). Nothing can hit it while it waits.
   Runs every frame it is in action 4 (Zombie_Downed), step 8 (Zombie_EnterDown sends kind 6 here).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_Reappear(Thing *t) {
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    gEnemySets[t->set].dead &= 0xF7; /* its set's tint mark (bit 8) off */
    switch (t->act[2]) {
    case 0: /* piece 0: hidden, standing, at its set's place (D_0071A040 to D_0071A048: the set's x, y and z) */
        t->act[2]++; /* on to the next piece */
        t->posture = 0;
        t->visible = 0; /* not drawn */
        Enemy_ForgetTargets(t);
        Zombie_SetMotionBlend(t, 0, 0);
        t->pos[0] = D_0071A040[t->set].v;
        t->pos[1] = D_0071A044[t->set].v;
        t->pos[2] = D_0071A048[t->set].v;
        break;
    case 1: /* piece 1: on the machine that runs it, when its set's timer slot is free (0xFF): back, at full health */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
        if (Enemy_IsRunByThisMachine(t)) {
            if (gEnemySetTimer[t->set] == 0xFF) {
                gEnemySets[t->set].dead = 0;
                t->hp = t->maxHp;
                t->visible = 1; /* drawn */
                t->knockDown = 0;
                Enemy_EnterAction(t, 1, 0x18); /* stand at its set's place (step 24, Zombie_StandAtPlacement) */
            }
        }
        break;
    case 5: /* piece 5 (set by other code): back to piece 1, hidden */
        t->act[2] = 1;
        t->visible = 0; /* not drawn */
        break;
    }
}

/* A File 1 kind 9 zombie that went down fades away: it lies (motion 0x33) for 20 frames (two thirds of a second),
   forgetting its targets; then its colour drops by 8 a frame (out of 255, about a second) until it is gone, it is
   hidden, its colour is reset for later (Enemy_ResetColour), and it stays hidden. Nothing can hit it. You see the
   body fade out.
   Runs every frame it is in action 4 (Zombie_Downed), step 9 (Zombie_EnterDown sends kind 9 here).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_FadeOutBody(Thing *t) {
    u8 c;

    t->moveFlags = 4; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 8; /* flag 8 (not known yet) */
    gEnemySets[t->set].dead &= 0xF7; /* its set's tint mark (bit 8) off */
    switch (t->act[2]) {
    case 0: /* piece 0: lie (0x33), forgetting its targets, for 20 frames (two thirds of a second) */
        t->act[2]++; /* on to the next piece */
        t->timer1 = 0x14;
        Enemy_ForgetTargets(t);
        Zombie_SetMotionBlend(t, 0x33, 0);
        break;
    case 1: /* piece 1: held still until the 20 frames are up */
        if (--t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
        break;
    case 2: /* piece 2: its colour drops 8 a frame (out of 255, about a second); at nothing, hidden and colour reset */
        if (t->color[0] < 8) {
            t->color[0] = 0;
            t->act[2]++; /* on to the next piece */
            t->visible = 0; /* not drawn */
            Enemy_ResetColour(t);
        } else {
            t->color[0] -= 8;
        }
        c = t->color[0];
        t->color[2] = c;
        t->color[1] = c;
        t->color[3] = c;
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
        break;
    case 3: /* piece 3: gone; it stays hidden */
        t->visible = 0; /* not drawn */
        break;
    case 5: /* piece 5 (set by other code): straight to gone */
        t->act[2] = 3;
        t->visible = 0; /* not drawn */
        Zombie_SetMotionBlend(t, 0x33, 0);
        break;
    }
}

/* A hidden File 1 zombie that will come in by a door: it takes its enemy set's door to come in by and a walk-in time
   (from bytes of its set), stays hidden until the set is released, waits the set's seconds (the other players are
   told), then comes in by the door linked to its room (action 7, step 6, Zombie_ComeInLinkedDoor). You see it come
   through the door.
   Runs every frame it is in action 5 (Zombie_RunSpecialStep), step 2.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_WaitThenEnterByDoor(Thing *t) {
    s16 secs;

    t->moveFlags = 5; /* walls do not stop it, nothing can hit it */
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->enemyFlags |= 8; /* flag 8 (not known yet) */
    switch (t->act[2]) {
    case 0: /* piece 0: hidden; its set's door to come in by (byte 0x43 into 0x24, D_0071A073 into D_0071A054) and
               its walk-in time row (startDelay % 8 into the set's halfword at 0x3E, D_0071A06E) */
        t->act[2]++; /* on to the next piece */
        t->posture = 0;
        t->visible = 0; /* not drawn */
        D_0071A054[t->set].v = D_0071A073[t->set].v;
        D_0071A06E[t->set].v = gEnemySets[t->set].startDelay % 8;
        Zombie_SetMotionBlend(t, 0, 0);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1: /* piece 1: hidden until released; then the set's seconds, and the others are told (event 0x1E) */
        t->visible = 0; /* not drawn */
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            secs = gEnemySets[t->set].startDelay;
            t->timer1 = secs * 0x3C / gFrameStep;
            Enemy_ClearAndSendEvent(t, 1);
        }
        break;
    case 2: /* piece 2: when the wait is over, come in by the linked door (action 7, step 6) */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            Enemy_EnterAction(t, 7, 6); /* to Zombie_ComeInLinkedDoor */
        }
        break;
    }
}

/* A File 1 zombie waits at a door: it stands at the spot of its set's door (door number in set byte 0x43), facing in,
   in its door-wait motion 0x57, until its set is released; then it waits the set's seconds (the other players are
   told), is put at the door's spot again, and plays its come-in motion (0x5B or 0x5C, by the door request it gets
   there; with none it plays out the motion it has). When that ends it can be hit again and picks its next move.
   Nothing can hit it until then. You see a zombie at the door, then it comes in.
   Runs every frame it is in action 5 (Zombie_RunSpecialStep), step 3.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_WaitForRelease(Thing *t) {
    t->moveFlags = 5; /* walls do not stop it, nothing can hit it */
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->enemyFlags |= 8; /* flag 8 (not known yet) */
    switch (t->act[2]) {
    case 0: /* piece 0: at its set's door's spot (door number byte 0x43), facing in, in its door-wait motion 0x57 */
        t->act[2]++; /* on to the next piece */
        t->posture = 0;
        Char_StartDoorOrPose(
            1, gEnemySets[t->set].unk43a, (struct DrawObjFull *)t);
        t->rot[1] = t->standHeading;
        *(Vec3 *)t->pos = *(Vec3 *)t->standPos;
        Zombie_SetMotionBlend(t, 0x57, 0);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1: /* piece 1: wait there until released; then the set's seconds, and the others are told (event 0x1E) */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            t->timer1 = (s16)gEnemySets[t->set].startDelay * 60 / gFrameStep;
            Enemy_ClearAndSendEvent(t, 1);
        }
        break;
    case 2: /* piece 2: when the wait is over, put it at the door's spot again; the door request it gets there (door
               actions 1, 3, 5 or 2, 4, 6) picks its come-in motion, 0x5B or 0x5C */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 > 0) {
            return;
        }
        t->act[2]++; /* on to the next piece */
        t->doorPending = 0;
        t->doorAction = 0;
        Char_StartDoorOrPose(
            1, gEnemySets[t->set].unk43a, (struct DrawObjFull *)t);
        t->rot[1] = t->standHeading;
        *(Vec3 *)t->pos = *(Vec3 *)t->standPos;
        if (t->doorPending == 0) { /* no door request: it plays out the motion it has */
            return;
        }
        switch (t->doorAction) {
        case 1:
        case 3:
        case 5:
            Zombie_SetMotionBlend(t, 0x5B, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            return;
        case 2:
        case 4:
        case 6:
            Zombie_SetMotionBlend(t, 0x5C, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
            return;
        }
        break;
    case 3: /* piece 3: when its motion ends it can be hit again (noHitTimer 0) and picks its next move */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            t->noHitTimer = 0;
            Enemy_SaveOldActionAndEnd(t);
        }
        return;
    }
}


/* A File 1 zombie holds the first frame of its motion 0x3B (speed 0) until its enemy set is released, then the set's
   seconds more (the other players are told); then it plays the motion out, turns half round, stands (motion 0) and
   picks its next move (Enemy_SaveOldActionAndEnd). Nothing can hit it while it waits.
   Runs every frame it is in action 5 (Zombie_RunSpecialStep), step 8.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_HoldUntilReleased(Thing *t) {
    t->moveFlags = 5; /* walls do not stop it, nothing can hit it */
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x209; /* players' aim skips it (1), partners too (0x200); flag 8 is not known yet */
    /* File 1 sets them up again before looking at the step. */
    t->moveFlags = 5;
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0: /* piece 0: posture 4 (not known yet), motion 0x3B */
        t->act[2]++; /* on to the next piece */
        t->posture = 4;
        Zombie_SetMotionBlend(t, 0x3B, 0);
        break;
    case 1: /* piece 1: held on the motion's first frame until released; then the set's seconds; the others told */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            t->timer1 = (s16)gEnemySets[t->set].startDelay * 60 / gFrameStep;
            Enemy_ClearAndSendEvent(t, 0);
        }
        break;
    case 2: /* piece 2: still held until the wait is over */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
        if (--t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
        }
        break;
    case 3: /* piece 3: play the motion out, then turn half round, stand and pick its next move */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            t->rot[1] += -0x8000; /* half a turn */
            Zombie_SetMotion(t, 0, 0);
            Enemy_SaveOldActionAndEnd(t);
        }
        break;
    }
}

/* A File 1 zombie that falls into the room: it stands (motion 0) until its enemy set is released, waits the set's
   seconds (the other players are told), then plays its fall in (motion 0x56) and its landing (0x24) and gets up
   (action 4, step 12, Zombie_GetUpBlend). Enemy flag 8 (not known yet) is cleared once it is released. You see it
   tumble in and rise.
   Runs every frame it is in action 5 (Zombie_RunSpecialStep), step 10.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_WaitThenFallIn(Thing *t) {
    s16 secs;

    t->moveFlags = 5;
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0: /* piece 0: standing (motion 0) */
        t->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(t, 0, 0);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1: /* piece 1: until released; then the set's seconds, and the others are told (event 0x1E) */
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            secs = gEnemySets[t->set].startDelay;
            t->timer1 = secs * 0x3C / gFrameStep;
            Enemy_ClearAndSendEvent(t, 1);
        }
        break;
    case 2: /* piece 2: flag 8 off; when the wait is over, motion 0x56 (its fall in) */
        t->enemyFlags &= ~8;
        if (--t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
            Zombie_SetMotionBlend(t, 0x56, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 3: /* piece 3: then motion 0x24 (its landing) */
        t->enemyFlags &= ~8;
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            t->act[2]++; /* on to the next piece */
            Zombie_SetMotionBlend(t, 0x24, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 4: /* piece 4: then it gets up (action 4, step 12, Zombie_GetUpBlend) */
        t->enemyFlags &= ~8;
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            Enemy_EnterAction(t, 4, 0xC);
        }
        break;
    }
}

/* A File 1 zombie shown in view plays motion 0x57, then 0x58 at params[7] / 10 times normal speed, until its enemy
   set is released; after the set's seconds (the other players are told) it sets its story event flag (params[5]; 0
   for none) and plays motion 0x68, then gets up and goes on (action 4, step 12, Zombie_GetUpBlend). It does not
   leave, despite the name. Nothing can hit it until then.
   Runs every frame it is in action 5 (Zombie_RunSpecialStep), step 11.
   Name: worked out from what it does (an older reading; the code shows it sets the flag and gets up).
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_SetFlagAndLeave(Thing *t) {
    s32 id;
    u8 flag;

    t->moveFlags = 5; /* walls do not stop it, nothing can hit it */
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x209; /* players' aim skips it (1), partners too (0x200); flag 8 is not known yet */
    switch (t->act[2]) {
    case 0: /* piece 0: shown, motion 0x57 */
        t->act[2]++; /* on to the next piece */
        t->visible = 1; /* drawn */
        Zombie_SetMotionBlend(t, 0x57, 0);
        break;
    case 1: /* piece 1: then motion 0x58 */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            Zombie_SetMotionBlend(t, 0x58, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 2: /* piece 2: 0x58 at params[7] / 10 times normal speed until released; then the set's seconds */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, (u32)t->params[7] / 10.0f);
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            t->timer1 = (s16)gEnemySets[t->set].startDelay * 60 / gFrameStep;
            Enemy_ClearAndSendEvent(t, 1);
        }
        break;
    case 3: /* piece 3: when the wait is over, set its event flag (params[5]; 0 for none) and start motion 0x68 */
        t->enemyFlags &= ~8;
        Actor_AdvanceMotionTracks((DrawObjFull *)t, (u32)t->params[7] / 10.0f);
        if (--t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
            id = t->params[5];
            if (id != 0) {
                flag = id;
                if (!EvFlag_IsSet(flag)) {
                    EvFlag_PutAsOurs(flag, 1);
                }
            }
            Zombie_SetMotionBlend(t, 0x68, 0);
        }
        break;
    case 4: /* pieces 4 and 5 (and 6): when 0x68 ends, get up (action 4, step 12) */
        t->act[2]++; /* on to the next piece */
        /* fall through */
    case 5:
        t->enemyFlags &= ~8;
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Enemy_EnterAction(
                t, 4, 0xC);
        }
        break;
    case 6:
        t->enemyFlags &= ~8;
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Enemy_EnterAction(
                t, 4, 0xC);
        }
        break;
    }
}


/* A hidden File 1 zombie: as soon as its enemy set is released it is shown (the other players are told), it waits
   the set's seconds, then walks (motion 8) for params[5] x 10 frames (a third of a second each at 30 a second) and
   ends the action (Enemy_EndAction picks what its kind does next). You see it appear, then set off.
   Runs every frame it is in action 5 (Zombie_RunSpecialStep), step 14.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_AppearAfterDelay(Thing *t) {
    s16 secs;

    t->moveFlags = 5;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->noFloor = 1; /* it is not put on the floor */
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0: /* piece 0: hidden, in motion 1 */
        t->act[2]++; /* on to the next piece */
        t->visible = 0; /* not drawn */
        Zombie_SetMotionBlend(t, 1, 0);
        break;
    case 1: /* piece 1: when released, shown at once; then the set's seconds, and the others are told */
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            t->visible = 1; /* drawn */
            secs = gEnemySets[t->set].startDelay;
            t->timer1 = secs * 0x3C / gFrameStep;
            Enemy_ClearAndSendEvent(t, 1);
        }
        break;
    case 2: /* piece 2: when the wait is over, walk (motion 8) for params[5] x 10 frames (a third of a second each) */
        if (--t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
            t->timer1 = t->params[5] * 0xA;
            Zombie_SetMotionBlend(t, 8, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 3:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            Enemy_EndAction(t);
        }
        break;
    }
}

/* A hidden File 1 zombie: after its enemy set is released and the set's seconds pass, it is shown walking (motion
   0xA) for four plays of the walk, then goes to action 4, step 12 (Zombie_GetUpBlend, which ends by idling). You see
   it walk into view.
   Runs every frame it is in action 5 (Zombie_RunSpecialStep), step 18.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_HideThenWalkIn(Thing *t) {
    s16 secs;

    t->moveFlags = 5;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0: /* piece 0: hidden until released; then the set's seconds, and the others are told */
        t->visible = 0; /* not drawn */
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            secs = gEnemySets[t->set].startDelay;
            t->timer1 = secs * 0x3C / gFrameStep;
            Enemy_ClearAndSendEvent(t, 1);
        }
        break;
    case 1: /* piece 1: when the wait is over, shown walking (motion 0xA) four times */
        if (--t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
            t->timer1 = 4;
            t->visible = 1; /* drawn */
            Zombie_SetMotionBlend(t, 0xA, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            if (--t->timer1 <= 0) {
                Enemy_EnterAction(t, 4, 0xC);
            }
        }
        break;
    }
}

/* A hidden File 1 zombie: after its enemy set is released and the set's seconds pass, it is shown and picks its
   first step for its kind (Enemy_SaveOldActionAndEnd). You see it appear where it stands.
   Runs every frame it is in action 5 (Zombie_RunSpecialStep), step 19.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_HideThenShowAndChoose(Thing *t) {
    s16 secs;

    t->visible = 0; /* not drawn */
    t->moveFlags = 5;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->noFloor = 1; /* it is not put on the floor */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0:
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            secs = gEnemySets[t->set].startDelay;
            t->timer1 = secs * 0x3C / gFrameStep;
            Enemy_ClearAndSendEvent(t, 0);
        }
        break;
    case 1:
        if (--t->timer1 <= 0) {
            t->visible = 1; /* drawn */
            Enemy_SaveOldActionAndEnd(t);
        }
        break;
    }
}

/* A hidden File 1 zombie: after its enemy set is released and the set's seconds pass, it is shown getting up (motion
   0x36, then 0x68) and goes to action 4, step 12 (Zombie_GetUpBlend). You see a body on the floor rise.
   Runs every frame it is in action 5 (Zombie_RunSpecialStep), step 20.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_HideThenGetUp(Thing *t) {
    s16 secs;

    t->moveFlags = 5;
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0: /* piece 0: hidden until released; then the set's seconds, and the others are told */
        t->visible = 0; /* not drawn */
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            secs = gEnemySets[t->set].startDelay;
            t->timer1 = secs * 0x3C / gFrameStep;
            Enemy_ClearAndSendEvent(t, 1);
        }
        break;
    case 1: /* piece 1: when the wait is over, shown in its get-up motion 0x36 */
        if (--t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
            t->visible = 1; /* drawn */
            Zombie_SetMotionBlend(t, 0x36, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 2: /* piece 2: then motion 0x68; piece 3: when that ends, action 4, step 12 */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            t->act[2]++; /* on to the next piece */
            Zombie_SetMotionBlend(t, 0x68, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 3:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            Enemy_EnterAction(t, 4, 0xC);
        }
        break;
    }
}

/* A hidden File 1 zombie: after its enemy set is released and the set's seconds pass, it is shown and plays, in turn,
   motion 0x36 (getting up), 8 (its walk), 0x57 and 0x58 (held for params[6] seconds); then it sets its story event
   flag (params[5]), plays 0x68, tells the other players and gets up (action 4, step 12, Zombie_GetUpBlend).
   Runs every frame it is in action 5 (Zombie_RunSpecialStep), step 21.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_RunMotionChain(Thing *t) {
    u8 flag;
    u32 word;

    t->moveFlags = 5;
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0: /* piece 0: hidden (not walking) until released; then the set's seconds */
        t->visible = 0; /* not drawn */
        t->unkC37 = 0;
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            t->timer1 = (s16)gEnemySets[t->set].startDelay * 60 / gFrameStep;
        }
        break;
    case 1: /* piece 1: when the wait is over, shown in its get-up motion 0x36 */
        if (--t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
            t->visible = 1; /* drawn */
            Zombie_SetMotionBlend(t, 0x36, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 2: /* piece 2: then its walk, motion 8 */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            t->act[2]++; /* on to the next piece */
            Zombie_SetMotionBlend(t, 8, 0);
        }
        break;
    case 3: /* piece 3: then motion 0x57 */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            Zombie_SetMotionBlend(t, 0x57, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 4: /* piece 4: then motion 0x58, held for params[6] seconds */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            t->act[2]++; /* on to the next piece */
            t->timer1 = t->params[6] * 60 / gFrameStep;
            Zombie_SetMotionBlend(t, 0x58, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 5: /* piece 5: when that is over, set its event flag (params[5]) and start motion 0x68. Code note: the flag
               test is written out here, as in the original, instead of EvFlag_IsSet. */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
            flag = t->params[5];
            word = gWorldState.flagBanks[6][flag >> 5];
            if (!(word & (1U << (flag & 0x1F)))) {
                EvFlag_PutAsOurs(flag, 1);
            }
            Zombie_SetMotionBlend(t, 0x68, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 6: /* piece 6: when 0x68 ends, tell the others and get up (action 4, step 12) */
        t->enemyFlags &= ~8;
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            Enemy_ClearAndSendEvent(t, 0);
            Enemy_EnterAction(
                t, 4, 0xC);
        }
        break;
    }
}


/* A hidden File 1 zombie: after its enemy set is released and the set's seconds pass, it is shown walking (motion 8)
   for params[5] x 10 frames (a third of a second each at 30 a second; a plain count lowered by 1 a frame), then picks
   its first step for its kind (Enemy_SaveOldActionAndEnd). You see it walk into view.
   Runs every frame it is in action 5 (Zombie_RunSpecialStep), step 25.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_HideThenWalkForAWhile(Thing *t) {
    s16 secs;

    t->moveFlags = 5;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->noFloor = 1; /* it is not put on the floor */
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0: /* piece 0: hidden, standing */
        t->act[2]++; /* on to the next piece */
        t->visible = 0; /* not drawn */
        t->posture = 0;
        Zombie_SetMotionBlend(t, 0, 0);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1: /* piece 1: until released; then the set's seconds, and the others are told */
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            secs = gEnemySets[t->set].startDelay;
            t->timer1 = secs * 0x3C / gFrameStep;
            Enemy_ClearAndSendEvent(t, 1);
        }
        break;
    case 2: /* piece 2: when the wait is over, shown walking for params[5] x 10 frames (a third of a second each) */
        if (--t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
            t->visible = 1; /* drawn */
            t->timer1 = t->params[5] * 0xA;
            Zombie_SetMotionBlend(t, 8, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 3:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            Enemy_SaveOldActionAndEnd(t);
        }
        break;
    }
}

/* A hidden File 1 zombie: when its enemy set is released it is shown walking (one of four motions, D_0023AE18, by
   params[7]) to route node params[6], turning toward it; within 50 units of it it is hidden again for good. When its
   story event flag (params[5]) is already on, it skips all of it and stays hidden. You see a zombie cross the room
   and vanish.
   Runs every frame it is in action 5 (Zombie_RunSpecialStep), step 27.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_WalkToRoutePoint(Thing *t) {
    f32 dx;
    f32 dz;
    RouteMotions motions = D_0023AE18;

    t->moveFlags = 5;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->noFloor = 1; /* it is not put on the floor */
    t->enemyFlags |= 8;
    switch (t->act[2]) {
    case 0: /* piece 0: hidden; its event flag (params[5]) already on skips it all (piece 2); else, when released,
               shown walking to route node params[6] in one of four motions (D_0023AE18, by params[7]) */
        t->visible = 0; /* not drawn */
        if (t->params[5] != 0 && EvFlag_IsSet(t->params[5])) {
            t->act[2] = 2;
            break;
        }
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            t->visible = 1; /* drawn */
            Nav_GetNodePos((f32 *)t->goalPos, t->params[6]);
            Zombie_SetMotionBlend(t, motions.id[t->params[7] & 3], 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 1: /* piece 1: walk, turning toward the point, until within 50 units of it */
        Enemy_TurnTowardPoint(t, (f32 *)t->goalPos, t->turnSpeed);
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        dx = ((f32 *)t->goalPos)[0] - t->pos[0];
        dz = ((f32 *)t->goalPos)[2] - t->pos[2];
        if (Math_SafeSqrt(dx * dx + dz * dz) <= 50.0f) {
            t->act[2]++; /* on to the next piece */
        }
        break;
    case 2: /* piece 2: hidden again, for good */
        t->visible = 0; /* not drawn */
        break;
    }
}


/* A File 1 zombie that drops from above: when its enemy set is released it is shown (motion 0x58) and waits for its
   story event flag (params[5]); then it starts its fall (motion 0x68 at 2.5 times speed) and from frame 54 falls for
   params[6] seconds, drifting 20 units forward a frame, its fall speed growing by 1.8 a frame up to 300, and is then
   hidden for good. When the flag is already on, it skips all of it and stays hidden. You see it drop out of sight.
   Runs every frame it is in action 5 (Zombie_RunSpecialStep), step 28.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_DropOnFlag(Thing *t) {
    Vec3 step = D_006E5680; /* 20 units forward a frame, its drift as it falls */

    t->moveFlags = 5; /* walls do not stop it, nothing can hit it */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->noFloor = 1; /* it is not put on the floor */
    t->enemyFlags |= 8; /* flag 8 (not known yet) */
    switch (t->act[2]) {
    case 0: /* piece 0: hidden; its event flag (params[5]) already on skips it all (piece 4); else, when released,
               shown in motion 0x58 */
        t->visible = 0; /* not drawn */
        if (EvFlag_IsSet(t->params[5])) {
            t->act[2] = 4;
            break;
        }
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            t->visible = 1; /* drawn */
            Zombie_SetMotionBlend(t, 0x58, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 1: /* piece 1: wait in view for the flag, then motion 0x68, the start of its fall */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (EvFlag_IsSet(t->params[5])) {
            t->act[2]++; /* on to the next piece */
            Zombie_SetMotionBlend(t, 0x68, 0);
        }
        break;
    case 2: /* piece 2: 0x68 at 2.5 times normal speed; at frame 54 it falls for params[6] seconds, starting at 8
               units a frame down */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 2.5f);
        if (!(t->motionTracks[0].frame < 54.0f)) {
            t->act[2]++; /* on to the next piece */
            t->timer1 = t->params[6] * 60 / gFrameStep;
            t->accel[1] = -8.0f;
        }
        break;
    case 3: /* piece 3: the fall: down by its fall speed (no lower than -10000), the speed growing by 1.8 a frame
               (gPushLimitShare, used here as its gravity) up to 300 a frame, and 20 units forward a frame; the
               motion plays at 1.6 times speed (D_00239E74) up to frame 90; when the time is up it is hidden */
        t->pos[1] += t->accel[1];
        if (t->pos[1] <= (f32)-10000) {
            t->pos[1] = (f32)-10000;
        }
        t->accel[1] -= gPushLimitShare;
        if (t->accel[1] <= -300.0f) {
            t->accel[1] = -300.0f;
        }
        flvecRotY(&step.x, kTwoPi * (s32)(u16)t->rot[1] / 65536.0f);
        t->pos[0] += step.x;
        t->pos[2] += step.z;
        if (t->motionTracks[0].frame < 90.0f) {
            Actor_AdvanceMotionTracks((DrawObjFull *)t, D_00239E74);
        }
        if (--t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
            t->visible = 0; /* not drawn */
        }
        break;
    case 4: /* piece 4: gone; hidden for good */
        t->visible = 0; /* not drawn */
        break;
    }
}


/* A File 1 zombie that drops to the floor: once its enemy set is released it is shown at once, standing (motion 0),
   and waits in view for its story event flag (params[5]); then it walks (motion 8) for params[6] seconds, starts its
   drop (motion 0x24), leaves the edge at frame 40, falls (its speed growing by 4.5 a frame, up to 300) to the floor
   below, and lies there (motion 0x33). When the flag is already on, it skips all of it and stays hidden. You see it
   walk off a ledge and land.
   Runs every frame it is in action 5 (Zombie_RunSpecialStep), step 32.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_DropToFloor(Thing *t) {
    f32 floor;
    u8 kind;

    t->moveFlags = 5; /* walls do not stop it, nothing can hit it */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->enemyFlags |= 8; /* flag 8 (not known yet) */
    switch (t->act[2]) {
    case 0: /* piece 0: hidden; its event flag (params[5]) already on skips it all (piece 7); else, when released,
               shown standing (motion 0) at once */
        t->visible = 0; /* not drawn */
        if (EvFlag_IsSet(t->params[5])) {
            t->act[2] = 7;
            break;
        }
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            t->visible = 1; /* drawn */
            Zombie_SetMotionBlend(t, 0, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 1: /* piece 1: stand in view until the flag is on; then walk (motion 8) for params[6] seconds */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (EvFlag_IsSet(t->params[5])) {
            t->act[2]++; /* on to the next piece */
            t->timer1 = t->params[6] * 60 / gFrameStep;
            Zombie_SetMotionBlend(t, 8, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 2: /* piece 2: walk until the time is up, then motion 0x24 (its drop) */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            t->act[2]++; /* on to the next piece */
            Zombie_SetMotionBlend(t, 0x24, 0);
        }
        break;
    case 3: /* piece 3: at frame 40 of the drop it leaves the edge, starting at 12 units a frame down */
        t->noFloor = 1; /* it is not put on the floor */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (!(t->motionTracks[0].frame < 40.0f)) {
            t->act[2]++; /* on to the next piece */
            t->accel[1] = -12.0f;
        }
        break;
    case 4: /* piece 4: falls (the speed growing by 4.5 a frame, up to 300) until it reaches the floor below; the
               motion is held at frame 50 */
        t->noFloor = 1; /* it is not put on the floor */
        if (t->motionTracks[0].frame < 50.0f) {
            Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        }
        floor = Coll_GetFloorHeight(t->pos, &kind, 0xFF);
        t->pos[1] += t->accel[1];
        if (t->pos[1] <= floor) {
            t->act[2]++; /* on to the next piece */
            t->pos[1] = floor;
        }
        t->accel[1] -= 4.5f;
        if (t->accel[1] <= -300.0f) {
            t->accel[1] = -300.0f;
        }
        break;
    case 5: /* piece 5: landed: back on the floor; when the motion ends, it lies (motion 0x33) */
        t->noFloor = 0;
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            Zombie_SetMotionBlend(t, 0x33, 0);
            Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        }
        break;
    case 6: /* piece 6: it lies there, its motion playing on */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    case 7: /* piece 7: skipped: hidden for good */
        t->visible = 0; /* not drawn */
        break;
    }
}


/* A hidden File 1 zombie: after its enemy set is released and the set's seconds pass (the other players are told), it
   is shown and swipes at once (action 2, step 11, Zombie_Swipe). Until then nothing hits it and walls do not stop it.
   You see it lunge out of hiding.
   Runs every frame it is in action 5 (Zombie_RunSpecialStep), step 35.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Zombie_WaitThenAttackIn(Thing *t) {
    s16 secs;

    t->moveFlags = 0xD; /* walls do not stop it, nothing hits it, its motion moves it */
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x209; /* players' aim skips it (1), partners too (0x200); flag 8 is not known yet */
    switch (t->act[2]) {
    default:
        return;
    case 0:
        t->act[2]++; /* on to the next piece */
        /* fall through: piece 1 runs at once */
    case 1: /* hidden until released; then the set's seconds, and the others are told */
        t->visible = 0; /* not drawn */
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            secs = gEnemySets[t->set].startDelay;
            t->timer1 = secs * 0x3C / gFrameStep;
            Enemy_ClearAndSendEvent(t, 1);
        }
        break;
    case 2: /* shown, it swipes at once (action 2, step 11) */
        if (--t->timer1 <= 0) {
            t->visible = 1; /* drawn */
            t->act[0] = ZOMBIE_ACT_RUN_GRAB;
            t->act[1] = 0xB;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        break;
    }
}
