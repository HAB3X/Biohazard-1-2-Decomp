/* FILE 2 ONLY | game > enemies > zombie > zombie_enemy45_f2.c */
/* Two enemies' steps in one file. The functions named Enemy45_ and those whose "Runs" line names
   D_0071CC50 belong to enemy type 45 (not identified yet; caprado's File 2 notes call type 0x2D an axeman), which uses
   zombie code; D_0071CC50 is its action table (type_45_steps_f2.c lists every row). The others are File 2's zombie
   (type 1) steps, kept in step_tables_f2.c and substeps_f2.c.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers: a count set as N / gFrameStep is N 60ths of a second (gFrameStep is 2 in normal play, which runs 30 frames
   a second, so 60 / gFrameStep is one second); a plain count lowered by 1 a frame counts 30 a second. Distances are
   game units. Angles: 0x10000 is one full turn (0x4000 a quarter, 0x8000 a half).

   The "Runs every frame it is in" lines give each function's place in the enemy's tables: act[0] is the action, act[1]
   the step of that action, act[2] the piece of that step (docs/GLOSSARY.md, "action"; docs/enemies/zombie.md lists the
   zombie's steps in words). Steps and pieces are numbered from 0. A motion is one of the enemy's animations, by number;
   Enemy45_GoOnWithMotion starts one for type 45. Words used below: moveFlags 1 walls do not stop it, 2 it keeps to its
   floor, 4 nothing can hit it, 8 its motion moves it by the motion's own distance (include/actor.h). Contact on: bit 0
   of contactFlags is clear and its blows can touch a player. Contact off: the bit is set, and a blow under way is
   dropped (attacks_in_progress.c). Door states (Switch_GetStatus): 1 opened by the room's flags, 2 and 3 shut by the
   room's flags, 4 an ordinary door (kind 0), 5 a door of kind 1 that it waits at (the partner AI treats 2, 3 and 5 as
   shut), 6 a door of kind 2 that it goes through as for 1.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "actor_f2.h"
#include "actord.h"
#include "actorm.h"
#include "enemy.h"
#include "ver.h"
#include "gamma_hunter_f1.h"
#include "game_enemies_zombie_decls.h"
#include "game_enemies_types.h"
#include "game_enemies_zombie_types.h"
#include "src/engine/memory_cards/save_work.h"
#include "regis_licker.h"
#include "thanatos.h"
#include "enums/act_zombie.h"
#include "zombie_enemy45_f2_decls.h"

void Enemy45_SetStep(Thing *t, s32 act, s32 step);
void Enemy45_GoOnWithMotion();
void Zombie_SetMotionBlend(Thing *t, s32 motion, s8 mode);
void Enemy_EndAction(Thing *t);
void Nav_GetNodePos(u8 *route, u8 node);
void Enemy_SendChangedMessage(Thing *t, s32 a);
s8 flGetHierarchySI(const f32 *pos, s8 group);
void Zombie_SetMotion(Thing *t, s32 motion, s8 mode);
void Enemy45_GoIdle();
void Enemy45_ChooseNextStep();
void Enemy_SetFullColour();
void Enemy_EnterAction(Thing *t, s32 act,
    s32 step);
u8 Enemy_TurnYawLimited(Actor *t, s16 turn, s16 step);
void move_actor_by_rotated_offset(Actor *t, f32 x, f32 *pos, void *table);

extern u8 D_0071CD50[];
extern u8 D_007267C8[];
extern u8 D_0071A054[];
s32 Enemy_IsRunByThisMachine(Thing *t);
void Enemy45_SetStepTimers();

/* File 2's Thing, as far as the pushes go (File 1 has them 0x20 bytes earlier; thing.h's File 2 layout puts them 8
   bytes too low). */
typedef struct {
    u8 unk0[0xD18];
    ThingPush pushA; /* 0xD18 */
    ThingPush pushB; /* 0xD2A */
    u8 unkD3C;
    s8 unkD3D;
} EnemyPushes;

void Model_SetPartRotation(EnemyPushes *t, u8 arg, ThingPush *k);
s32 pick_random_available_motion(Thing *t, void *list);
void request_spatial_actor_sound_bank12(Thing *t, s32 a, s32 b);

typedef struct {
    u8 pad0[0xC60];
    Vec3 nav;
} NavView;
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
s8 Nav_NextPoint(Vec3 *out, Vec3 *a, Vec3 *b);
s32 Geom_HeadingTo(const f32 *a, const f32 *b);

/* The members of a File 2 thing that thing.h places elsewhere. */
typedef struct {
    u8 pad0[0xC48];
    u8 owner; /* 0xC48 */
    u8 padC49[0xC5C - 0xC49];
    f32 speed; /* 0xC5C */
    u8 route[12]; /* 0xC60: the route point, three floats */
    u8 padC6C[0xDB0 - 0xC6C];
} ZombieEnemyF2Route;
void Enemy_SaveOldActionAndEnd(Thing *t);

/* One byte of a table of 0x60-byte rows. */

void Enemy_ClearAndSendEvent(Thing *t, s32 a);
void Zombie_SetMotionFromFrame(Thing *t, s32 motion, s8 mode, f32 frame);

/* A type 45 attack that ends facing the other way: it plays motion 3, swings round half a turn, plays motion 4, then
   stands and watches (action 1, step 2, Enemy45_StandAndWatch).
   Runs every frame while a type 45 enemy is in action 2 (its attacks), step 2 (row 2 of D_0071CC50).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_PlayHalfTurn(Thing *t) {
    switch (t->act[2]) {
    case 0: /* piece 0: contact on, first motion */
        t->act[2]++; /* on to the next piece */
        t->contactFlags &= 0xFE; /* contact on: its blows can touch a player */
        Enemy45_GoOnWithMotion(t, 3, 0);
        break;
    case 1: /* piece 1: when motion 3 ends, turn half a turn and play motion 4 */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
            t->rot[1] += -0x8000; /* half a turn */
            Enemy45_GoOnWithMotion(t, 4, 0);
        }
        break;
    case 2: /* piece 2: when motion 4 ends, contact off and go back to watching */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->contactFlags |= 1; /* contact off */
            Enemy45_SetStep(t, 1, 2);
        }
        break;
    }
}

/* A short type 45 attack: plays motion 7 with its contact on (its blows can touch a player), then stands and
   watches (action 1, step 2, Enemy45_StandAndWatch).
   Runs every frame while a type 45 enemy is in action 2 (its attacks), step 3 (row 2 of D_0071CC50).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_PlayShortMotion7(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->contactFlags &= 0xFE; /* contact on: its blows can touch a player */
        Enemy45_GoOnWithMotion(t, 7, 0);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->contactFlags |= 1; /* contact off */
            Enemy45_SetStep(t, 1, 2);
        }
        break;
    }
}

