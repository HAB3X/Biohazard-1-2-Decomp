/* FILE 2 ONLY | game > enemies > zombie > zombie_door_f2.c */
/* The zombie (enemy type 1) and enemy type 45, File 2: steps at doors, a walk to a point, and the idle choices. Type
   45 (caprado's notes call it the axeman; not checked) shares much of the zombie's code, so some of its steps sit
   here. Enemy45_GoOnWithMotion (File 2, still in machine code) starts a motion for it.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   The game runs at 30 frames a second, so a timer of 30 lasts one second. Where the code divides a number by
   gFrameStep (2 in play), that number is in sixtieths of a second (0x12C, 300, is 5 seconds). Distances are game
   units.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "actor_f2.h"
#include "ver.h"
#include "npc_door_f1.h"
#include "severed_arms.h"
#include "game_enemies_common_update_decls.h"
#include "game_enemies_zombie_file_types.h"
#include "enums/act_zombie.h"

void Zombie_SetWait();
void Enemy_SetEventCode(Thing *t, s32 a);
void Enemy45_GoOnWithMotion();
void Switch_SetUpFromZone(Thing *t, u8 a);

s8 Actor_AdvanceMotionTracks(ActorF2 *t, f32 speed);
void Enemy_EnterAction(ActorF2 *t, s32 act,
    s32 step);
void Enemy_EndAction(ActorF2 *t);
void Enemy45_SetStep();
void Enemy45_GoIdle();
void Enemy45_MoveThroughDoor(ActorF2 *t, u8 a, u8 b);
void Zombie_MoveThroughDoor(ActorF2 *t, u8 a, u8 b);
void move_actor_by_rotated_offset(Actor *t, f32 range, f32 *target, f32 *offset);
extern f32 D_0071CD50[];
s32 f2_func_00687AD0(ActorF2 *a);
s32 Enemy_IsPointWithinRange(f32 *a, f32 *b, f32 dist);
void Enemy_TurnTowardPoint(ActorF2 *a, f32 *pos, s16 step);

extern IdList3 D_249DF0;

/* Type 45 at a door, first piece: for this frame walls do not stop it, it keeps its floor, nothing can hit it and its
   move is not scaled (move marks 0xF); nothing can hit it and the players' aim and partners skip it. It waits 90
   frames (3 seconds; this count is not divided by gFrameStep), starts its door motion (Enemy45_GoOnWithMotion) and
   sets the
   door moving (Switch_SetUpFromZone).
   Runs every frame it is in that piece of its door step (type_45_steps_f2.c); you see it push the door open.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_OpenDoorStart(Thing *t) {
    t->moveFlags = 0xF;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->act[2]++; /* on to the next piece */
    t->timer1 = 0x5A;
    Enemy45_GoOnWithMotion(t, 1, 0);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    Switch_SetUpFromZone(t, (u8)t->doorId);
}

/* Type 45 at a door: waits its wait (timer1, the field at 0xE) at the door it uses (doorId), then goes on by what the
   door's link says (read_zone_link_endpoint): no link, step 1 of action 5 (Enemy45_SetStep); a link to bank 0 (the
   same room), it idles (Enemy45_GoIdle); else it goes through the door (Enemy45_MoveThroughDoor).
   Runs every frame it is in that piece of its door step (type_45_steps_f2.c); you see it go through the door.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_LeaveByDoor(ActorF2 *t) {
    s16 n;
    u8 bank;
    u8 id;
    u8 unused;

    t->moveFlags = 0xF;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    n = t->timer1 - 1;
    t->timer1 = n;
    if (n <= 0) {
        if (read_zone_link_endpoint(t->doorId, &bank, &id, &unused) == 0) {
            Enemy45_SetStep(t, 5, 1);
            return;
        }
        if (bank == 0) {
            Enemy45_GoIdle(t);
            return;
        }
        Enemy45_MoveThroughDoor(t, id, t->doorId);
    }
}

/* The first piece of a door's own program: for this frame walls do not stop it, it keeps its floor, nothing can hit it
   and its move is not scaled; the players' aim and partners skip it. It waits 30 frames (1 second; not divided by
   gFrameStep), starts the door model's program (Actor_StartDoorModelProgram) and its motion (Enemy45_GoOnWithMotion).
   Runs every frame it is in that piece (type 45's step table, type_45_steps_f2.c); you see the door work.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_StartDoorScript(Thing *t) {
    t->moveFlags = 0xF;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->act[2]++; /* on to the next piece */
    t->timer1 = 0x1E;
    Actor_StartDoorModelProgram(t, (u8)t->doorModel);
    Enemy45_GoOnWithMotion(t, 0, 0);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* Type 45 walks to a door: its attack is switched on (mark 1 of parts[33] off), it starts motion 5
   (Enemy45_GoOnWithMotion), and it moves 5 game units toward its door spot (standPos, at 0xABC) plus the offset
   D_0071CD50,
   unless it is within 5 game units of it already.
   Runs every frame it is in that piece (type_45_steps_f2.c).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_WalkToDoorStart(Thing *t) {
    t->moveFlags = 5; /* for this frame: walls do not stop it (1) and nothing can hit it (4) */
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->act[2]++; /* on to the next piece */
    t->parts[33] &= 0xFE;
    Enemy45_GoOnWithMotion(t, 5, 0);
    move_actor_by_rotated_offset(&t->actor, 5.0f, &t->standPos[0], D_0071CD50);
}

