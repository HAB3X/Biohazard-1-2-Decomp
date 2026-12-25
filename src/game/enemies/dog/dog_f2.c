/* FILE 2 ONLY | game > enemies > dog > dog_f2.c */
/* Cerberus, the zombie dog (enemy type 2), File 2: its own switchboards of the hurt, down and hidden actions, and its
   own copies of several steps (flinching, turning from the attacker, falling, waiting hidden, coming back after
   dying), the calm-step choice, the variant choice and the wall test.

   File 2's step tables (step_tables_f2.c) number the steps their own way:
     action 1  moving: 0 idle and look for a target, 1 to be named, 2 react to a target, 3 and 4 to be named,
               5 play animation 0xB then go on, 6 watch the target, 7 to be named, 8 glide to the pose another
               player's machine sent
     action 3  hurt: 0 flinch, 1 turn from the attacker, 2 recoil, 3 fall down, 4 knocked through the air
     action 4  down: 0 fall (animation 0x1F), 1 lie and twitch, 2 get up, 3 fall (animation 0x22), 4 go down
               (animation 0x23), 5 fade away (dead)
     action 5  hidden: 0 wait for its set, 1 run in, 2 wait out a delay, 3 to be named (it follows step 2, as File 1's
               drop-in does), 4 come back after dying
   "To be named": the step's function is not turned into C yet.

   Here the dog's fields are read under raw names: unkCE4 to unkCE7 are its colour, unkCB0 its enemy flags, unkC48 its
   kept hidden step, unkBFC and unkBFD the action and step it left, unkC54 "tell the others", unkC4C its knock-down
   count, unkBF4 the angle to its target, unk11C the one who hit it. The word at 0x249CB0 is the shadow it is given.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"
#include "vu0.h"
#include "options.h"
#include "rwork.h"
#include "enemy.h"
#include "gamecond.h"
#include "item.h"
#include "savedtarget.h"
#include "actor_f2.h"
#include "regis_licker.h"
#include "game_enemies_dog_file_types.h"
#include "game_enemies_dog_decls.h"
#include "enums/act_dog.h"

s32 get_first_room_owner(s32 room);
s8 Actor_AdvanceMotionTracks(ActorD *a, f32 speed);
void Enemy_SendChangedMessage(ActorD *a, s32 action);
void Dog_ChooseAfterHitF2();
void Dog_StartAction(ActorD *a, s32 x, s32 y);
void Dog_StartDown(ActorD *a);
void Dog_ChangeMotion(ActorD *a, s32 motion, f32 start);

/* The record an actor's link at 0x11C points to. */
typedef struct LinkTarget {
    u8 pad0[3];
    s8 kind; /* 0x03 */
} LinkTarget;
u16 Enemy_GetBearingToPlayer();
void Dog_StartStepTimers(ActorD *a);

extern u8 gEnemySetTimer[];
RelocDesc *Epp_LookUpRespawnPoint(u16 room, u16 variant, s32 slot);
s32 Coll_IsBlockedOnGrid0(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);

/* Action 3, hurt: runs the hurt step the dog is in (gDogHurtStepsF2). A dog with no health left can no longer be hit.
   It marks its set as hurt for this frame (a mark kept beside the set's dead mark, which the game clears every frame
   before the enemy runs). On a step's first frame it is drawn at full colour with its shadow.
   Runs every frame while the dog is hurt.
   Name: worked out from what it does.

   How the games differ: File 1 has its own, Dog_RunHurtAction, with no health or shadow lines.

   Games: File 2 only.
   Versions: Japanese. */
void Dog_RunHurtActionF2(ActorD *a) {
    if (a->hp <= 0) {
        a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    }
    gEnemySets[a->set].dead |= 0x10;
    if (a->act[2] == 0) {
        a->visible = 1; /* drawn */
        a->unkCE6 = 0xFF;
        a->unkCE5 = 0xFF;
        a->unkCE4 = 0xFF;
        a->unkCE7 = 0xFF;
        a->shadowDef = *(s32 *)0x249CB0;
    }
    gDogHurtStepsF2[a->act[1]](a);
}

/* Action 3, step 0: the dog flinches from a hit, with one of three animations (0x17, 0x18 or 0x19, picked at random
   by Dog_PickStepVariantF2). When it ends, Dog_ChooseAfterHitF2 decides what follows.
   Runs every frame of the step; you see the dog flinch when you hit it.
   Name: worked out from what it does.

   How the games differ: File 1's flinches are animations 0x1C to 0x1E (Dog_Flinch).

   Games: File 2 only.
   Versions: Japanese. */
void Dog_FlinchF2(ActorD *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        Dog_ChangeMotion(a, a->act[3] + 0x17, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            Dog_ChooseAfterHitF2(a);
        }
        break;
    }
}

/* Action 3, step 1: a hit throws the dog back. It turns back toward whoever hit it, to face them
   (Enemy_GetBearingToPlayer gives the direction from the dog to them), and plays animation 0x1A (thrown back) once,
   then goes down (Dog_StartDown). With no attacker kept it does nothing.
   Runs every frame of the step; you see the dog knocked back by your shot.
   Name: worked out from what it does.

   How the games differ: File 1's Dog_ThrowBackStep plays 0x1F and can tumble off a slope.

   Games: File 2 only.
   Versions: Japanese. */