/* A type 45 enemy is hit: it turns on whoever hit it and plays a hurt motion (0xB or 0xC, by where the hit landed).
   When the motion ends it goes down if its health is gone (action 4, step 0); otherwise it goes for a target it
   notices, or goes back to idling. It is drawn all through.
   Runs every frame while a type 45 enemy is in action 3 (hit), step 1 (row 3 of D_0071CC50); Enemy45_HurtSecondSlot
   runs it too.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_Hurt(Thing *t) {
    t->visible = 1; /* drawn */
    switch (t->act[2]) {
    case 0: /* piece 0: turn on whoever hit it and start the hurt motion */
        t->act[2]++; /* on to the next piece */
        Enemy_SwitchTargetToAttacker(t, t->unkC24);
        if (t->hitWhere == 0) { /* by where the hit landed */
            Enemy45_GoOnWithMotion(t, 0xB, 0);
        } else {
            Enemy45_GoOnWithMotion(t, 0xC, 0);
        }
        break;
    case 1: /* piece 1: when the motion ends, fall, go for a target, or idle */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            if (t->hp <= 0) {
                Enemy45_SetStep(t, 4, 0); /* no health left: down (action 4, step 0) */
            } else if (Enemy_TakeNoticedTarget(t, 0x1B)) { /* it notices its target's partner (0x1B: a test flag) */
                Enemy45_ChooseNextStep(t); /* picks what to do about its target */
            } else {
                Enemy45_GoIdle(t);
            }
        }
        break;
    }
}

/* Runs the current piece of a type 45 enemy's door walk (the 13 pieces of D_0071CDE0, listed in
   type_45_steps_f2.c: turn to the door, open it, wait, go through), then keeps it out of reach: nothing can hit it,
   walls do not stop it, partners ignore it and it is put on the floor.
   Runs every frame while a type 45 enemy is in action 4, step 1 (row 4 of D_0071CC50).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_RunUnhittablePhase(Thing *t) {
    D_0071CDE0[t->act[2]](t); /* the current piece (the list is in type_45_steps_f2.c) */
    t->moveFlags = 0xF; /* walls do not stop it, it keeps to its floor, nothing hits it, its motion moves it */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x200; /* partners ignore it */
    t->noFloor = 0; /* it is put on the floor */
}

/* A type 45 enemy at a door turns to face the door's way, at most 1/32 of a turn a frame, and steps toward its
   standing place in front of it (5 units a frame); once it faces the door's way it goes on to the next piece.
   Runs every frame it is in piece 1 of its door walk: action 4, step 1 (Zombie_RunUnhittablePhase), or action 7,
   step 0 (dispatch_step_5E77B0) (rows 4 and 7 of D_0071CC50).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_TurnToDoor(Thing *t) {
    t->moveFlags = 4; /* nothing can hit it */
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    /* turn at most 0x800 (1/32 of a turn) a frame; facing the door's way, go on to the next piece */
    if (Enemy_TurnYawLimited(&t->actor, t->standHeading - t->rot[1], 0x800)) {
        t->act[2]++; /* on to the next piece */
    }
    /* step 5 units a frame toward the spot (D_0071CD50 holds the step: 5 forward), stopping within 5 units */
    move_actor_by_rotated_offset(&t->actor, 5.0f, t->standPos, D_0071CD50);
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
}

/* A type 45 enemy at a door starts standing (motion 0) while it waits for the door, out of reach (nothing can hit
   it, players' aim and partners skip it); one frame only, then the next piece.
   Runs in piece 5 of its door walk: action 4, step 1 (Zombie_RunUnhittablePhase), or action 7, step 0
   (dispatch_step_5E77B0) (rows 4 and 7 of D_0071CC50).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_DoorWaitStart(Thing *t) {
    t->moveFlags = 0xF; /* walls do not stop it, it keeps to its floor, nothing hits it, its motion moves it */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->act[2]++; /* on to the next piece */
    Enemy45_GoOnWithMotion(t, 0, 0);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* A type 45 enemy stands at a door, out of reach, and checks the door each frame: opened by the room's flags or a
   kind 2 door, it goes to piece 3 (Enemy45_OpenDoorStart); an ordinary door, to the next piece (7,
   Zombie_StartDoorScript); a kind 1 door, it keeps waiting. Door states are listed at the top of the file.
   Runs every frame it is in piece 6 of its door walk: action 4, step 1 (Zombie_RunUnhittablePhase), or action 7,
   step 0 (dispatch_step_5E77B0) (rows 4 and 7 of D_0071CC50).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_WaitForDoor(Thing *t) {
    t->moveFlags = 0xF; /* walls do not stop it, it keeps to its floor, nothing hits it, its motion moves it */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    switch (Switch_GetStatus((u8)t->doorId)) {
    case 1: /* opened by the room's flags */
    case 6: /* a kind 2 door */
        t->act[2] = 3; /* piece 3, Enemy45_OpenDoorStart */
        break;
    case 4: /* an ordinary door */
        t->act[2]++; /* on to piece 7, Zombie_StartDoorScript */
        break;
    case 5: /* a door it waits at: try again next frame */
        break;
    }
}

/* A type 45 enemy waits at a door, out of reach, while its timer runs out (timer1, 30 a second; the piece before
   sets it), then goes to piece 3 (Enemy45_OpenDoorStart).
   Runs every frame it is in piece 8 of its door walk: action 4, step 1 (Zombie_RunUnhittablePhase), or action 7,
   step 0 (dispatch_step_5E77B0) (rows 4 and 7 of D_0071CC50).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_CountdownToPhase3(Thing *t) {
    t->moveFlags = 0xF; /* walls do not stop it, it keeps to its floor, nothing hits it, its motion moves it */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    if (--t->timer1 <= 0) { /* 1 a frame, 30 a second */
        t->act[2] = 3; /* piece 3, Enemy45_OpenDoorStart */
    }
}

/* A type 45 enemy at a door starts standing again (motion 0), out of reach; one frame only, then the next piece
   (10, Enemy45_DoorRecheck).
   Runs in piece 9 of its door walk: action 4, step 1 (Zombie_RunUnhittablePhase), or action 7, step 0
   (dispatch_step_5E77B0) (rows 4 and 7 of D_0071CC50).
   Games: File 2 only.
   Versions: Japanese. */
