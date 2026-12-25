/* FILE 2 ONLY | game > enemies > zombie > zombie_patrol_f2.c */
/* Zombie (type 1), File 2: the pieces of its patrol (action 1, step 10), its reach grab, two door pieces, the start
   of its return to a room, and a hit-strength test.

   When the game runs them: each piece runs every frame the zombie is in it, from the piece tables in
   substeps_f2.c and zombie_step_pairs_f2.c; the "Runs" line of each says where. Times: a count set as N / gFrameStep
   is N 60ths of a second (gFrameStep is 2 in normal play, which runs 30 frames a second); a plain count lowered by
   1 a frame counts 30 a second.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "actor_f2.h"
#include "gamedecl.h"
#include "enemy.h"
#include "vu0.h"
#include "object.h"
#include "thanatos.h"
#include "game_enemies_zombie_decls.h"
#include "game_enemies_zombie_types.h"
#include "regis_licker.h"
#include "enums/act_zombie.h"

/* D_0071A06E: the halfword at 0x3E of each enemy set (the 0x60-byte rows of gEnemySets): for a zombie coming back,
   which of the door-walk times in D_00726CF0 it takes. */

extern HalfRow D_0071A06E[];
void Enemy_UpdateRouteGoal();
void Enemy_TurnTowardPoint(ActorF2 *a, f32 *pos, s16 step);
void Zombie_SetMotionBlend();
s32 Actor_AdvanceMotionTracks(ActorF2 *a, f32 speed);
void Actor_SetTrackRestartMarks(ActorF2 *a);
void Zombie_StartWander(ActorF2 *a);
void Enemy_SaveOldActionAndEnd(ActorF2 *a);
void Enemy_EndAction(ActorF2 *a);
s32 Enemy_TakeCachedTarget(ActorF2 *a);
void Enemy_EnterAction(ActorF2 *a, s32 state,
                                                                                                  s32 x);
void request_spatial_actor_sound_bank12(ActorF2 *a, s32 sound, s32 x);

void Zombie_SetMotion();
void Enemy_ClearAndSendEvent(ActorF2 *a, s32 x);

/* Piece 1 of a File 2 zombie's patrol: it walks toward the goal on its route, turning as it goes, until its opening
   motion ends; then it starts its patrol walk (the motion kept at 0xD7A, which Zombie_PatrolStart picked) and goes on
   to the next piece. You see it set off along its route.
   Runs every frame it is in action 1, step 10 (Zombie_Patrol), piece 1.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_PatrolSetOff(ActorF2 *a) {
    Enemy_UpdateRouteGoal(a, 1, a->unkBB5); /* move its goal along its route (unkBB5: the route's mode) */
    Enemy_TurnTowardPoint(a, a->unkC60, a->unkBF6); /* turn toward the goal, at most unkBF6 (its turn speed) a frame */
    if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) == 1) { /* 1: the motion has ended */
        a->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(a, a->unkD7A, 0);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
    }
}

/* Piece 2 of a File 2 zombie's patrol: it walks on along its route, turning toward its goal, while its patrol time
   (timer1) runs; when that is up it ends the move (Enemy_SaveOldActionAndEnd picks the next). When it has a target
   (enemy flag 0x800) it goes on to the next piece instead (Zombie_PatrolFinish). You see it walk its round.
   Runs every frame it is in action 1, step 10 (Zombie_Patrol), piece 2.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_PatrolLoop(ActorF2 *a) {
    s16 left;

    Enemy_UpdateRouteGoal(a, 1, a->unkBB5);
    Enemy_TurnTowardPoint(a, a->unkC60, a->unkBF6);
    Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
    left = a->timer1 - 1; /* its patrol time (3 to 6 seconds, from Zombie_SetWait) */
    a->timer1 = left;
    if (left <= 0) {
        Enemy_SaveOldActionAndEnd(a);
        return;
    }
    if (a->enemyFlags & 0x800) { /* enemy flag 0x800: it has a target */
        a->act[2]++; /* on to the next piece */
    }
}

/* Piece 3 of a File 2 zombie's patrol: it walks on until its motion ends; then, with a target, it starts wandering
   toward it (Zombie_StartWander, its kind's choice), else it goes back to piece 2 and patrols on.
   Runs every frame it is in action 1, step 10 (Zombie_Patrol), piece 3.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_PatrolFinish(ActorF2 *a) {
    Enemy_UpdateRouteGoal(a, 1, a->unkBB5);
    Enemy_TurnTowardPoint(a, a->unkC60, a->unkBF6);
    if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) == 1) { /* 1: the motion has ended */
        if (a->enemyFlags & 0x800) { /* it has a target: its kind picks the next move */
            Zombie_StartWander(a);
            return;
        }
        a->act[2] = 2; /* no target: back to piece 2, patrolling */
    }
}

/* Piece 1 of a File 2 zombie's reach grab: it plays its reach motion out and then ends the action (Enemy_EndAction
   picks the next). When the one it reaches is caught (grabAnswer 1) and can be its target, it starts its third kind
   of hold instead (action 2, step 2, Zombie_ThirdGrab) with its grab sound. You see it reach out and grab you.
   Runs every frame it is in action 2, step 5 (the reach grab), piece 1 (row 1 of D_00249DC8, zombie_step_pairs_f2.c).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_ReachGrabTry(ActorF2 *a) {
    if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
        Enemy_EndAction(a);
        return;
    }
    /* grabAnswer (unkB36) 1: the one it reached is caught; when it can take them as its target, its third kind of
       hold (action 2, step 2), enemy flag 0x2000 while it holds them, and its grab sound (0xE) */
    if (a->unkB36 == 1 && Enemy_TakeCachedTarget(a) != 0) {
        Enemy_EnterAction(a, 2, 2);
        a->enemyFlags |= 0x2000;
        request_spatial_actor_sound_bank12(a, 0xE, 0);
    }
}

