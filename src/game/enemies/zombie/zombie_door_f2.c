/* FILE 2 ONLY | game > enemies > zombie > zombie_door_f2.c */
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

/* Sets the actor's flags and a 90-frame wait, starts its motion and picks its scene program.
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

/* Waits unkE frames at a door (0xAD0), then sends the enemy on by what is behind it: another action when the door leads
   nowhere, its usual choice for bank 0, otherwise through the door.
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

/* Sets the actor's flags and a 30-frame wait, starts its scene program and motion.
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

/* Starts motion 5 and moves the enemy toward the point at 0xABC by the offset D_0071CD50, unless it is within 5 game
   units
   of it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_WalkToDoorStart(Thing *t) {
    t->moveFlags = 5;
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->act[2]++; /* on to the next piece */
    t->parts[33] &= 0xFE;
    Enemy45_GoOnWithMotion(t, 5, 0);
    move_actor_by_rotated_offset(&t->actor, 5.0f, &t->standPos[0], D_0071CD50);
}

/* Ticks the actor's animation and, unless f2_func_00687AD0 takes over, turns it toward the point at 0xC60 and routes it
   to its handler once it is within 50 game units of that point.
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

/* Waits unkE frames at a door (0xAD0), then sends the enemy on by what is behind it: another action when the door leads
   nowhere, its usual choice for bank 0, otherwise through the door.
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

/* Picks a random variant, puts the actor in action 1 with its saved substate and publishes the change.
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

/* Picks a random id from a fixed list for the actor; a pick is returned 100 lower, 0 is none.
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