void func_005E7E20(Thing *t) {
    t->moveFlags = 0xF; /* walls do not stop it, it keeps to its floor, nothing hits it, its motion moves it */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->act[2]++; /* on to the next piece */
    Enemy45_GoOnWithMotion(t, 0, 0);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* A type 45 enemy stands at a door, out of reach, and checks it again: opened by the room's flags or a kind 2 door,
   it goes to piece 3 (Enemy45_OpenDoorStart); a kind 1 door, it keeps waiting; anything else (an ordinary door, or
   shut), to piece 11 (Enemy45_WalkToDoorStart). Door states are listed at the top of the file.
   Runs every frame it is in piece 10 of its door walk: action 4, step 1 (Zombie_RunUnhittablePhase), or action 7,
   step 0 (dispatch_step_5E77B0) (rows 4 and 7 of D_0071CC50).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_DoorRecheck(Thing *t) {
    t->moveFlags = 0xF; /* walls do not stop it, it keeps to its floor, nothing hits it, its motion moves it */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    switch (Switch_GetStatus((u8)t->doorId)) {
    case 1: /* opened by the room's flags */
    case 6: /* a kind 2 door */
        t->act[2] = 3; /* piece 3, Enemy45_OpenDoorStart */
        break;
    case 5: /* a door it waits at: try again next frame */
        break;
    case 4: /* an ordinary door, or shut (0, 2, 3) */
    default:
        t->act[2] = 0xB; /* piece 11, Enemy45_WalkToDoorStart */
        break;
    }
}

/* A type 45 enemy comes back into the room walking: it is shown in motion 1 at full colour, its route starts from
   the route node it stands in, and the other players are told; after 40 frames (1.3 seconds) it goes idle
   (Enemy45_GoIdle). Nothing can hit it while it walks in.
   Runs every frame while a type 45 enemy is in action 10 (coming back into the room), step 1 (row 10 of
   D_0071CC50).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_ReturnWalking(Thing *t) {
    t->moveFlags = 5; /* walls do not stop it, nothing can hit it */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x209; /* players' aim skips it (1), partners too (0x200); flag 8 is not known yet */
    switch (t->act[2]) {
    case 0: /* piece 0: show it walking in, aim its route at where it stands, tell the others */
        t->act[2]++; /* on to the next piece */
        t->visible = 1; /* drawn */
        t->timer1 = 0x28; /* 40 frames, 1.3 seconds */
        Enemy45_GoOnWithMotion(t, 1, 0); /* motion 1 */
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        t->hiddenStep = 0; /* no longer hidden */
        /* its route point: the route node it stands in */
        Nav_GetNodePos((u8 *)t->goalPos, (u8)flGetHierarchySI(t->pos, -1));
        Enemy_SendChangedMessage(t, 0x1E); /* (online) tell the others (event 0x1E: a new route point) */
        Enemy_SetFullColour(t); /* back to its full colour */
        break;
    case 1: /* piece 1: walk until the 40 frames are up */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            Enemy45_GoIdle(t);
        }
        break;
    }
}

/* A type 45 enemy comes back into the room by motion 0xD (not put on the floor while it plays): it is shown at full
   colour, its route starts from the route node it stands in, and the other players are told; when the motion ends
   it goes idle (Enemy45_GoIdle). Nothing can hit it meanwhile.
   Runs every frame while a type 45 enemy is in action 10 (coming back into the room), step 2 (row 10 of
   D_0071CC50).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_ReturnByMotion(Thing *t) {
    t->moveFlags = 5; /* walls do not stop it, nothing can hit it */
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x209; /* players' aim skips it (1), partners too (0x200); flag 8 is not known yet */
    switch (t->act[2]) {
    case 0: /* piece 0: show it in motion 0xD, aim its route at where it stands, tell the others */
        t->act[2]++; /* on to the next piece */
        t->visible = 1; /* drawn */
        Enemy45_GoOnWithMotion(t, 0xD, 0);
        t->hiddenStep = 0; /* no longer hidden */
        Nav_GetNodePos((u8 *)t->goalPos, (u8)flGetHierarchySI(t->pos, -1)); /* route point: the node it stands in */
        Enemy_SendChangedMessage(t, 0x1E); /* (online) tell the others (event 0x1E: a new route point) */
        Enemy_SetFullColour(t); /* back to its full colour */
        break;
    case 1: /* piece 1: when the motion ends, go idle */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Enemy45_GoIdle(t);
        }
        break;
    }
}

/* A type 45 enemy that has seen a target goes after it: when this machine runs the enemy (online, one machine runs
   each enemy) it walks after the target (action 1, step 3, Enemy45_WalkAfterTarget) and the other players are
   told; on any other machine it idles (action 1, step 0) and waits for that machine's news. Its old action is kept.
   Called by Enemy45_Idle and Enemy45_WalkRoute when they see a target.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_GoWatchTarget(Thing *t) {
    t->prevAct[0] = t->act[0]; /* keep the old action and step */
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (!Enemy_IsRunByThisMachine(t)) { /* another player's machine runs it: just idle here */
        t->act[0] = ZOMBIE_ACT_MOVE;
        t->act[1] = 0; /* Enemy45_Idle */
        Enemy45_SetStepTimers(t);
    } else {
        t->act[0] = ZOMBIE_ACT_MOVE;
        t->act[1] = 3; /* Enemy45_WalkAfterTarget */
        Enemy45_SetStepTimers(t);
        t->tellOthers = 1; /* (online) tell the other players' machines */
    }
}

/* Moves a type 45 enemy to a new action and step (keeping the old pair), sets the new step's wait and marks the
   change to be sent to the other players' machines (message kind 0x20 for action 10, coming back into the room;
   kind 1 for any other).
   Called by Enemy45_AttackFirst, Enemy45_AttackSecond, Enemy45_ComeOutOfDoor and 12 others.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_SetStep(Thing *t, s32 act, s32 step) {
    t->prevAct[0] = t->act[0]; /* keep the old action and step */
    t->prevAct[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0; /* start at piece 0 */
    t->act[3] = 0;
    Enemy45_SetStepTimers(t); /* the new step's wait */
    if ((u8)act == 10) {
        t->tellOthers = 0x20; /* (online) message kind 0x20 for coming back into the room */
    } else {
        t->tellOthers = 1; /* (online) tell the other players' machines */
    }
}

/* Bends a type 45 enemy's body by its two pushes (each turns one body part a little: a push is a part number and an
   angle); they last one frame unless its keep byte (0xD3D) is set. Called each frame by its update (Enemy45_Update).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy45_ApplyPushes(EnemyPushes *t) {
    if (t->pushA.v != 0) { /* first push: bend its body part by it */
        Model_SetPartRotation(t, t->pushA.arg, &t->pushA);
    }
    if (t->pushB.v != 0) { /* second push */
        Model_SetPartRotation(t, t->pushB.arg, &t->pushB);
    }
    if (t->unkD3D == 0) { /* the "keep" byte (0xD3D) is clear: the pushes last this frame only */
        t->pushA.v = 0;
        t->pushB.v = 0;
    }
}