/* A File 2 zombie going through a door starts walking (motion 3) with a 2-second timer, out of reach, and the door's
   switch starts its opening move (Switch_SetUpFromZone, set up from the room's zone for the door); then the next
   piece. You see the door open as it walks through.
   Runs once, as piece 3 of action 7, step 0 or 3 (Zombie_GoThroughDoor).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_OpenDoorWalkStart(ActorF2 *a) {
    a->moveFlags = 0xF; /* walls do not stop it, it keeps to its floor, nothing hits it, its motion moves it */
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    a->act[2]++; /* on to the next piece */
    a->unkD92 = 1; /* the byte at 0xD92 (not known yet) */
    a->timer1 = 0x78 / gFrameStep; /* 2 seconds */
    Zombie_SetMotionBlend(a, 3, 0); /* its walk */
    Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
    Switch_SetUpFromZone(a, a->doorId); /* the door's switch starts its opening move */
}

/* A File 2 zombie coming in by a door starts walking (motion 3), casting a shadow again, for one of eight walk-in
   times (D_00726CF0, the row its set's halfword at 0x3E picks, set by Zombie_ReturnToRoomStart); then the next piece.
   You see it walk in through the doorway.
   Runs once, as piece 1 of action 7, step 4 (Zombie_ComeInByDoor).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_DoorWalkStart(ActorF2 *a) {
    a->act[2]++; /* on to the next piece */
    a->castsShadow = 1; /* it casts a shadow again */
    a->unkD92 = 1; /* the byte at 0xD92 (not known yet) */
    a->timer1 = D_00726CF0[D_0071A06E[a->set].val]; /* one of eight walk-in times, by its set (30 a second) */
    Zombie_SetMotionBlend(a, 3, 0);
    Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
}

/* The start of a File 2 zombie's return to a room (one that left by a door and now comes back). Piece 0: hidden, it
   takes its set's door to come in by (byte 0x43 into byte 0x24) and a walk-in time row (the set's startDelay % 8
   into its halfword at 0x3E), comes back into play with its colour reset, and the other players are told
   (Enemy_ClearAndSendEvent). Piece 1: after 10 frames (a third of a second), still hidden, it comes in by the door
   (action 7, step 4, Zombie_ComeInByDoor). Nothing can hit it meanwhile.
   Runs every frame it is in action 10 (coming back), step 0.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_ReturnToRoomStart(ActorF2 *a) {
    s16 left;

    a->moveFlags = 5; /* walls do not stop it, nothing can hit it */
    a->noFloor = 1; /* it is not put on the floor */
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->enemyFlags |= 0x209; /* players' aim skips it (1), partners too (0x200); flag 8 is not known yet */
    switch (a->act[2]) {
    case 0: /* piece 0: hidden; pick its door and walk-in time from its set; tell the others it is back */
        a->act[2]++; /* on to the next piece */
        ((ActorAltF2 *)a)->unkBBB = 0; /* the byte at 0xBBB (not known yet) */
        a->visible = 0; /* not drawn */
        gEnemySets[a->set].unk23[1] = gEnemySets[a->set].unk43[0]; /* its door (set byte 0x24) from byte 0x43 */
        D_0071A06E[a->set].val = gEnemySets[a->set].startDelay % 8; /* its walk-in time row (0 to 7) */
        a->timer1 = 10; /* 10 frames, a third of a second */
        Zombie_SetMotion(a, 0, 0);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        Enemy_ClearAndSendEvent(a, 1); /* no longer hidden; goal at the node it stands in; tell the others */
        reset_four_target_bytes_to_ff(a); /* colour back to opaque white */
        break;
    case 1: /* piece 1: still hidden, wait, then come in by the door (action 7, step 4) */
        a->visible = 0; /* not drawn */
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left <= 0) {
            a->act[0] = ZOMBIE_ACT_USE_DOOR;
            a->act[1] = 4;
            a->act[2] = 0;
            a->act[3] = 0;
        }
        break;
    }
}

/* 1 when a File 2 zombie is reacting to a hit (action 3) and the new hit is harder than the one it is reacting to:
   in step 0 (a flinch from a light hit, strength 0) any harder hit; in step 1 (a fall from a strength 1 hit) a
   strength 2 hit; else 0. Zombie_ReactToHit then starts a new reaction.
   Called by Zombie_ReactToHit (as Zombie_IsHitStrongerThan, its File 1 name).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Zombie_IsStrongerHit(ActorF2 *a) {
    u8 n;

    if (a->act[0] != 3) {
        return 0;
    }
    switch (a->act[1]) {
    case 0: /* flinching from a light hit (strength 0) */
        n = 0;
        break;
    case 1: /* falling from a harder hit (strength 1) */
        n = 1;
        break;
    default:
        return 0;
    }
    if (a->hitStrength > n) {
        return 1;
    }
    return 0;
}