/* The zombie walks to a point: each frame its motion moves on; unless it finds a target to act on
   (f2_func_00687AD0, File 2, still in machine code), it turns toward its goal (goalPos, unkC60, at its turn speed
   unkBF6) and, within 50 game units of the goal, ends the action and chooses again.
   No caller has been found by name in C or in the machine code.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_GoToPointWalk(ActorF2 *a) {
    Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
    if (f2_func_00687AD0(a) == 0) {
        Enemy_TurnTowardPoint(a, a->unkC60, a->unkBF6);
        if (Enemy_IsPointWithinRange(a->unkC60, a->pos, 50.0f) != 0) {
            Enemy_EndAction(a);
        }
    }
}

/* The zombie's copy of Enemy45_LeaveByDoor: it waits its wait (timer1) at the door it uses (doorId), then by the
   door's link: no link, it waits at the door (action 7, step 2, Zombie_DoorDelay); a link to bank 0 (the same room),
   it ends the action and chooses again; else it goes through the door (Zombie_MoveThroughDoor).
   Runs every frame it is in that piece of action 7 (both games' piece tables); you see it go through the door.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_LeaveByDoor(ActorF2 *t) {
    s16 n;
    u8 bank;
    u8 id;
    u8 unused;

    t->moveFlags = 0xF;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
    n = t->timer1 - 1;
    t->timer1 = n;
    if (n <= 0) {
        if (read_zone_link_endpoint(t->doorId, &bank, &id, &unused) == 0) {
            Enemy_EnterAction(t, 7, 2);
            return;
        }
        if (bank == 0) {
            Enemy_EndAction(t);
            return;
        }
        Zombie_MoveThroughDoor(t, id, t->doorId);
    }
}

/* Chooses, at random, between idling (action 1, step 0) and walking its route (step 1, Zombie_WalkRoute); the
   choice is kept in nextStep. Then it sets the step's wait and clears its event code.
   Runs when the zombie's move ends: a row of File 2's gZombieChoosersAfterMove (substeps_f2.c).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_ChooseIdleOrWalk(Thing *t) {
    if (random_number(1) & 1) {
        t->nextStep = 0;
    } else {
        t->nextStep = 1;
    }
    t->act[0] = ZOMBIE_ACT_MOVE;
    t->act[1] = t->nextStep;
    Zombie_SetWait(t);
    Enemy_SetEventCode(t, 0);
}

/* Picks one of the zombie's idle motions at random from a short list (D_249DF0: motion numbers plus 100) that this
   zombie has (pick_random_available_motion); the answer is the motion's number (the pick less 100), or 0 for none.
   Called by Zombie_StartIdle, Zombie_IdleUntilSetReleased and Zombie_PauseStart (File 2) as a zombie starts to
   idle; you see it sway or look about.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Enemy_PickIdleMotion(Thing *t) {
    IdList3 list = D_249DF0;
    s32 r = pick_random_available_motion(t, list.v);

    if (r != 0) {
        r -= 100;
    }
    return r;
}