/* Starts a File 2 zombie's chase round an obstacle, at 1.5 times its normal speed: when a wall is in the way it
   heads for the next route point on the way round, else for the target (a little to one side, by its variant).
   It takes the turning walk (motion 2) when that heading is a quarter turn or more away, else the straight walk
   (motion 3), and picks its chase motion from gZombieChaseMotions. You see it set off after you round a corner.
   Runs once, as piece 0 of action 1 (Zombie_Move), step 13 (Zombie_ChaseAround); then the next piece.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_ChaseAroundStart(Thing *t) {
    Vec3 from;
    Vec3 to;
    s32 hit;
    Thing *p;
    s32 d;
    s16 diff;
    s32 col;
    s32 row;

    p = t->target;
    t->act[2]++; /* on to the next piece */
    ((ZombieEnemyF2Route *)t)->speed = 1.5f; /* 1.5 times its normal speed */
    /* look along a line 20 units above both feet: is a wall in the way to the target? */
    from = *(Vec3 *)t->pos;
    to = *(Vec3 *)p->pos;
    from.y += 20.0f;
    to.y += 20.0f;
    if (Coll_IsBlockedOnGrid0(&from.x, &to.x, 0x20FFFF, 0, &hit) == 1) { /* 0x20FFFF: the kinds of wall it tests */
        /* blocked: head for the next route point on the way round */
        t->hasGoal = 1;
        t->nextNode = Nav_NextPoint(&((NavView *)t)->nav, (Vec3 *)p->pos, (Vec3 *)t->pos);
        /* Code note: the route point is read again by its place in memory so the original rebuilds exactly. */
        d = Geom_HeadingTo(t->pos, (f32 *)((u8 *)t + 0xC60));
    } else {
        /* clear: head for the target, a little to one side by its chase variant (D_006E5330, the angle per variant) */
        t->hasGoal = 0;
        d = t->targetAngle + t->rot[1] + D_006E5330[t->timer0];
    }
    t->timer2 = d; /* the heading to turn to */
    diff = t->timer2 - t->rot[1];
    if (diff >= 0x4000 || diff < -0x3FFF) { /* a quarter turn or more away: turning walk (motion 2) */
        Zombie_SetMotionBlend(t, 2, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        t->unkC37 = 0; /* 0: it is not in its straight walk */
    } else { /* nearly facing it: straight walk (motion 3) */
        Zombie_SetMotionBlend(t, 3, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        t->unkC37 = 1; /* 1: it is in its straight walk */
    }
    /* its chase motion: from gZombieChaseMotions, row its variant (unkBA7), column bits 8-10 of timer1 */
    col = (t->timer1 >> 8) & 7;
    row = t->unkBA7;
    t->timer0 = gZombieChaseMotions[col + row * 8];
    t->timer1 = (u8)t->timer1; /* keep only its low byte */
}

/* A File 2 zombie at an obstacle plays its motion out, then ends its action (Enemy_EndAction picks what its kind
   does next).
   Runs every frame it is in action 1 (Zombie_Move), step 18 (Zombie_ApproachObstacle), piece 4.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_EndWhenMotionDone(Thing *t) {
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
        Enemy_EndAction(t);
    }
}

/* Starts a File 2 zombie's second kind of grab: a one-second timer (timer2) for the reach, and its animation does
   not move it this frame. Then the next piece.
   Runs once, as piece 0 of action 2 (grabbing), step 1 (Zombie_SecondGrab).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_SecondGrabStart(ActorF2 *a) {
    a->act[2]++; /* on to the next piece */
    a->timer2 = 60 / gFrameStep; /* one second */
    a->unkC9E = 1; /* its animation does not move it this frame */
}

/* In a File 2 zombie's second kind of grab, when its motion ends it starts motion 0x29 (the next part of the hold)
   and sets a count of four plays of it (timer1) for the next piece.
   Runs every frame it is in action 2 (grabbing), step 1 (Zombie_SecondGrab), piece 4.
   Name: worked out from what it does (0x29: the motion it starts).
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_NextPhaseMotion29(Thing *t) {
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
        t->act[2]++; /* on to the next piece */
        t->timer1 = 4; /* the next piece counts four plays of the motion */
        Zombie_SetMotionBlend(t, 0x29, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    }
}

/* Starts a File 2 zombie's third kind of grab: a one-second timer (timer2) for the reach. Then the next piece.
   Runs once, as piece 0 of action 2 (grabbing), step 2 (Zombie_ThirdGrab).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_ThirdGrabStart(ActorF2 *a) {
    a->act[2]++; /* on to the next piece */
    a->timer2 = 60 / gFrameStep; /* one second */
}

/* In a File 2 zombie's third kind of grab, when its motion ends it starts motion 0x25 (the next part of the hold)
   and sets a count of four plays of it (timer1) for the next piece.
   Runs every frame it is in action 2 (grabbing), step 2 (Zombie_ThirdGrab), piece 2.
   Name: worked out from what it does (0x25: the motion it starts).
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_NextPhaseMotion25(Thing *t) {
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
        t->act[2]++; /* on to the next piece */
        t->timer1 = 4; /* the next piece counts four plays of the motion */
        Zombie_SetMotionBlend(t, 0x25, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    }
}

/* In a File 2 zombie's half-turn grab, when its turning motion ends it swings round half a turn and starts motion
   0x41 (it now faces the target behind it).
   Runs every frame it is in action 2 (grabbing), step 6 (Zombie_HalfTurnGrab), piece 1.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_TurnGrabHalfTurn(Thing *t) {
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
        t->act[2]++; /* on to the next piece */
        t->rot[1] += -0x8000; /* half a turn */
        Zombie_SetMotion(t, 0x41, 0);
    }
}

/* Starts a File 2 zombie's placed grab (the grab it makes from its set's place): a one-second timer (timer2) for the
   reach. Then the next piece.
   Runs once, as piece 0 of action 2 (grabbing), step 8 (Zombie_PlacedGrab).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_PlacedGrabStart(ActorF2 *a) {
    a->act[2]++; /* on to the next piece */
    a->timer2 = 60 / gFrameStep; /* one second */
}

/* Starts a File 2 zombie's turn-and-attack: it keeps the target's heading, then, with the target behind it (more than
   about 112 degrees round), starts its turning-round motion 0x40 (piece 1); else it attacks at once with motion 0x1A
   (piece 3). Its contact goes on, so its blow can touch you.
   Runs once, as piece 0 of action 2 (grabbing and attacking), step 9 (Zombie_TurnAttack).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_TurnAttackStart(Thing *t) {
    s16 yaw;

    t->timer2 = t->targetAngle + t->rot[1]; /* the heading of the target, kept for piece 3 */
    yaw = t->targetAngle;
    if (yaw >= 0x5000 || yaw < -0x4FFF) { /* the target is behind (more than 0x5000, about 112 degrees, round) */
        t->act[2]++; /* piece 1: the turning-round motion 0x40, then a half turn */
        Zombie_SetMotionBlend(t, 0x40, 0);
    } else { /* in front: skip the turn */
        t->act[2] += 3; /* piece 3: the attack motion 0x1A */
        Zombie_SetMotionBlend(t, 0x1A, 0);
    }
    t->contactFlags &= 0xFE; /* contact on: its blows can touch a player */
    t->enemyFlags &= ~0x20; /* it no longer counts as having turned on someone who hit it */
}