void Dog_TurnBackToAttackerStepF2(ActorD *a) {
    LinkTarget *target = a->unk11C;

    if (target != NULL) {
        switch (a->act[2]) {
        case 0:
            a->act[2]++; /* on to the next piece */
            Dog_ChangeMotion(a, 0x1A, 0.0f);
            a->rot[1] = Enemy_GetBearingToPlayer(a, target->kind);
            return;
        case 1:
            if (Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
                Dog_StartDown(a);
            }
            break;
        }
    }
}

/* Action 4, down: runs the down step the dog is in (gDogDownStepsF2). On a step's first frame it is drawn at full
   colour with its shadow. A dog with no health left can no longer be hit.
   Runs every frame while the dog is down.
   Name: worked out from what it does.

   How the games differ: File 1 has its own, Dog_RunDownAction, with no health or shadow lines.

   Games: File 2 only.
   Versions: Japanese. */
void Dog_RunDownActionF2(ActorD *a) {
    if (a->act[2] == 0) {
        a->visible = 1; /* drawn */
        a->unkCE6 = 0xFF;
        a->unkCE5 = 0xFF;
        a->unkCE4 = 0xFF;
        a->unkCE7 = 0xFF;
        a->shadowDef = *(s32 *)0x249CB0;
    }
    if (a->hp <= 0) {
        a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    }
    gDogDownStepsF2[a->act[1]](a);
}

/* Action 4, step 0: the dog falls down after a hit (animation 0x1F, its fall, once; the name's "hurt motion" is this
   fall), then lies there or, dead, fades away (Dog_StartDown). Nothing can hit it or aim at it meanwhile.
   Runs every frame of the step; you see the dog fall.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Dog_PlayHurtMotionF2(ActorD *a) {
    a->unkCB0 |= 0x201;
    a->moveFlags |= 4; /* for this frame: nothing can hit it */
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        Dog_ChangeMotion(a, 0x1F, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            Dog_StartDown(a);
        }
        break;
    }
}

/* Action 4, step 3: the dog falls down (animation 0x22, its other fall, once), then lies there or, dead, fades away
   (Dog_StartDown).
   Nothing can hit it or aim at it meanwhile.
   Runs every frame of the step; you see the dog fall.
   Name: worked out from what it does.

   How the games differ: File 1's copy, in dog_action_dispatchers.c, is down step 0 and plays animation 0x26.

   Games: File 2 only.
   Versions: Japanese. */
void Dog_PlayFallMotion(ActorD *a) {
    a->unkCB0 |= 0x201;
    a->moveFlags |= 4; /* for this frame: nothing can hit it */
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        Dog_ChangeMotion(a, 0x22, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            Dog_StartDown(a);
        }
        break;
    }
}

/* Action 5, hidden: runs the hidden step the dog is in (gDogHiddenStepsF2). Nothing can hit it, and players' and
   partners' aim skips it. On a step's first frame its colour is set back to full and it gets its shadow.
   Runs every frame while the dog is hidden.
   Name: worked out from what it does.

   How the games differ: File 1 has its own, Dog_RunHiddenAction, with no shadow line.

   Games: File 2 only.
   Versions: Japanese. */
void Dog_RunHiddenActionF2(ActorD *a) {
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->unkCB0 |= 0x301;
    if (a->act[2] == 0) {
        a->unkCE6 = 0xFF;
        a->unkCE5 = 0xFF;
        a->unkCE4 = 0xFF;
        a->unkCE7 = 0xFF;
        a->shadowDef = *(s32 *)0x249CB0;
    }
    gDogHiddenStepsF2[a->act[1]](a);
}

/* Action 5, step 0: the dog waits, unseen, for its enemy set to be let loose.

   Pieces:
     0  hide the dog
     1  on the machine that runs the room: when the set is released, its hidden step is kept as 2 (step 1 plus 1), the
        other players are told (message 50, the hidden step) and the dog runs in (action 5, step 1)
   Each frame walls do not stop it, nothing can hit it, it is not put on the floor and its animation does not move it.
   Runs every frame of the step; you see nothing until the dog appears.
   Name: worked out from what it does.

   How the games differ: File 1 has its own, Dog_WaitForSignalStep.

   Games: File 2 only.
   Versions: Japanese. */
void Dog_WaitForSignalStepF2(ActorD *a) {
    a->moveFlags |= 5; /* for this frame: walls do not stop it, nothing can hit it */
    a->unkBBC.byte[1] = 1;
    a->unkC9E = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->visible = 0; /* not drawn */
        break;
    case 1:
        if (gGamePlayerNo[0] == get_first_room_owner(a->room)) {
            if (gEnemySets[a->set].released != 0) {

                a->unkC48 = 2;
                gEnemySets[a->set].hiddenStep = 2;
                Enemy_SendChangedMessage(a, 0x32);
                Dog_StartAction(a, 5, 1);
            }
        }
        break;
    }
}

