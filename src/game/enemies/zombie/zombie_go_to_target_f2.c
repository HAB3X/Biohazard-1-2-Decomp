/* FILE 2 ONLY | game > enemies > zombie > zombie_go_to_target_f2.c */
/* The zombie going to the route point beside a target (File 2): pieces 1 to 3 of action 1, step 29
   (Zombie_GoToTargetNode, zombie.c).

   Zombie_GoToTargetNodeStart (zombie_steps.c) is piece 0: it picks the route point nearest the target. Then:
     piece 1  Zombie_GoToTargetWalkAndTurn  walks to the point and turns to the heading, then starts motion 0x32;
     piece 2  Zombie_GoToTargetPlayTurn     plays motion 0x32 out and starts motion 0x33;
     piece 3  Zombie_GoToTargetProbeAhead    keeps walking while a look straight ahead finds a door in lock
              state 2, then starts motion 0x34.
   Each piece ends the action (Enemy_EndAction picks what comes next) when its target is gone or no longer has status
   bit 0x800 (what that bit is for is not known yet; File 1's copy tests bit 0x20000000, a character that has left
   the room). The look ahead is Coll_DoorLockAhead (collision.c): it answers the lock state (1 to 3) of a door in the
   way, 0 for none; what state 2 is in the game is not known yet (unknowns.tsv). File 1's piece 3 is
   Zombie_GoToTargetNodeProbe in zombie_chase_and_grab_hold_f1.c.

   When the game runs them: every frame the zombie is in that piece. Distances are game units; angles 0x10000 a
   full turn.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "actor_f2.h"
#include "enemy_f2_steps.h"
#include "gamedecl.h"
#include "vu0.h"


/* Piece 1: the zombie steps up to 10 units a frame toward the route point (D_007267C8: 10 forward, stopping within
   10) while it turns, at most 0x400 (1/64 of a turn) a frame, to the heading kept at 0x9A; once it faces that way it
   starts motion 0x32 and goes on to the next piece. It ends the action when the target is gone or no longer has
   status bit 0x800. You see it walk up beside you.
   Runs every frame it is in action 1, step 29 (Zombie_GoToTargetNode), piece 1.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_GoToTargetWalkAndTurn(ActorF2 *a) {
    ActorF2 *target;

    target = a->target;
    Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
    if (target == NULL) {
        Enemy_EndAction(a);
        return;
    }
    if (!(target->unkBB8 & 0x800)) {
        Enemy_EndAction(a);
        return;
    }
    move_actor_by_rotated_offset(&a->actor, 10.0f, a->unkC60, D_007267C8);
    if (Enemy_TurnYawLimited(&a->actor, a->unk9A - a->rot[1], 0x400) != 0) {
        a->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend((Thing *)a, 0x32, 0);
    }
}

/* Piece 2: the zombie plays motion 0x32 out, keeping within 10 units of the route point, then starts motion 0x33 and
   goes on to the next piece; its contact flags are all cleared but the first (contact stays as it was; piece 3 sets
   it on). It ends the action when the target is gone or no longer has status bit 0x800.
   Runs every frame it is in action 1, step 29 (Zombie_GoToTargetNode), piece 2.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_GoToTargetPlayTurn(ActorF2 *a) {
    ActorF2 *target;

    target = a->target;
    if ((s8)Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
        a->act[2]++; /* on to the next piece */
        a->contactFlags &= 1; /* every contact flag off but the first */
        Zombie_SetMotionBlend((Thing *)a, 0x33, 0);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
    }
    if (target == NULL) {
        Enemy_EndAction(a);
        return;
    }
    if (!(target->unkBB8 & 0x800)) {
        Enemy_EndAction(a);
        return;
    }
    move_actor_by_rotated_offset(&a->actor, 10.0f, a->unkC60, D_007267C8);
}

/* Piece 3: the zombie looks 120 units straight ahead at a height of 110 (Coll_DoorLockAhead in collision.c). While a
   door in lock state 2 is there it keeps walking to the route point; as soon as there is not, its contact goes off
   and it starts motion 0x34 and goes on to the next piece. It ends the action when the target is gone or no longer
   has status bit 0x800. This piece calls move_actor_by_rotated_offset by its address name, func_00615DB0 (the
   symbol list puts move_actor_by_rotated_offset at 0x00615DB0): the same step toward the route point.
   Runs every frame it is in action 1, step 29 (Zombie_GoToTargetNode), piece 3.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_GoToTargetProbeAhead(ActorF2 *a) {
    Vec3 hit;
    Vec3 normal;
    Vec3 off;
    ActorF2 *target;

    target = a->target;
    a->unkC9E = 1; /* its animation does not move it this frame */
    Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
    if (target == NULL) {
        Enemy_EndAction(a);
        return;
    }
    if (!(target->unkBB8 & 0x800)) {
        Enemy_EndAction(a);
        return;
    }
    off.x = 0.0f;
    off.y = 110.0f;
    off.z = 120.0f;
    if (Coll_DoorLockAhead(a, &off, a->rot[1], &hit, &normal) != 2) {
        a->act[2]++; /* on to the next piece */
        a->contactFlags |= 1; /* contact off */
        Zombie_SetMotionBlend((Thing *)a, 0x34, 0);
        return;
    }
    func_00615DB0(a, 10.0f, a->unkC60, D_007267C8);
}