/* In a File 2 zombie's turn-and-attack, when its turning motion ends it swings round half a turn and starts motion
   0x41 (it now faces the target behind it).
   Runs every frame it is in action 2, step 9 (Zombie_TurnAttack), piece 1.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_TurnAttackHalfTurn(Thing *t) {
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
        t->act[2]++; /* on to the next piece */
        t->rot[1] += -0x8000; /* half a turn */
        Zombie_SetMotion(t, 0x41, 0);
    }
}

/* The end of a File 2 zombie's swipe: plays the swipe motion at 1.5 times normal speed and, when it ends, turns its
   contact off and ends the action (Enemy_SaveOldActionAndEnd picks what comes next).
   Runs every frame it is in action 2, step 11 (Zombie_Swipe), piece 1 (row 1 of D_00249DD0, in
   zombie_step_pairs_f2.c).
   Games: File 2 only.
   Versions: Japanese. */
void func_0067C150(Thing *t) {
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.5f) > 0) { /* 1.5 times normal speed */
        t->contactFlags |= 1; /* contact off */
        Enemy_SaveOldActionAndEnd(t);
    }
}

/* Runs the current piece of a File 2 zombie's turn-and-swipe (jtbl_00726BE0): 0 func_0067C1C0 picks the turn, 1
   Zombie_TurnSwipeTurn swings round, 2 f2_func_0067C2D0 starts the swipe, 3 Zombie_TurnToSavedFacingFast turns to the
   target, 4 Zombie_FinishMotionFast ends it. You see it turn and swipe at you.
   Runs every frame it is in action 2 (grabbing and attacking), step 12.
   Games: File 2 only.
   Versions: Japanese. */
void f2_func_0067C1A0(Thing *t) {
    jtbl_00726BE0[t->act[2]](t);
}

/* Starts a File 2 zombie's turn-and-swipe: the same as Zombie_TurnAttackStart, with the swipe motion 0x1B in place
   of 0x1A. With the target behind it, the turning-round motion 0x40 (piece 1); else it swipes at once (piece 3).
   Runs once, as piece 0 of action 2, step 12 (f2_func_0067C1A0).
   Games: File 2 only.
   Versions: Japanese. */
void func_0067C1C0(Thing *t) {
    s16 yaw;

    t->timer2 = t->targetAngle + t->rot[1]; /* the heading of the target, kept for piece 3 */
    yaw = t->targetAngle;
    if (yaw >= 0x5000 || yaw < -0x4FFF) { /* the target is behind (more than about 112 degrees round) */
        t->act[2]++; /* piece 1: the turning-round motion 0x40, then a half turn */
        Zombie_SetMotionBlend(t, 0x40, 0);
    } else { /* in front: skip the turn */
        t->act[2] += 3; /* piece 3: the swipe motion 0x1B */
        Zombie_SetMotionBlend(t, 0x1B, 0);
    }
    t->contactFlags &= 0xFE; /* contact on: its blows can touch a player */
    t->enemyFlags &= ~0x20; /* it no longer counts as having turned on someone who hit it */
}

/* In a File 2 zombie's turn-and-swipe, when its turning motion ends it swings round half a turn and starts motion
   0x41 (it now faces the target behind it).
   Runs every frame it is in action 2, step 12 (f2_func_0067C1A0), piece 1.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_TurnSwipeTurn(Thing *t) {
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
        t->act[2]++; /* on to the next piece */
        t->rot[1] += -0x8000; /* half a turn */
        Zombie_SetMotion(t, 0x41, 0);
    }
}

/* In a File 2 zombie's turn-and-swipe, it plays motion 0x41 until frame 12 (0.4 seconds at 30 a second), then starts
   its swipe (motion 0x1B) and goes on to the next piece.
   Runs every frame it is in action 2, step 12 (f2_func_0067C1A0), piece 2.
   Games: File 2 only.
   Versions: Japanese. */
void f2_func_0067C2D0(Thing *t) {
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    if (t->layers[0].frame >= 12.0f) {
        t->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(t, 0x1B, 0);
    }
}

/* A File 2 kind 6 zombie (the one that stands at its set's place) is hit: it plays its hit motion 0x3F where it
   stands, its contact off and walls not stopping it, then ends the action (Enemy_EndAction picks what comes next).
   Runs every frame it is in action 3 (hit), step 6; Zombie_EnterHitReactionByKind starts it.
   Name: worked out from what it does (0x3F: the motion it plays).
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_PlayMotion3FThenEnd(Thing *t) {
    t->moveFlags = 0xD; /* walls do not stop it, nothing hits it, its motion moves it */
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->contactFlags |= 1; /* contact off */
        Zombie_SetMotionBlend(t, 0x3F, 0);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Enemy_EndAction(t);
        }
        break;
    }
}

/* Action 5 of a File 2 zombie, waiting out of play until its enemy set lets it in: runs its current step (the 50 in
   D_007266B0, step_tables_f2.c) and sets enemy flag 0x100 (not known yet) each frame.
   Runs every frame it is in action 5.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_WaitToAppear(Thing *t) {
    D_007266B0[t->act[1]](t); /* the current step */
    t->enemyFlags |= 0x100; /* enemy flag 0x100 (not known yet) */
}

/* Keeps a File 2 zombie hidden and out of play: not drawn, not put on the floor, nothing can hit it, walls do not
   stop it, and players' aim and partners skip it. It stays this way until something else changes its step.
   Runs every frame it is in action 5 (Zombie_WaitToAppear), step 17.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_StayHidden(ActorF2 *a) {
    a->visible = 0; /* not drawn */
    a->moveFlags = 0x1F; /* walls do not stop it, it keeps to its floor, nothing hits it, its motion moves it, 0x10 */
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->noFloor = 1; /* it is not put on the floor */
    a->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    a->enemyFlags |= 8; /* flag 8 (not known yet) */
}