/* Action 5, step 4: a dog that died waits, unseen, to come back.

   Pieces:
     0  hide it and clear its knock-down count
     1  on the machine that runs the room, when its set's wait timer has stopped (it reads 255, "off"): look up the
        room's place for it (Epp_LookUpRespawnPoint, by the room, the room's version and one of the dog's values whose
        use is not known yet). With one, it moves there, its hidden step is kept as 4 (step 3 plus 1), the other
        players are told (message 50) and it goes on to hidden step 3 (dropping in). Without one, the last piece
        (0xFF): it stays hidden for good
   Each frame walls do not stop it, nothing can hit it, it is not put on the floor and its animation does not move it.
   Runs every frame of the step; you see nothing until the dog comes back.
   Name: worked out from what it does.

   How the games differ: File 1's Dog_HiddenReturnStep also gives back its health and colour, and without a place it
   idles where it is.

   Games: File 2 only.
   Versions: Japanese. */
void Dog_HiddenReturnStepF2(ActorD *a) {
    RelocDesc *d;

    a->moveFlags |= 5; /* for this frame: walls do not stop it, nothing can hit it */
    a->unkBBC.byte[1] = 1;
    a->unkC9E = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        a->visible = 0; /* not drawn */
        a->unkC4C = 0;
        break;
    case 1:
        if (gGamePlayerNo[0] == get_first_room_owner(a->room) &&
            gEnemySetTimer[a->set] == 0xFF) {
            d = Epp_LookUpRespawnPoint(a->room, gOptions.roomVariant,
                                                                                       a->unkBCD);
            if (d != NULL) {
                a->pos[0] = d->x;
                a->pos[1] = d->y;
                a->pos[2] = d->z;
                a->rot[1] = d->yaw;
                a->unkC48 = 4;
                gEnemySets[a->set].hiddenStep = 4;
                Enemy_SendChangedMessage(a, 0x32);
                Dog_StartAction(a, 5, 3);
                return;
            }
            a->act[2] = 0xFF;
        }
        break;
    }
}

/* Starts action 1 with a calm step. After step 4 it goes to step 5 (play animation 0xB, then idle). Otherwise it idles
   (step 0) 7 times in 10, starting at the idle step's piece 10, which plays animation 0xE first, when it was roaming;
   or else it roams (step 1).
   Called when the dog calms down.
   Name: worked out from what it does.

   How the games differ: File 1 has its own, Dog_PickIdleStep.

   Games: File 2 only.
   Versions: Japanese. */
void Dog_PickIdleStepF2(ActorD *a) {
    a->unkBFC = a->act[0];
    a->unkBFD = a->act[1];
    a->act[0] = DOG_ACT_RUN_MOVE_ACTION_F2;
    a->act[2] = 0;
    a->act[3] = 0;
    if (a->unkBFC == 1 && a->unkBFD == 4) {
        a->act[1] = 5;
        a->act[3] = 0;
    } else if ((u16)((s32)random_number(1) % 10) < 7) {
        a->act[1] = 0;
        if (a->unkBFC == 1 && a->unkBFD == 1) {
            a->act[2] = 10;
        }
    } else {
        a->act[1] = 1;
    }
    Dog_StartStepTimers(a);
    a->unkC54 = 1;
}

/* Picks the variant (which version of the step; kept with the step) of a step that has one: idling (action 1, step 0)
   picks one of two idle animations at random; a flinch (action 3, step 0) picks one of three.
   Called each time the dog starts a step.
   Name: worked out from what it does.

   How the games differ: File 1's Dog_PickStepVariant also picks a side for its circling step.

   Games: File 2 only.
   Versions: Japanese. */
void Dog_PickStepVariantF2(ActorD *a) {
    if (a->act[0] == DOG_ACT_RUN_MOVE_ACTION_F2 && a->act[1] == 0) {
        a->act[3] = random_number(1) & 1;
    } else if (a->act[0] == DOG_ACT_RUN_HURT_ACTION_F2 && a->act[1] == 0) {
        a->act[3] = random_number(1) % 3;
    }
}

/* Answers 1 when a wall is within the given distance in the direction the dog moves, else 0 (also for no distance or
   no movement).
   Called by steps that stop at walls. Distances are game units.
   Name: worked out from what it does.

   How the games differ: File 1's Dog_IsPathBlocked tests against other kinds of wall (its collision mask is 0x20FFFF,
   File 2's 0x2FFFF; which kinds those are is not known yet) and looks along the floor while tumbling.

   Games: File 2 only.
   Versions: Japanese. */
s32 Dog_IsPathBlockedF2(ActorD *a, f32 dist) {
    Vec3 end;
    s32 hit;
    f32 len;

    if (dist == 0.0f) {
        return 0;
    }
    len = flvecCalcLength(a->vel);
    if (len <= 0.0f) {
        return 0;
    }
    Vec3_Scale((f32 *)&end, a->vel, dist / len);
    Vec3_Add((f32 *)&end, (f32 *)&end, a->pos);
    return Coll_IsBlockedOnGrid0(a->pos, (f32 *)&end, 0x2FFFF, 0, &hit) != 0;
}