/* A File 2 zombie hidden until its enemy set is released. As soon as the set is released it is shown, lying in
   motion 0x2F from a random frame (0 to 69); it waits the set's seconds (startDelay), then lies still (action 1,
   step 12, Zombie_LieStill). Nothing can hit it while it waits. You see a zombie lying on the floor.
   Runs every frame it is in action 5 (Zombie_WaitToAppear), step 26.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_WaitHiddenThenLieStill(Thing *t) {
    s16 secs;

    t->moveFlags = 5; /* walls do not stop it, nothing can hit it */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->noFloor = 1; /* it is not put on the floor */
    t->enemyFlags |= 8; /* flag 8 (not known yet) */
    switch (t->act[2]) {
    case 0: /* piece 0: hide it, in posture 6 */
        t->act[2]++; /* on to the next piece */
        t->posture = 6; /* posture 6 (what it changes is not known yet) */
        t->visible = 0; /* not drawn */
        /* fall through: piece 1 runs at once */
    case 1: /* piece 1: when its enemy set is released, show it at once and start the set's wait */
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            t->visible = 1; /* drawn */
            secs = gEnemySets[t->set].startDelay;
            t->timer1 = secs * 0x3C / gFrameStep; /* that many seconds */
            Zombie_SetMotionFromFrame(t, 0x2F, 0, (f32)(random_number(1) % 70)); /* from frame 0 to 69 */
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        }
        break;
    case 2: /* piece 2: lie in motion 0x2F until the wait is over, then lie still (action 1, step 12) */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (--t->timer1 <= 0) {
            Enemy_ClearAndSendEvent(t, 0);
            t->act[0] = ZOMBIE_ACT_MOVE;
            t->act[1] = 0xC;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        break;
    }
}

/* A File 2 zombie shown lying, held still in motion 0x13 (speed 0), until its enemy set is released (a room
   script lets the set in); it waits the set's seconds more, then goes on to action 1, step 0x22
   (Zombie_WaitUntilNear), still lying, to wait for a target to come near. Nothing can hit it meanwhile.
   Runs every frame it is in action 5 (Zombie_WaitToAppear), step 38.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_LieThenStart(Thing *t) {
    t->moveFlags = 5; /* walls do not stop it, nothing can hit it */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x209; /* players' aim skips it (1), partners too (0x200); flag 8 is not known yet */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 1; /* drawn */
        Zombie_SetMotion(t, 0x13, 0);
        break;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            t->timer1 = (s16)gEnemySets[t->set].startDelay * 60 / gFrameStep;
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
        if (--t->timer1 <= 0) {
            t->act[0] = ZOMBIE_ACT_MOVE;
            t->act[1] = 0x22;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        break;
    }
}

/* The same as Zombie_LieThenStart in its other lying motion, 0x12: held still until its enemy set is released, then
   the set's seconds, then action 1, step 0x23 (Zombie_WaitUntilNear2), still lying, until a target comes near.
   Runs every frame it is in action 5 (Zombie_WaitToAppear), step 39.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_LieThenStartOtherPose(Thing *t) {
    t->moveFlags = 5; /* walls do not stop it, nothing can hit it */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x209; /* players' aim skips it (1), partners too (0x200); flag 8 is not known yet */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 1; /* drawn */
        Zombie_SetMotion(t, 0x12, 0);
        break;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            t->timer1 = (s16)gEnemySets[t->set].startDelay * 60 / gFrameStep;
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
        if (--t->timer1 <= 0) {
            t->act[0] = ZOMBIE_ACT_MOVE;
            t->act[1] = 0x23;
            t->act[2] = 0;
            t->act[3] = 0;
        }
        break;
    }
}

/* A test step left in the game by its makers: the zombie stands in motion 0, and pad button 0x100 switches a test of
   its head turning (Zombie_PickHeadTurn, run every frame) on and off; switching it off clears its turned-bone angles
   (func_00688410) and restarts its motions (2, then 0). No room is known to use it.
   Runs every frame it is in action 5 (Zombie_WaitToAppear), step 41.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_HeadTurnTestStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(t, 0, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        t->timer1 = 0;
        break;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        if (gMenuPad.pressed & 0x100) { /* the tester pressed pad button 0x100: switch the test on or off */
            /* Here timer1 is the test's switch: 1 on, 0 off.
               match: turning it over on a line of its own reads it back and is one instruction short. */
            if ((t->timer1 ^= 1) == 0) { /* switched off: reset its head turn and stand again */
                func_00688410(t);
                Zombie_SetMotion(t, 2, 0);
                Zombie_SetMotion(t, 0, 0);
            }
        }
        if (t->timer1 != 0) { /* switched on: run the test every frame */
            Zombie_PickHeadTurn(t, 1);
        }
        break;
    }
}

/* A File 2 zombie going through a door turns to face the door's way (standHeading), at most 1/32 of a turn a frame, and
   steps 5 units a frame toward its spot in front of the door (doorSpot); once it faces the door's way it goes on to the
   next piece. You see it line up with the door.
   Runs every frame it is in action 7 (doors), step 0 or 3 (Zombie_GoThroughDoor), piece 1.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_WalkToDoorSpot(Thing *t) {
    t->moveFlags = 4; /* nothing can hit it */
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    /* turn at most 0x800 (1/32 of a turn) a frame; facing the door's way, go on to the next piece */
    if (Enemy_TurnYawLimited(&t->actor, t->standHeading - t->rot[1], 0x800)) {
        t->act[2]++; /* on to the next piece */
    }
    /* step 5 units a frame (D_007267C8: 5 forward) toward the door spot, stopping within 5 */
    move_actor_by_rotated_offset(&t->actor, 5.0f, t->doorSpot, D_007267C8);
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
}

/* A File 2 zombie at a door starts standing (motion 0) while it waits for the door; nothing can hit it. One frame
   only, then the next piece (6, Zombie_WaitForDoorB).
   Runs in action 7 (doors), step 0 or 3 (Zombie_GoThroughDoor), piece 5.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_DoorWaitStart(Thing *t) {
    t->moveFlags = 0xE; /* it keeps to its floor, nothing hits it, its motion moves it */
    t->act[2]++; /* on to the next piece */
    Zombie_SetMotionBlend(t, 0, 0);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* A File 2 zombie stands at a door and checks it each frame: opened by the room's flags or a kind 2 door, it goes to
   piece 3 (Zombie_OpenDoorWalkStart); an ordinary door, to the next piece (7, Zombie_StartDoorScriptB); a kind 1
   door, it keeps waiting. Door states are listed at the top of the file.
   Runs every frame it is in action 7 (doors), step 0 or 3 (Zombie_GoThroughDoor), piece 6.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_WaitForDoorB(Thing *t) {
    t->moveFlags = 0xE; /* it keeps to its floor, nothing hits it, its motion moves it */
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    switch (Switch_GetStatus((u8)t->doorId)) {
    case 1: /* opened by the room's flags */
    case 6: /* a kind 2 door */
        t->act[2] = 3; /* piece 3, Zombie_OpenDoorWalkStart */
        break;
    case 4: /* an ordinary door */
        t->act[2]++; /* on to piece 7, Zombie_StartDoorScriptB */
        break;
    case 5: /* a door it waits at: try again next frame */
        break;
    }
}

/* A File 2 zombie waits at a door, out of reach, while its timer runs out (timer1, 30 a second; the piece before
   sets it), then goes to piece 3 (Zombie_OpenDoorWalkStart).
   Runs every frame it is in action 7 (doors), step 0 or 3 (Zombie_GoThroughDoor), piece 8.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_CountdownToPhase3B(Thing *t) {
    t->moveFlags = 0xF; /* walls do not stop it, it keeps to its floor, nothing hits it, its motion moves it */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    if (--t->timer1 <= 0) { /* 1 a frame, 30 a second */
        t->act[2] = 3; /* piece 3, Zombie_OpenDoorWalkStart */
    }
}

/* A File 2 zombie at a door starts motion 0x32 (the walk on through the door) and goes on to the next piece; one
   frame only.
   Runs in action 7 (doors), step 0 or 3 (Zombie_GoThroughDoor), piece 9.
   Games: File 2 only.
   Versions: Japanese. */
void func_006830A0(Thing *t) {
    t->act[2]++; /* on to the next piece */
    Zombie_SetMotionBlend(t, 0x32, 0);
}

/* A File 2 zombie coming in by a door starts standing (motion 0) and goes on to the next piece (4,
   Zombie_EntryDoorCheck); one frame only.
   Runs in action 7 (doors), step 4 (Zombie_ComeInByDoor), piece 3.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_DoorStandStart(Thing *t) {
    t->act[2]++; /* on to the next piece */
    Zombie_SetMotionBlend(t, 0, 0);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* A File 2 zombie about to come in by a door checks the door its enemy set names: opened by the room's flags or a
   kind 2 door, it comes straight in (piece 11, Zombie_EntranceStart); an ordinary door, it opens it first (piece 5,
   func_00683DB0); a kind 1 door, it keeps waiting. Door states are listed at the top of the file.
   Runs every frame it is in action 7 (doors), step 4 (Zombie_ComeInByDoor), piece 4.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_EntryDoorCheck(Thing *t) {
    switch (Switch_GetStatus(D_0071A054[t->set * 0x60])) { /* its enemy set's door */
    case 1: /* opened by the room's flags */
    case 6: /* a kind 2 door */
        t->act[2] = 0xB; /* piece 11, Zombie_EntranceStart: come straight in */
        break;
    case 4: /* an ordinary door */
        t->act[2] = 5; /* piece 5, func_00683DB0: open it first */
        break;
    case 5: /* a door it waits at: try again next frame */
        break;
    }
}

/* A File 2 zombie coming in by an ordinary door starts the door's model moving (the door opens), stands in motion 0
   and starts a one-second wait (30 frames); then the next piece (6, Zombie_CountdownToPhase11).
   Runs in action 7 (doors), step 4 (Zombie_ComeInByDoor), piece 5.
   Games: File 2 only.
   Versions: Japanese. */
void func_00683DB0(Thing *t) {
    t->act[2]++; /* on to the next piece */
    t->f2_unkD92 = 1; /* the byte at 0xD92 (not known yet) */
    t->timer1 = 0x1E; /* 30 frames, one second */
    Actor_StartDoorModelProgram(t, (u8)t->doorModel); /* the door model starts moving (it opens) */
    Zombie_SetMotionBlend(t, 0, 0);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* A File 2 zombie waits while the door it comes in by opens (timer1, 30 a second: one second from func_00683DB0),
   then goes to piece 11 (Zombie_EntranceStart) and comes in.
   Runs every frame it is in action 7 (doors), step 4 (Zombie_ComeInByDoor), piece 6.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_CountdownToPhase11(Thing *t) {
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    if (--t->timer1 <= 0) { /* 1 a frame, 30 a second */
        t->act[2] = 0xB; /* piece 11, Zombie_EntranceStart */
    }
}

/* A File 2 zombie coming in by a door starts motion 0x32 (the walk in) and goes on to the next piece; one frame
   only.
   Runs in action 7 (doors), step 4 (Zombie_ComeInByDoor), piece 7.
   Games: File 2 only.
   Versions: Japanese. */
void func_00683E60(Thing *t) {
    t->act[2]++; /* on to the next piece */
    Zombie_SetMotionBlend(t, 0x32, 0);
}

/* A File 2 zombie that has walked out by a door plays its motion until its timer runs out (timer1, 30 a second; set
   by Zombie_AppearAtDoorStart), then walks its route (action 1, step 1).
   Runs every frame it is in action 7 (doors), step 5 (Zombie_WalkOutOfDoor), piece 1 (row 1 of D_00249DE8, in
   zombie_step_pairs_f2.c).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_AppearAtDoorWait(Thing *t) {
    t->moveFlags = 0xC; /* nothing hits it, its motion moves it */
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
    if (--t->timer1 <= 0) { /* 1 a frame, 30 a second */
        Enemy_EnterAction(t, 1, 1); /* walk its route (action 1, step 1) */
    }
}

/* What a File 2 kind 3 zombie does next: it follows its route (action 1, step 23, Zombie_FollowRoute).
   Row 3 of gZombieChoosersAfterAction, gZombieChoosersAfterMove and gZombieChoosersOnWander, which Enemy_EndAction,
   Enemy_SaveOldActionAndEnd and Zombie_StartWander run when an action ends.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_ChooseFollowRoute(ActorF2 *a) {
    a->act[0] = ZOMBIE_ACT_MOVE;
    a->act[1] = 0x17;
}

/* What a File 2 kind 4 zombie does when it starts wandering: it chases its target (action 1, step 4, Zombie_Chase),
   keeping its old action.
   Row 4 of gZombieChoosersOnWander, which Zombie_StartWander runs.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_ChooseChase(Thing *t) {
    Enemy_EnterAction(t, 1, 4);
}

/* After a hard hit, picks how a File 2 zombie reacts, at random from the list for where the hit landed: a stagger
   one way or the other (step 4 of its hit reaction, with act[3] 0 or 1), or no stagger, back to idling
   (action 1, step 0). It groans (sound 0xA) unless byte 74 of its part flags is set.
   Called by Zombie_EnterHitReaction, Zombie_EnterHitReactionByKind and Zombie_StartHurtStep.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_PickStagger(Thing *t) {
    List2 a;
    List2 b;
    s32 r;
    s32 d;
    s32 v;

    /* pick a reaction at random from the list for where the hit landed (D_0023AE58 for hitWhere 0, else D_0023AE5C);
       pick_random_available_motion leaves out any its model has no motion for */
    if (t->hitWhere == 0) {
        a = D_0023AE58;
        r = pick_random_available_motion(t, &a);
    } else {
        b = D_0023AE5C;
        r = pick_random_available_motion(t, &b);
    }
    switch (r) {
    case 0x140: /* entry 0x140: stagger (step 4), first way */
        d = 4;
        v = 0;
        break;
    case 0x141: /* entry 0x141: stagger (step 4), second way */
        d = 4;
        v = 1;
        break;
    default: /* anything else: no stagger; back to idling (action 1, step 0) */
        t->act[0] = ZOMBIE_ACT_MOVE;
        d = 0;
        v = 0;
        break;
    }
    t->act[1] = d;
    t->act[3] = v; /* which way it staggers */
    if (t->parts[74] == 0) { /* byte 74 of its part flags is 0 (not known yet): it groans (sound 0xA of its bank) */
        request_spatial_actor_sound_bank12(t, 0xA, 0);
    }
}

/* A File 2 zombie is hit: starts its hit reaction (action 3) at the step that suits it. Kind 6 (stands at its set's
   place) plays step 6, kind 9 (lies in wait) step 8. Any other picks by how hard the hit was (parts2[0]): light, a
   flinch (and 79 times in 100 a flinch motion of 2 to 5 sets mark 0x10); harder, a fall by side (step 1); hardest, a
   stagger (Zombie_PickStagger), and posture 1 or 2 by which. Returns 1 for the hardest hit, else 0.
   Called by Zombie_ReactToHit.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Zombie_EnterHitReactionByKind(Thing *t) {
    s32 handled = 0;

    t->act[0] = 3; /* action 3: reacting to a hit */
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->unk4 == 6) { /* kind 6 (the zombie that stands at its set's place) */
        t->act[1] = 6; /* Zombie_PlayMotion3FThenEnd */
    } else if (t->unk4 == 9) { /* kind 9 (the zombie that lies in wait) */
        t->act[1] = 8; /* Zombie_LieForTenUpdates */
    } else {
        switch (t->parts2[0]) { /* how hard the hit was (0 light, 1 harder, 2 hardest) */
        case 0: /* a light hit: flinch */
            Zombie_PickFlinchMotion(t);
            /* File 2's flinch motions are 2 to 5. Code note: the test is written as a range of three, then 5. */
            if ((u32)(t->motion - 2) <= 2 || t->motion == 5) {
                if (random_number(1) % 100 > 0x14) { /* 79 times in 100 (a roll of 21 to 99) */
                    t->act[3] |= 0x10; /* mark 0x10 for the flinch step (what it changes is not known yet) */
                }
            }
            break;
        case 1: /* harder: fall by the side it was hit on (step 1, Zombie_PlayFallBySide) */
            t->act[1] = 1;
            break;
        case 2: /* hardest: a stagger, or back to idling */
            Zombie_PickStagger(t);
            if (t->act[3] != 0) { /* posture 1 for the second stagger, else 2 (what they change is not known yet) */
                t->posture = 1;
            } else {
                t->posture = 2;
            }
            handled = 1;
            break;
        }
    }
    return handled;
}

/* 1 when a File 2 zombie is in the middle of a hit reaction (action 3) that a new hit should not cut short: step 2
   or 3 (the falls), 4 (Zombie_FallBySide), 5 (thrown off), 7 or 9 (the falls to the floor); else 0. File 2 numbers
   its steps one higher than File 1 from step 5 on.
   Called by Zombie_IsNotInHitOrDownStep and Zombie_ReactToHit.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static s32 Zombie_IsInHitStep(Thing *t) {
    if (t->act[0] != 3) {
        return 0;
    }
    if (t->act[1] == 2) {
        return 1;
    }
    if (t->act[1] == 3) {
        return 1;
    }
    if (t->act[1] == 4) {
        return 1;
    }
    if (t->act[1] == 5) {
        return 1;
    }
    if (t->act[1] == 7) {
        return 1;
    }
    return t->act[1] == 9;
}

/* 1 when the zombie has no health left and its enemy set says it comes back (respawn 1): it will fade out and come
   back at a respawn point instead of lying where it fell. A second copy of Zombie_IsDeadToRespawnF2.
   Called by Enemy_Wither, Zombie_FallAction, Zombie_FallActionFromStart and Zombie_ThrownOff when a zombie falls.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Zombie_IsDeadToRespawnB(Thing *t) {
    if (t->hp > 0) {
        return 0;
    }
    return gEnemySets[t->set].respawn == 1;
}

/* File 2's Enemy_ResetColour: puts a zombie's colour back to opaque white, all four colour bytes (0xCE4 to 0xCE7 in
   File 2) at 255, after a fade-out, as it comes back into play. zombie_fade_out.c calls it by that name. (A fan's
   label list called the bytes target bytes; the fade code shows they are its colour.)
   Called by Zombie_EntranceGetUp, Zombie_EntranceWait, Zombie_FadeOutAfterMotions and 4 others.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void reset_four_target_bytes_to_ff(ActorF2 *a) {
    a->unkCE6 = 0xFF;
    a->unkCE5 = 0xFF;
    a->unkCE4 = 0xFF;
    a->unkCE7 = 0xFF;
}

/* 1 when a File 2 zombie can start a new hit reaction: it is not in one of Zombie_IsInHitStep's steps, and not down
   (action 4) at step 0 (lying), 2 (lying until it gets up) or 7 to 11 (shrinking, coming back, fading out or
   waiting for a new place); else 0.
   Called by Zombie_ReactToHit.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Zombie_IsNotInHitOrDownStep(Thing *t) {
    if (Zombie_IsInHitStep(t)) {
        return 0;
    }
    if (t->act[0] == ZOMBIE_ACT_DOWNED) {
        if (t->act[1] == 0) {
            return 0;
        }
        if (t->act[1] == 2) {
            return 0;
        }
        if (t->act[1] == 7) {
            return 0;
        }
        if (t->act[1] == 8) {
            return 0;
        }
        if (t->act[1] == 9) {
            return 0;
        }
        if (t->act[1] == 10) {
            return 0;
        }
        if (t->act[1] == 11) {
            return 0;
        }
    }
    return 1;
}

/* Starts a File 2 zombie sliding back to the place it was saved at (action 1, step 0x25 = 37,
   Enemy_SlideToSavedPos20).
   Row 1 of gEnemySlideStarts, which Enemy_StartSlideToSavedPose runs.
   Name: worked out from what it does (0x25: the step it starts).
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_StartStep25(ActorF2 *a) {
    a->act[0] = ZOMBIE_ACT_MOVE;
    a->act[1] = 0x25;
    a->act[2] = 0;
}

/* f2_func_0067C1A0's steps. */
void (*jtbl_00726BE0[5])(Thing *t) = {
    (void (*)(Thing *t))func_0067C1C0, (void (*)(Thing *t))Zombie_TurnSwipeTurn, (void (*)(Thing *t))f2_func_0067C2D0,
    (void (*)(Thing *t))Zombie_TurnToSavedFacingFast, (void (*)(Thing *t))Zombie_FinishMotionFast,
};
