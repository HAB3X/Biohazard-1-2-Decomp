/* FILE 2 ONLY | game > player > player_30_f2.c */
/* File 2's pieces of several monsters (most not identified yet; the scissortail's are named), some player pieces (the
   virus gauge, killing our player for a script, eight bonus rolls for a weapon, leaving a room for a moment, online
   claims) and a few room jobs. Each opening says which table its function sits in or who calls it.

   A monster or character runs one action at a time (act[0]: 1 normal moves, 2 attacking or aiming, 3 hurt, 4 dead, 5
   hidden), a step of that action (act[1]) and pieces of the step (act[2]). Frames: 30 a second. A count written in
   60ths of a second is divided by gFrameStep (2 in normal play; 1 only in File 2's COLLECTION, at 60 a second) to give
   frames; a plain count that drops by 1 each frame is in frames. Distances and places are in game units; turns are
   0x10000 to a full turn.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "actord.h"
#include "enemy.h"
#include "gamedecl.h"
#include "vu0.h"
#include "gamecond.h"
#include "item.h"
#include "options.h"
#include "rwork.h"
#include "sce.h"
#include "actor_f2.h"
#include "zone.h"
#include "game.h"
#include "job.h"
#include "object.h"
#include "thing.h"
#include "enemy_set_routes.h"
#include "enemy_set_routes_f2.h"
#include "roomslot.h"
#include "game_player_commands_decls.h"
#include "game_player_types.h"
#include "game_player_f2_decls.h"
#include "game_not_sorted_yet_f2_decls.h"
#include "player_30_f2_decls.h"
#include "enums/item_id.h"
#include "enums/actor_type.h"
void Player_Step(DrawObjFull *o);

/* Two step ids picked at random. */

s8 Actor_AdvanceMotionTracks(ActorD *a, f32 speed);
void Actor_SetTrackRestartMarks(ActorD *a);
void Actor_ChangeMotionSlow(ActorD *a, s32 motion, f32 start);
s32 Enemy_PickTarget(ActorD *a, s32 range);
void func_005D8C20(ActorD *a);
void Enemy_UpdateRouteGoal(ActorD *a, s32 mode, s8 slot);
void Scissortail_StartMotion(ActorD *a, s32 motion);
void reroll_actor_step(ActorD *a);
s32 Enemy_LookForTarget(ActorD *a);
void Scissortail_PlayMotion6(ActorD *a);
void Scissortail_ReactToTarget(ActorD *a);
void Enemy32_ChooseNextAction(ActorD *a);
void or_primary_motion_track_flags_82(ActorD *a);
void Enemy_SendChangedMessage(ActorD *a, s32 x, s32 slot, s32 y);

/* The fields of an actor that a hold-and-restore handler keeps from 0xCBC: the pose to put back, the per-frame step
   toward it and the state to resume. */
typedef struct SavedPose {
    u8 padBase[0xCBC];
    f32 pos[3]; /* 0xCBC */
    f32 step[3]; /* 0xCC8 */
    s16 timer; /* 0xCD4 */
    s16 yaw; /* 0xCD6 */
    s16 yawStep; /* 0xCD8 */
    u8 act[4]; /* 0xCDA */
    s16 unkC; /* 0xCDE */
    s16 unkE; /* 0xCE0 */
} SavedPose;
extern void (*D_0071C450[])(ActorD *);
extern void (*D_249AD0[2])(ActorD *, s32);
extern void (*D_249AD8[2])(ActorD *);

void func_005D9490(ActorD *a);
void func_005D9440(ActorD *a);
void Enemy_StartMotionF2(ActorD *a, s16 motion, f32 start, f32 blend);

/* A model's bones as Actor_GetPartPosition reads them: their pointers are at 0x820 of the actor's model, the position
   of each at 0x30. */
typedef struct Located {
    u8 pad0[0x30];
    Vec3 pos; /* 0x30 */
} Located;

typedef struct LocatedList {
    u8 pad0[0x820];
    Located *item[1]; /* 0x820 */
} LocatedList;

/* A room object (a row of gRoomObjects): its place on the objects' grid in tiles and half tiles, and its item object.
   */
typedef struct DirRecord {
    s8 active; /* 0x00 */
    u8 unk1[0x15];
    s8 dx; /* 0x16 */
    s8 dz; /* 0x17 */
    u8 unk18[5];
    s8 hx; /* 0x1D */
    u8 unk1E;
    s8 hz; /* 0x1F */
    u8 unk20[0x2C - 0x20];
    ItemObj *obj; /* 0x2C */
} DirRecord;
void Char_DropHeldItems(ActorD *a, s32 x);
s32 Char_FindItemSlot(ActorD *a, u16 id);
void Char_SaveStart(ActorD *a);
void Char_UpdateMatrix(ActorD *a);
void Char_RotatedDisplacement(ActorD *a);
void Scissortail_SetStepTimersF2();
s32 is_locally_controlled_actor(ActorD *a);
s32 select_interaction_response_code_from_actor_policy_and_contact_candidate(ActorD *t, s32 range, s32 a, f32 far);
void Char_SendOwnUpdate(DrawObjFull *o, u8 kind);
s32 Char_ItemActionBlocked(ActorD *a, u8 what);
void start_motion_on_all_tracks_set_two(ActorD *a, s32 motion, f32 start, f32 blend);
void Char_StartMotion(ActorD *a, s16 id, f32 start, f32 blend);
void Char_SendUpdate(ActorD *a, s32 x);
void Char_RunAction(ActorD *a);
s8 Enemy_BothOnUnmarkedFloor(s32 id);
s32 Char_CannotBeDisturbed(ActorF2 *a);

/* The slot update message: the slot, whether it is set, and how often it was set. */

void Player_StepReduced(Npc *n);
void Npc_RunTalk(Npc *n);
void func_00703730(Npc *n);

extern void (*jtbl_0074FF90[])(Thing *t);
extern void (*jtbl_24A410)(Thing *t);
extern void (*jtbl_24A570)(Thing *t);

/* Step 0 of the step table D_0071C400 (one File 2 monster's; which is not worked out yet): the monster stands idle with
   animation 0. Runs once a frame while the step lasts.
   Pieces (act[2]):
     0  start animation 0; when it has just come into the room (its last action was 0) it first waits 60 / gFrameStep
        frames (one second) before it looks for anyone. Variant 4 (unk4) goes straight to piece 2
     1  each time the animation comes round, count timer1 down; when it is spent, pick the next step by variant
        (func_005D8C20). Between rounds, once the first wait is over and it finds a target (Enemy_PickTarget),
        Enemy32_ChooseNextAction picks what to do about it
     2  play the animation to its end, then start action 2, step 4
   In: a, the monster. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_StepIdle(ActorD *a) {
    s16 left;
    s16 wait;

    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        Actor_ChangeMotionSlow(a, 0, 0.0f);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        if (a->unk4 == 4) {
            a->act[2] = 2;
        }
        if (a->unkBFC == 0) {
            a->timer0 = 0x3C / gFrameStep;
        } else {
            a->timer0 = 0;
        }
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(a, 1.0f) == 2) {
            left = a->timer1 - 1;
            a->timer1 = left;
            if (left <= 0) {
                func_005D8C20(a);
            }
        } else {
            wait = a->timer0;
            if (wait > 0) {
                a->timer0 = wait - 1;
            } else if (Enemy_PickTarget(a, 0xFA) != 0) {
                Enemy32_ChooseNextAction(a);
            }
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            Actor_SetAction(a, 2, 4);
        }
        break;
    }
}

/* Step 1 of the same table D_0071C400: the monster walks its route through the room (animation 3). Runs once a frame
   while the step lasts; the player sees it wander.
   Pieces (act[2]):
     0  start animation 3 and, in a room with route points, set its next route point (afresh unless it was already
        walking: its last action and step were 1, 1)
     1  count its walk time (timer1, frames) down; when it runs out pick the next step by variant (func_005D8C20); when
        it finds a target, Enemy32_ChooseNextAction picks what to do; else keep heading for its route point (goal, at
        0xC60), turning by at most its turn speed a frame
   In: a, the monster. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_StepFollowRoute(ActorD *a) {
    s16 left;

    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        Actor_ChangeMotionSlow(a, 3, 0.0f);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        if (gNavNodeCount > 0) {
            if (a->unkBFC != 1 || a->unkBFD != 1) {
                Enemy_UpdateRouteGoal(a, 0, a->unkBB5);
            } else {
                Enemy_UpdateRouteGoal(a, 1, a->unkBB5);
            }
        }
        break;
    case 1:
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left < 0) {
            func_005D8C20(a);
        } else if (Enemy_PickTarget(a, 0xFA) != 0) {
            Enemy32_ChooseNextAction(a);
        } else if (gNavNodeCount > 0) {
            Enemy_UpdateRouteGoal(a, 1, a->unkBB5);
            a->rot[1] += S16_ClampAbs(Geom_HeadingTo(a->pos, a->unkC60) - a->rot[1], a->unkBF6);
        }
        Actor_AdvanceMotionTracks(a, gEnemySpeeds[a->unkBB8.byte[1]][0]); /* move the animation on by one frame */
        break;
    }
}

/* Step 1 of the water monster's table D_007186E0: the same walk as Enemy_StepFollowRoute with animation 1. When its
   walk time runs out it goes back to idling (Enemy_ResetToIdle); when it finds a target, Enemy16_ChooseStep
   picks what to do and, when unhurt (top byte of its flag word 0), it calls out (sound 4 or 5 at random); else it heads
   for its route point.
   In: a, the monster. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_0058BB30(ActorD *a) {
    s16 left;

    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        Char_StartMotionIfNew((DrawObjFull *)a, 1, 0.0f);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        if (gNavNodeCount > 0) {
            if (a->unkBFC != 1 || a->unkBFD != 1) {
                Enemy_UpdateRouteGoal(a, 0, a->unkBB5);
            } else {
                Enemy_UpdateRouteGoal(a, 1, a->unkBB5);
            }
        }
        break;
    case 1:
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left <= 0) {
            Enemy_ResetToIdle((Thing *)a);
        } else if (Enemy_PickTarget(a, 0xFA) != 0) {
            Enemy16_ChooseStep((Thing *)a);
            if (a->unkBB8.byte[3] == 0) {
                request_spatial_actor_sound_bank12((DrawObjFull *)a, (random_number(1) & 1) + 4, 0);
            }
        } else if (gNavNodeCount > 0) {
            Enemy_UpdateRouteGoal(a, 1, a->unkBB5);
            a->rot[1] += S16_ClampAbs(Geom_HeadingTo(a->pos, a->unkC60) - a->rot[1], a->unkBF6);
        }
        Actor_AdvanceMotionTracks(a, gEnemySpeeds[a->unkBB8.byte[1]][0]); /* move the animation on by one frame */
        break;
    }
}

/* Step 7 of the table D_0071C400: the monster turns to face its target. Runs once a frame while the step lasts.
   Pieces (act[2]):
     0  turn right (animation 8) when the target is to that side (unkBF4, the target's angle from straight ahead, above
        0), else left (animation 7), at gFrameStep x 0x4000 / 154 turn units a frame (212 at 30 a second, about a 300th
        of a turn)
     1  turn each frame; when the animation ends, or the target is within 0x800 (about 11 degrees) of straight ahead,
        Enemy32_ChooseNextAction picks what to do
   In: a, the monster. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_StepTurnToFace(ActorD *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        if (a->unkBF4 > 0) {
            a->unk9A = (gFrameStep << 14) / 154;
            Actor_ChangeMotionSlow(a, 8, 0.0f);
        } else {
            a->unk9A = -(gFrameStep << 14) / 154;
            Actor_ChangeMotionSlow(a, 7, 0.0f);
        }
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    case 1:
        a->rot[1] += a->unk9A;
        if (Actor_AdvanceMotionTracks(a, 1.0f) > 0 || (a->unkBF4 < 0x800 && a->unkBF4 > -0x800)) {
            Enemy32_ChooseNextAction(a);
        }
        break;
    }
}

/* Step 0xC of the table D_0071C400. Every frame it sets player flag 0x2B while the monster is nearer the room's one end
   than z 4500 (game units), else clears it (what the flag does is not worked out yet). The monster stands with
   animation 0; once event flag 0x5E is down it goes on to action 1, step 0xB.
   In: a, the monster. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_005D6240(ActorD *a) {
    if (a->pos[2] < 4500) {
        PlayerFlag_Put(0x2B, 1, 0);
    } else {
        PlayerFlag_Put(0x2B, 0, 0);
    }
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        Actor_ChangeMotionSlow(a, 0, 0.0f);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    case 1:
        if (!(D_0048FFF8[0] & 0x40000000)) {
            Actor_SetAction(a, 1, 0xB);
        }
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Step 0xD of the table D_0071C400: the monster plays animation 0xC (two marks on its main animation: 2 and 0x80, not
   known yet), then animation 4 while it turns toward a fixed point of the room (D_0071C4A0) by at most its turn speed a
   frame; when that ends it starts action 2, step 4 (an attack). Runs once a frame while the step lasts.
   In: a, the monster. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_005D6320(ActorD *a) {
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(a);
        Actor_ChangeMotionSlow(a, 0xC, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            a->act[2]++; /* on to the next piece */
            Actor_ChangeMotionSlow(a, 4, 0.0f);
            Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
            a->unk9A = 0x24;
        }
        break;
    case 2:
        if (Actor_AdvanceMotionTracks(a, 1.0f) > 0) {
            Actor_SetAction(a, 2, 4);
            break;
        }
        a->rot[1] += S16_ClampAbs(Geom_HeadingTo(a->pos, D_0071C4A0) - a->rot[1], a->unkBF6);
        break;
    }
}

/* Online: the glide of the D_0071C400 monster (its step 0x12) to the place and heading another player's machine sent
   for it, over 20 frames (two thirds of a second), with animation 3: each frame it moves a twentieth of the way and the
   turn; then it is put exactly there and takes the action, step and timers that machine sent. The player sees it slide
   into place.
   In: a, the monster. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_005D6BB0(ActorD *a) {
    SavedPose *s = (SavedPose *)a;
    s16 left;

    a->moveFlags = 5;
    a->unkC9E = 1;
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        s->timer = 0x14;
        s->step[0] = s->step[0] / (f32)s->timer;
        s->step[1] = s->step[1] / (f32)s->timer;
        s->step[2] = s->step[2] / (f32)s->timer;
        s->yawStep /= s->timer;
        Actor_ChangeMotionSlow(a, 3, 0.0f);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    case 1:
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        Vec3_Add(a->pos, s->step, a->pos);
        a->rot[1] += s->yawStep;
        left = s->timer - 1;
        s->timer = left;
        if (left <= 0) {
            *(Vec3 *)a->pos = *(Vec3 *)s->pos;
            a->rot[1] = s->yaw;
            a->act[0] = s->act[0];
            a->act[1] = s->act[1];
            a->act[2] = s->act[2];
            a->act[3] = s->act[3];
            a->timer0 = s->unkC;
            a->timer1 = s->unkE;
        }
        break;
    }
}

/* Action 2 of the same monster (entry 2 of its action table D_0071C3E0): once a frame it runs the current step from
   D_0071C450. On a step's first frame it shows the monster fully solid (unkCE7 255). Once the monster is not in its
   group's room any more, it is hidden and goes to action 5, step 6 (gone).
   In: a, the monster. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_005D6D30(ActorD *a) {
    if (a->act[2] == 0) {
        a->visible = 1; /* drawn */
        a->unkCE7 = 0xFF;
    }
    D_0071C450[a->act[1]](a);
    if (a->room != gEnemySets[a->set].room) {
        a->visible = 0; /* not drawn */
        a->act[0] = 5;
        a->act[1] = 6;
        a->act[3] = 0;
        a->act[2] = 0;
    }
}

/* Action 3 of the same monster (entry 3 of D_0071C3E0): the same as func_005D6D30 with the steps D_249AD0, which are
   also given the group's number. Every frame it marks its group as hurt (gEnemySets flag 0x10); on a step's first frame
   it also turns its touch test on.
   In: a, the monster. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_005D79A0(ActorD *a) {
    s32 id = a->set;

    gEnemySets[id].dead |= 0x10;
    if (a->act[2] == 0) {
        a->visible = 1; /* drawn */
        a->unkCE7 = 0xFF;
        a->contactFlags |= 1;
    }
    D_249AD0[a->act[1]](a, id);
    if (a->room != gEnemySets[a->set].room) {
        a->visible = 0; /* not drawn */
        a->act[0] = 5;
        a->act[1] = 6;
        a->act[3] = 0;
        a->act[2] = 0;
    }
}

/* Action 4 of the same monster (entry 4 of D_0071C3E0): the same as func_005D6D30 with the steps D_249AD8. Nothing can
   hit it, and players' and partners' aim skips it (enemyFlags 0x301); on a step's first frame it also turns its touch
   test on.
   In: a, the monster. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_005D7BF0(ActorD *a) {
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->unkCB0 |= 0x301;
    if (a->act[2] == 0) {
        a->visible = 1; /* drawn */
        a->unkCE7 = 0xFF;
        a->contactFlags |= 1;
    }
    D_249AD8[a->act[1]](a);
    if (a->room != gEnemySets[a->set].room) {
        a->visible = 0; /* not drawn */
        a->act[0] = 5;
        a->act[1] = 6;
        a->act[3] = 0;
        a->act[2] = 0;
    }
}

/* Picks the next step of the D_0071C400 monster by its variant (unk4): variant 0 walks a route (step 2) or step 9 at
   random; variants 4, 2 and 3 each pick by where they stand in the room (func_005D9440, func_005D9490,
   Enemy32_ChooseNearStep); any other variant walks its route (step 1). Enemy_StepIdle and Enemy_StepFollowRoute call
   it when their time runs out.
   In: a, the monster. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_005D8C20(ActorD *a) {
    switch (a->unk4) {
    case 0:
        if (random_number(1) & 1) {
            Actor_SetAction(a, 1, 9);
        } else {
            Actor_SetAction(a, 1, 2);
        }
        break;
    case 4:
        func_005D9440(a);
        break;
    case 2:
        func_005D9490(a);
        break;
    case 3:
        Enemy32_ChooseNearStep(a);
        break;
    default:
        Actor_SetAction(a, 1, 1);
        break;
    }
}

/* Variant 4's next step (func_005D8C20): nearer the room's one end than z 3900 (game units) it attacks (action 2, step
   4); else action 1, step 0xD (func_005D6320: turn to the fixed point, then attack).
   In: a, the monster. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_005D9440(ActorD *a) {
    if (a->pos[2] < 3900) {
        Actor_SetAction(a, 2, 4);
    } else {
        Actor_SetAction(a, 1, 0xD);
    }
}

/* Variant 2's next step (func_005D8C20). While event flag 0x5E is up: step 0xC (func_005D6240) nearer the room's one
   end than z 4000, else step 0xB. Otherwise: when its group's script step is 1 and it is nearer than z 3400 it starts
   step 9; it keeps step 9 or 0xB if it is in one; else it takes step 9 when it faces within a quarter turn of straight
   up the room (heading 0), and step 0xB when not. What steps 9 and 0xB look like is not worked out yet.
   In: a, the monster. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_005D9490(ActorD *a) {
    s32 step;

    if (*(s32 *)0x48FFF8 & 0x40000000) { /* event flag 0x5E (in gEventFlags) */
        if (a->pos[2] < 4000.0f) {
            Actor_SetAction(a, 1, 0xC);
            return;
        }
        Actor_SetAction(a, 1, 0xB);
        return;
    }
    if (gEnemySets[a->set].scriptStep == 1 && a->pos[2] < (f32)0xD48) {
        Actor_SetAction(a, 1, 9);
    }
    if (a->act[0] == 1) {
        step = a->act[1];
        if (step == 9 || step == 0xB) {
            Actor_SetAction(a, 1, step);
            return;
        }
    }
    if (a->rot[1] > -0x4000 && a->rot[1] < 0x4000) {
        Actor_SetAction(a, 1, 9);
        return;
    }
    Actor_SetAction(a, 1, 0xB);
}

/* Picks the D_0071C400 monster's next step of action 1 once it has a target: step 7 (turn to face it) when the target
   is more than an eighth of a turn (0x2000) to either side; when it is within 600 game units, one of two steps from
   D_249ADC at random; else step 4. Nothing names this function in the C yet.
   In: a, the monster. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_PickAttackStep(ActorD *a) {
    Bytes2 steps;

    if (a->unkBF4 < -0x2000 || a->unkBF4 > 0x2000) {
        Actor_SetAction(a, 1, 7);
        return;
    }
    if (a->targetDist < 600.0f) {
        steps = D_249ADC;
        Actor_SetAction(a, 1, steps.v[random_number(1) & 1]);
    } else {
        Actor_SetAction(a, 1, 4);
    }
}

/* Sets a monster's step time when it starts a step (Actor_SetAction): both timers back to 0, then in action 1 a random
   time for some steps, given in 60ths of a second and divided by gFrameStep: steps 1 and 0x11, 3 to 5 seconds; step 3,
   1 to 2 seconds; step 4, 2 to 4 seconds.
   In: a, the monster. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_RollStepTimer(Actor *a) {
    a->timer1 = 0;
    a->timer0 = 0;
    if (a->act[0] == 1) {
        switch (a->act[1]) {
        case 0:
            a->timer1 = 0;
            break;
        case 1:
        case 0x11:
            a->timer1 = (random_number(1) % 120 + 0xB4) / gFrameStep;
            break;
        case 3:
            a->timer1 = (random_number(1) % 60 + 0x3C) / gFrameStep;
            break;
        case 4:
            a->timer1 = (random_number(1) % 120 + 0x78) / gFrameStep;
            break;
        }
    }
}

/* Starts a monster's animation with a slow blend of 40 animation frames (16 x gFrameStep for animation 0x10), unless it
   already plays; then it only moves the animation on one frame. Many of the D_0071C400 monster's steps use it.
   In: a, the monster; motion, the animation; start, its first frame. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Actor_ChangeMotionSlow(ActorD *a, s32 motion, f32 start) {
    f32 blend = 40.0f;

    if (a->motion != motion) {
        if (motion == 0x10) {
            blend = 16.0f * gFrameStep;
        }
        Enemy_StartMotionF2(a, motion, start, blend);
        return;
    }
    Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
}

/* Sends a roaming monster on to its next room, on the machine that runs its group (Room_ActorIsOurs). The monster's
   route through the rooms (D_00753180) gives where it goes: in room 4 when unhurt (top flag byte 0) its route position
   is looked up from the room, else moved on one stop. Then EnemySet_SendToRoom moves it to the room, with its
   route's room for its number (unkBC4 byte 1), and its "waiting for another machine" byte (unkBC4 byte 3) is cleared.
   On any other machine that byte is set. Nothing names this function in the C yet.
   In: a, the monster. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_005DA620(ActorD *a) {
    if (Room_ActorIsOurs(2, a->set)) {
        if (a->unkBB8.byte[3] == 0 && a->room == 4) {
            gEnemySets[a->set].unk3B[5] = Route_FindRoom(D_007530B1[a->unkBC4.byte[1]][0], D_00753180);
        } else {
            EnemySet_AdvanceRouteCursor(&gEnemySets[a->set], D_00753180);
        }
        EnemySet_SendToRoom(a, D_007530B1[a->unkBC4.byte[1]][0], a->unkBC4.byte[1], 0x23);
        a->unkBC4.byte[3] = 0;
    } else {
        a->unkBC4.byte[3] = 1;
    }
}

/* The room an enemy group goes to next on its route through the rooms (D_00753180: five stops of two bytes, the room
   and the next room). It first turns an unset route position (0xFF) into 0. A group in room 4 whose posture byte is 0
   goes to room 5. Else it looks from the group's route position on (wrapping after five stops) for its room; the next
   room is that stop's second byte, or the route's first room when that is not above 0. func_005DA710 calls it.
   In: set, the enemy group. Out: the next room, or -1 when its room is not on the route.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s8 EnemySet_NextRouteRoom(EnemySet *set) {
    s8 result = -1;
    u8 idx;
    s32 i;
    s32 k;

    if (set->unk3B[5] == 0xFF) {
        set->unk3B[5] = 0;
    }
    if (set->posture == 0 && set->room == 4) {
        return 5;
    }
    idx = set->unk3B[5];
    if (idx >= 0 && idx < 5 && D_00753180[idx] == set->room) {
        result = D_00753181[idx];
        if (result <= 0) {
            result = D_00753180[0];
        }
    } else {
        for (i = 0; i < 5; i++) {
            k = (idx + i) % 5;
            if (D_00753180[k] == set->room) {
                result = D_00753181[k];
                if (result <= 0) {
                    result = D_00753180[0];
                }
                break;
            }
        }
    }
    return result;
}

/* Entry 0 of the step table D_00719220 (a File 2 thing not worked out yet), once a frame: it cannot be hit, walls do
   not stop it, and no one aims at it. In its first action (action 0) it shows itself and starts animation 0x64 on every
   animation layer, then moves to action 1; after that it only plays the animation on.
   In: a, the thing. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_0060FFA0(ActorD *a) {
    a->moveFlags = 0x17;
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->unkBBC.byte[1] = 0;
    a->unkCB0 |= 0x301;
    switch (a->act[0]) {
    case 0:
        a->act[0]++;
        a->visible = 1; /* drawn */
        a->unk54F = 0;
        start_motion_on_all_tracks_set_two(a, 0x64, 0.0f, 0.0f);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    default:
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* File 2's button check while a character lies in action 1's steps 0x13, 0x14, 0x47 or 0x62 (table D_0071ED30): when it
   may get up (unkCEA bit 0x80) and the player presses any of the buttons in 0xF3F (the moves, run, the action button,
   aim and use item), it gets up: marks it (unkCEA bit 0x20), goes back to standing (action 1, step 0, piece 1) with the
   standing animation over 10 frames, tells the other machines, and runs its action at once.
   In: a, the character. Out: 1 when it got up, else 0.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 Char_WakeOnButton(ActorD *a) {
    if (a->unkCEA & 0x80) {
        if (a->unkF90 & 0xF3F) {
            a->unkCEA |= 0x20;
            a->motionKind = 0; /* what others see it doing: nothing special */
            a->unk544 &= ~1;
            /* Back to action 1 (moving about normally), standing. */
            a->act[0] = 1;
            a->act[1] = 0;
            a->act[2] = 1;
            a->act[3] = 0;
            Char_SaveStart(a); /* remember where it stands as this begins */
            Char_StartMotion(a, 0x2050, 0.0f, 10.0f); /* the standing animation, blended in over 10 frames */
            Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
            Char_SendUpdate(a, 1); /* (online) send its new step to the other players' machines */
            Char_RunAction(a);
            return 1;
        }
    }
    return 0;
}

/* The scissortail turns on the spot (step 3 of its moving action, D_0071F680). Runs once a frame while the step lasts.
   Pieces (act[2]):
     0       turn right with animation 0x11 when its way (act[3]) is not 0, else left with animation 0x10, at 0xB6 turn
             units a 60th of a second (about a 180th of a turn a frame)
     1       turn each frame; when its time (timer1, frames) runs out pick a new moving step (reroll_actor_step); when
             it finds a target (Enemy_LookForTarget), choose what to do about it (Scissortail_ReactToTarget)
     0xA-0xB its animation 6 to its end, then back to piece 0 (Scissortail_PlayMotion6)
   In: a, the scissortail. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_0062A6D0(ActorD *a) {
    s16 left;

    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        if (a->act[3] != 0) {
            a->unk9A = gFrameStep * 0xB6;
            Scissortail_StartMotion(a, 0x11);
        } else {
            a->unk9A = gFrameStep * -0xB6;
            Scissortail_StartMotion(a, 0x10);
        }
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    case 1:
        a->rot[1] += a->unk9A;
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left < 0) {
            reroll_actor_step(a);
        } else if (Enemy_LookForTarget(a) != 0) {
            Scissortail_ReactToTarget(a);
        }
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        break;
    case 0xA:
    case 0xB:
        Scissortail_PlayMotion6(a);
        break;
    }
}

/* Step 3 of the File 2 scissortail's action 4 (D_0071F6F0): it lies still, struck down (animation 0x27). Nothing can
   hit it and the players' and partners' aim skips it. It forgets its targets and plays animation 0x27 until its time
   (timer1, frames) runs out, then gets up (action 4, step 1). Piece 5 (set from outside) starts the animation again.
   In: a, the scissortail. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_0062D320(ActorD *a) {
    s16 left;

    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->unkCB0 |= 0x201;
    a->moveFlags |= 4; /* for this frame: nothing can hit it */
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        Scissortail_StartMotion(a, 0x27);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        Enemy_ForgetTargets(a);
        break;
    case 1:
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left < 0) {
            Scissortail_SetAction(a, 4, 1);
        }
        Actor_AdvanceMotionTracks(a, 1.0f); /* move the animation on by one frame */
        break;
    case 5:
        a->act[2] = 1;
        Scissortail_StartMotion(a, 0x27);
        Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
        break;
    }
}

/* Step 4 of the File 2 scissortail's action 4: it fades away. Nothing can hit it and the aim skips it; its animation is
   held still. Runs once a frame while the step lasts.
   Pieces (act[2]):
     0  set both timers to 60 / gFrameStep frames (one second)
     1  fade its colours and see-through amount from full to none as the time runs down; when it is spent, go to action
        5, step 0 (hidden), mark its own and its group's hidden step as 1 and tell the other machines (message 0x32)
   In: a, the scissortail. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Scissortail_StepFadeOut(ActorD *a) {
    s16 left;
    s32 q;
    s32 slot;

    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->unkCB0 |= 0x201;
    a->moveFlags |= 4; /* for this frame: nothing can hit it */
    switch (a->act[2]) {
    case 0:
        a->act[2]++; /* on to the next piece */
        q = 0x3C / gFrameStep;
        a->timer0 = q;
        a->timer1 = q;
        break;
    case 1:
        left = a->timer1 - 1;
        a->timer1 = left;
        if (left <= 0) {
            Scissortail_SetAction(a, 5, 0);
            a->unkC48 = 1;
            slot = a->set;
            gEnemySets[slot].hiddenStep = 1;
            Enemy_SendChangedMessage(a, 0x32, slot, 1);
        } else {
            q = (a->timer1 * 0xFF) / a->timer0;
            a->unkCE6 = q;
            a->unkCE5 = q;
            a->unkCE4 = q;
            a->unkCE7 = q;
        }
        break;
    }
    Actor_AdvanceMotionTracks(a, 0.0f); /* speed 0: hold the animation still */
}

/* Picks a new moving step for the scissortail (action 1), keeping the old action and step: from steps 0 to 3 it takes a
   new one at random (step 2 thirteen times in 16, else 0, 1 or 3); from any other step, step 0. Coming from action 1,
   step 5 it starts at piece 0xA (its animation 6 first). Then Scissortail_SetStepTimersF2 runs and the change is
   marked to send to the other machines (message 7).
   In: a, the scissortail. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void reroll_actor_step(ActorD *a) {
    a->unkBFC = a->act[0];
    a->unkBFD = a->act[1];
    a->act[0] = 1;
    a->act[2] = 0;
    a->act[3] = 0;
    if (a->act[0] == 1 && a->act[1] >= 0 && a->act[1] < 4) {
        switch (random_number(1) & 0xF) {
        case 0:
            a->act[1] = 0;
            break;
        case 1:
            a->act[1] = 1;
            break;
        case 2:
            a->act[1] = 3;
            break;
        default:
            a->act[1] = 2;
            break;
        }
    } else {
        a->act[1] = 0;
    }
    if (a->unkBFC == 1) {
        if (a->unkBFD == 5) {
            a->act[2] = 0xA;
        }
    }
    Scissortail_SetStepTimersF2(a);
    a->unkC54 = 7;
}

/* The File 2 scissortail chooses what to do about its target (Scissortail_ReactToTarget asks), from the answer of
   select_interaction_response_code_from_actor_policy_and_contact_candidate (how it sees the target):
     1   step 6 ten times in 16, else step 7
     3   attack (Scissortail_ChooseTargetActionF2) ten times in 16 when the target is not down or dying (status bits
         0x8DC8) and it was not just attacking; else step 5 when the target is within its reach (unkBD4), or step 4
     4   attack (Scissortail_ChooseTargetActionF2)
     any other   step 4
   All the steps are of action 1. What steps 4 to 7 look like is not worked out yet.
   In: a, the scissortail. Out: the answer, or 0 without a target.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 choose_response_action(ActorD *a) {
    ActorD *t = a->target;
    s32 code;

    if (t == NULL) {
        return 0;
    }
    a->act[2] = 0;
    a->act[3] = 0;
    code = (s8)select_interaction_response_code_from_actor_policy_and_contact_candidate(a, 0x2AA8, 0x19, a->unkBD8);
    switch (code) {
    case 1:
        a->act[0] = 1;
        if ((random_number(1) & 0xF) < 0xA) {
            a->act[1] = 6;
        } else {
            a->act[1] = 7;
        }
        break;
    case 3:
        if ((random_number(1) & 0xF) < 0xA && !(t->unkBB8.word & 0x8DC8) && a->unkBFC != 2) {
            Scissortail_ChooseTargetActionF2(a);
        } else if (a->targetDist <= a->unkBD4) {
            a->act[0] = 1;
            a->act[1] = 5;
        } else {
            a->act[0] = 1;
            a->act[1] = 4;
        }
        break;
    case 4:
        Scissortail_ChooseTargetActionF2(a);
        break;
    default:
        a->act[0] = 1;
        a->act[1] = 4;
        break;
    }
    return code;
}

/* Picks the File 2 scissortail's next step after a hurt step (Scissortail_RecoilThenRecover and others): with health
   left it goes back to moving about (action 1, step 0) when it was in step 1, else it answers the hit
   (Scissortail_ReactToHit); with none left it dies (action 4, step 2).
   In: a, the scissortail. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Scissortail_PickNextStep(ActorD *a) {
    if (a->hp > 0) {
        if (a->act[1] == 1) {
            Scissortail_SetAction(a, 1, 0);
        } else {
            Scissortail_ReactToHit(a);
        }
    } else {
        Scissortail_SetAction(a, 4, 2);
    }
}

/* Keeps a scissortail hidden in hiding until it pounces: while its group's script step is set and it is not in action
   1, step 9 or 0xA, it is hidden and cannot be hit. The machine that runs its room counts its wait (timer3) down; when
   that runs out it leaps out at a target it finds (action 1, step 0xA), or waits again 180 / gFrameStep frames (3
   seconds). Nothing names this function in the C yet.
   In: a, the scissortail. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_00630260(ActorD *a) {
    u8 slot = a->set;
    s16 left;

    if (gEnemySets[slot].scriptStep != 0) {
        if (a->act[0] == 1) {
            if (a->act[1] == 9 || a->act[1] == 0xA) {
                return;
            }
        }
        a->visible = 0; /* not drawn */
        a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
        if (gGamePlayerNo[0] == get_first_room_owner(a->room)) {
            left = a->timer3 - 1;
            a->timer3 = left;
            if (left < 0) {
                if (Enemy_PickTarget(a, 0xFA) != 0) {
                    Scissortail_SetAction(a, 1, 0xA);
                    return;
                }
                a->timer3 = 0xB4 / gFrameStep;
            }
        }
    }
}

/* Starts the animation for a monster's step, at once: animation 0x27 in action 4 (dying), 0 in action 5 (hidden), else
   the animation numbered by its way (act[3]); then all its animation layers start over. Nothing names this function in
   the C yet.
   In: a, the monster. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_00630BD0(ActorD *a) {
    s32 motion;

    if (a->act[0] == 4) {
        Enemy_StartMotionF2(a, 0x27, 0.0f, 0.0f);
    } else if (a->act[0] == 5) {
        Enemy_StartMotionF2(a, 0, 0.0f, 0.0f);
    } else {
        motion = a->act[3];
        Enemy_StartMotionF2(a, (s16)motion, 0.0f, 0.0f);
    }
    Actor_SetTrackRestartMarks(a); /* mark every animation layer to start over */
}

/* Gives where one part of a model is (a bone, numbered idx: a head, a hand), or the character's own place when it has
   no model or no parts. Char_UpdateHeadLook (where to look) and Crow_PeckGrabbedPlayer use it.
   In: a, the character; idx, the part's number; out, the place to fill. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Actor_GetPartPosition(ActorD *a, u8 idx, Vec3 *out) {
    LocatedList *list = a->model;
    Located **tbl = list->item;
    Vec3 *p;

    if (list == NULL) {
        p = (Vec3 *)a->pos;
    } else if (list->item[0] != NULL) {
        p = &tbl[idx]->pos;
    } else {
        p = (Vec3 *)a->pos;
    }
    *out = *p;
}

/* Lets a player use the item in hand while a monster holds them and they struggle (action 5; Net_ReportHit and the
   struggle code call it). When they may (status bit 0x800000, set by choose_actor_gauge_flag) and press either aim
   button (0x440: aim at the nearest, or at nothing; an offline computer partner counts as pressing them), and the item
   in hand can be used so (gWeapons flag 0x800, but not 0x400000) and has some left, it marks the use (top bit of
   unkCE5).
   In: a, the character. Out: 1 when the use is ready, else 0.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 ready_held_item_use(ActorD *a) {
    s32 item;
    s32 flags;

    if (a->act[0] != 5) {
        return 0;
    }
    if (!(a->unkBBC.word & 0x800000)) {
        return 0;
    }
    if (a->type == ACTOR_TYPE_PLAYER && is_session_offline() == 1 && a->unkBB4 != 0 && (a->unkBBC.word & 0x800000)) {
        a->unkF90 |= 0x440;
    }
    if (a->unkF90 & 0x440) {
        item = a->unkC8C;
        if (item != 0) {
            flags = *(s32 *)gWeapons[a->unkCB8];
            if (flags & 0x800) {
                if (flags & 0x400000) {
                    return 0;
                }
                if (gRoomItems[(u8)item].count != 0) {
                    *(s8 *)&a->unkCE5 |= ~0x7F;
                    return 1;
                }
            }
        }
    }
    return 0;
}

/* At the start of a struggle (Player_StepStruggle, Struggle_RunStepF2): decides whether the player may use the item in
   hand while held (status bit 0x800000, read by ready_held_item_use). An offline computer partner gets it by chance: a
   random 0 to 99 below its character's number in D_006E6C50; everyone else always gets it.
   In: a, the character. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void choose_actor_gauge_flag(ActorD *a) {
    if (a->type == ACTOR_TYPE_PLAYER) {
        if (is_session_offline() == 1) {
            if (a->unkBB4 != 0) {
                if ((f32)(random_number(1) % 100) < D_006E6C50[a->set]) {
                    a->unkBBC.word |= 0x800000;
                } else {
                    a->unkBBC.word &= ~0x800000;
                }
                return;
            }
        }
    }
    a->unkBBC.word |= 0x800000;
}

/* Asks Char_TakeIfNearer about each other player in turn, passing the reach (range, game units, shrunk by
   each answer), and gives the last answer that was not 0. Char_PickAimTarget (choosing whom to aim at) and
   Player_PutAwayHandItem use it.
   In: a, the character; x, passed on; range, the reach. Out: the last answer that was not 0.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_0063A6B0(ActorD *a, s32 x, f32 range) {
    f32 r = range;
    s32 result = 0;
    u32 i;

    for (i = 0; i < gCharacterCount; i++) {
        ActorD *e = &gPlayers[i];

        if (a->kind != e->kind) {
            s32 hit = (s32)Char_TakeIfNearer((DrawObjFull *)a, (DrawObjFull *)e, &r, x);

            if (hit != 0) {
                result = hit;
            }
        }
    }
    return result;
}

/* The same as func_0063A6B0 over every other player and then every NPC. Nothing names this function in the C yet.
   In: a, the character; x, passed on; range, the reach. Out: the last answer that was not 0.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_0063A750(ActorD *a, s32 x, f32 range) {
    f32 r = range;
    s32 result = 0;
    u32 i;
    ActorD *e;

    for (i = 0; i < gCharacterCount; i++) {
        e = &gPlayers[i];
        if (a->kind != e->kind) {
            s32 hit = (s32)Char_TakeIfNearer((DrawObjFull *)a, (DrawObjFull *)e, &r, x);

            if (hit != 0) {
                result = hit;
            }
        }
    }
    for (e = gNpcList; e != NULL; e = e->next) {
        s32 hit = (s32)Char_TakeIfNearer((DrawObjFull *)a, (DrawObjFull *)e, &r, x);

        if (hit != 0) {
            result = hit;
        }
    }
    return result;
}

/* Kills this machine's player (the first one offline) for a room script (Script_KillPlayer, Scr_MessageF2) or as a room
   starts (Player_RoomStartOwn). The player sees their character die. It closes the status screen, notes event 0x26 in
   the play record, sets the byte at 0x491347 (what reads it is not worked out yet), takes the health to 0, marks it
   dead (status bits 0x10000, 0x140, 0x400000), drops what it holds and starts dying (action 4, step 7; others see
   "dying", motion kind 0xA0), and sends that to the other machines (and what it dropped). With restore 1 it then puts
   back the health, status, action and what others see, so only the other machines see the death.
   In: restore, 1 to put it all back. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void kill_player_actor(s32 restore) {
    ActorD *p;
    s32 flags;
    s16 hp;
    u8 state;
    u8 act0;
    u8 act1;
    u8 act2;
    u8 act3;

    if (is_session_offline() == 1) {
        p = &gPlayers[0];
    } else {
        p = &gPlayers[gGamePlayerNo[0]];
    }
    *(s8 *)0x491347 = 1;
    ItemMenu_CloseStatus();
    Log_EventRecordWithValues(0x26, 0, 0);
    if (restore == 1) {
        hp = p->hp;
        flags = p->unkBB8.word;
        act0 = p->act[0];
        act1 = p->act[1];
        act2 = p->act[2];
        act3 = p->act[3];
        state = p->motionKind;
    }
    p->unkBB8.word |= 0x10000;
    p->hp = 0; /* no health left */
    p->unkBB8.word |= 0x140;
    p->unkD96 = 0;
    Char_DropHeldItems(p, 0); /* drop what it holds */
    p->motionKind = 0xA0; /* what others see it doing: 0xA0, "dying" */
    p->act[0] = 4;
    p->act[1] = 7;
    p->act[2] = 0;
    p->act[3] = 0;
    Char_SaveStart(p); /* remember where it stands as this begins */
    p->unkBB8.word |= 0x400000;
    Char_SendOwnUpdate((DrawObjFull *)p, 1);
    if (p->unkD96 != 0) {
        Char_SendOwnUpdate((DrawObjFull *)p, 7);
        p->unkD96 = 0;
    }
    if (restore == 1) {
        p->hp = hp;
        p->unkBB8.word = flags;
        p->act[0] = act0;
        p->act[1] = act1;
        p->act[2] = act2;
        p->act[3] = act3;
        p->motionKind = state;
    }
}

/* The virus gauge as a percentage of what the character can take (gVirusMax, by character). The item screen's virus
   readout shows it, through Player_GetVirusPercent.
   In: a, the character. Out: 0 to 100.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
f32 Virus_GetPercent(ActorD *a) {
    u32 total = gVirusMax[a->set];
    u32 have = a->unkBC4.word;

    return 100.0f * ((f32)have / (f32)total);
}

/* The virus count that is percent of what the player's character can take, plus 5 (so the gauge passes the level, not
   just reaches it). The virus gauge code (Char_ChangeVirusGauge, Items_UpdateAll) uses it to set levels.
   In: a, the character; percent, 0 to 100. Out: the count.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
u32 actor_gauge_threshold(ActorD *a, f32 percent) {
    return (u32)(percent / 100.0f * gVirusMax[a->set]) + 5;
}

/* Rolls eight chances for a weapon's bonus (Weapon_RollBonus, Char_SendUpdate): each succeeds with the chance base,
   plus the character's own bonus (unkBD4), plus 5 when it carries the lucky coin (ITEM_LUCKY_COIN), kept between 0 and
   100 per cent. A sure hit kept from before (status bit 0x800) counts as one success and is used up. The answer has one
   bit for each success (bit 0 for the first roll). The weapon is not looked at.
   In: a, the character; weapon, not used; base, the chance in per cent. Out: the eight results, one bit each.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 roll_eight_chances(ActorD *a, u16 weapon, f32 base) {
    u32 i;
    s32 mask = 0;
    f32 chance = base;

    if (base == 0.0f) {
        return 0;
    }
    chance += a->unkBD4;
    chance += Char_FindItemSlot(a, ITEM_LUCKY_COIN) != 0 ? 5.0f : 0.0f;
    if (!(chance < 100.0f)) {
        chance = 100.0f;
    }
    if (chance < 0.0f) {
        chance = 0.0f;
    }
    for (i = 0; i < 8; i++) {
        if (!(a->unkBBC.word & 0x800)) {
            if (!((f32)(random_number(1) % 100) < chance)) {
                continue;
            }
        } else {
            a->unkBBC.word &= ~0x800;
        }
        mask = (mask | ((1 << i) & 0xFF)) & 0xFF;
    }
    return mask;
}

/* Starts a character on action 1, step 0xB8 (others see motion kind 0x3F, not named yet), unless Char_ItemActionBlocked
   says use 7 is blocked. A partner's item use (Partner_StepUseItem, func_007DB970) calls it; what step 0xB8 shows is
   not worked out yet.
   In: a, the character. Out: 1 when blocked, 0 when started.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_0063D680(ActorD *a) {
    if (Char_ItemActionBlocked(a, 7)) {
        return 1;
    }
    a->motionKind = 0x3F; /* what others see it doing: number 0x3F (not named yet) */
    a->act[0] = 1;
    a->act[1] = 0xB8;
    a->act[2] = 0;
    a->act[3] = 0;
    Char_SaveStart(a); /* remember where it stands as this begins */
    return 0;
}

/* Online: tells the other machines that this machine's player has left the room, as a room script sends the player out
   (Script_SendOutLocalPlayer). It marks status bit 0x200 and flag 0x20000000 (both stay set), announces the leaving,
   then for a moment sets the room to 0 and action 1, step 0x30, sends that whole state, drops what the player holds
   (sending that too), and puts back the status, action and room. What it drops is not given back.
   In: a, the character. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Player_LeaveRoomTemporarily(ActorD *a) {
    u8 savedAct0;
    u8 savedAct1;
    u8 savedAct2;
    u8 savedAct3;
    u32 savedFlags;
    u16 savedMotion;

    if (is_locally_controlled_actor(a)) {
        a->unkBB8.word |= 0x200;
        a->unkBBC.word |= 0x20000000;
        announce_own_player_left_room(a->kind); /* tell the other players' machines it has left its room */
        savedFlags = a->unkBB8.word;
        savedAct0 = a->act[0];
        savedAct1 = a->act[1];
        savedAct2 = a->act[2];
        savedAct3 = a->act[3];
        savedMotion = a->room;
        a->room = 0;
        a->act[0] = 1;
        a->act[1] = 0x30;
        a->act[2] = 0;
        a->act[3] = 0;
        Char_SaveStart(a); /* remember where it stands as this begins */
        Char_SendOwnUpdate((DrawObjFull *)a, 1);
        a->unkD96 = 0;
        Char_DropHeldItems(a, 0); /* drop what it holds */
        if (a->unkD96 != 0) {
            Char_SendOwnUpdate((DrawObjFull *)a, 7);
            a->unkD96 = 0;
        }
        a->unkBB8.word = savedFlags;
        a->act[0] = savedAct0;
        a->act[1] = savedAct1;
        a->act[2] = savedAct2;
        a->act[3] = savedAct3;
        a->room = savedMotion;
    }
}

/* Offline, scales the damage a computer partner takes (damage and staggerDamage) by the difficulty's factor
   (D_00728430, by the difficulty byte at 0x49135A), after a hit (Char_TakePendingHit).
   In: a, the character. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_0063E180(ActorD *a) {
    if (is_session_offline() != 0 && a->type == ACTOR_TYPE_PLAYER && a->unkBB4 != 0) {
        a->damage = (s32)((f32)a->damage * D_00728430[*(u8 *)0x49135A & 3]);
        a->staggerDamage = (u32)((f32)(u32)a->staggerDamage * D_00728430[*(u8 *)0x49135A & 3]);
    }
}

/* The room object a character stands on (an object on the room's grid), for nudge_actor_by_surface_offset: the object
   of the grid square under it, when its height is within 90 game units above or below the object's base.
   In: a, the character. Out: the object's row, or none (NULL).

   Games: File 2 only.
   Versions: Japanese. */
void *func_0063E290(ActorD *a) {
    s32 cell[2];
    s32 row;
    f32 base;

    if ((s8)world_position_to_grid_cell(cell, a->pos) == 0) {
        return NULL;
    }
    row = (s8)Grid_FindOccupant(cell[0], cell[1]);
    if (row <= 0) {
        return NULL;
    }
    base = *(f32 *)D_396E1C[row];
    if (!(a->pos[1] <= 90.0f + base)) {
        return NULL;
    }
    if (a->pos[1] + 90.0f < base) {
        return NULL;
    }
    return gRoomObjects[row];
}

/* Works out where a room object stands: the grid's corner plus 50 game units a square and 25 a half square. It leaves
   out alone when the object is not in use.
   In: out, the place to fill; r, the object. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
static void GridRecord_GetPosition(Vec3 *out, DirRecord *r) {
    if (r == NULL || r->active == 0) {
        return;
    }
    if (out != NULL) {
        *out = *(Vec3 *)gRoomGrid;
        out->x += 50.0f * r->dx;
        out->z += 50.0f * r->dz;
        out->x += 0.5f * (50.0f * r->hx);
        out->z += 0.5f * (50.0f * r->hz);
    }
}

/* How far a room object's item (the thing it carries) must move to stand 51 game units from the object's place, on the
   ground only. nudge_actor_by_surface_offset uses it to push a character standing there.
   In: r, the object; out, the move to fill. Out: 0 with out filled, or 1 when they are less than a game unit apart.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_0063E440(DirRecord *r, Vec3 *out) {
    Vec3 pos;
    Vec3 delta;
    Vec3 dir;

    GridRecord_GetPosition(&pos, r);
    delta.x = pos.x - r->obj->pos[0];
    delta.y = pos.y - r->obj->pos[1];
    delta.z = pos.z - r->obj->pos[2];
    /* on the ground only: no height (match: written as a store into the array, as the original has it) */
    ((f32 *)&delta)[1] = 0.0f;
    if (flvecCalcLength(&delta.x) < 1.0f) {
        return 1;
    }
    dir = delta;
    flvecNormalize(&dir.x);
    dir.x *= 51.0f;
    dir.y *= 51.0f;
    dir.z *= 51.0f;
    dir.x -= delta.x;
    dir.y -= delta.y;
    dir.z -= delta.z;
    *out = dir;
    return 0;
}

/* Runs one frame of a character while a message (cutscene) plays (MsgPlay_UpdateActors) or a helper character is made
   (Npc_NewWithOptionalAttachment): it clears what each frame starts fresh (its collision tests, this frame's moves,
   turn and hit timer, and online the button record of another machine's player), then runs the character's whole step
   (Player_Step), its move by its turn, and its place-and-turn table (matrix).
   In: a, the character. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void reset_player_frame_and_step(ActorD *a) {
    D_24B164 = 0;
    a->collMask = 0x1FFFF;
    a->collMask2 = 0;
    a->unkC92 = 0;
    a->unkD96 = 0;
    a->unkBB6 = 0;
    a->moveFlags = 0;
    a->unkBF4 = 0;
    a->unkBF6 = 0;
    if (D_004912C8[0] == 0) {
        a->unk54F = 1;
    }
    a->unkCBD = 0;
    a->unkFBB = 0;
    if (is_session_submode_1_or_2() == 1) {
        if (a->type == ACTOR_TYPE_PLAYER && a->kind != gGamePlayerNo[0]) {
            memset(&a->unkF88, 0, 0x30);
        }
    }
    a->noHitTimer = 0;
    Player_Step((DrawObjFull *)a);
    Char_RotatedDisplacement(a);
    Char_UpdateMatrix(a);
}

/* Says whether a monster may not catch player id (a): when the player must be left alone (Char_CannotBeDisturbed), the
   two are not both on plain floor (Enemy_BothOnUnmarkedFloor), or others see the player going through a door or lift
   (0x1A), dying (0xA0) or 0xB0, being hit hard (0x90 with hit strength 2), or in 0x41 as character 2, 6 or 7. Nothing
   names this function in the C yet.
   In: id, the player's number; a, the player. Out: 1 when it may not, else 0.

   Games: File 2 only.
   Versions: Japanese. */
s8 func_0065A490(s32 id, ActorF2 *a) {
    if (Char_CannotBeDisturbed(a) & 0xFF) {
        return 1;
    }
    if (Enemy_BothOnUnmarkedFloor(id) == 0) {
        return 1;
    }
    switch (a->motionKind) {
    case 0x1A:
    case 0xA0:
    case 0xB0:
        return 1;
    case 0x90:
        if (a->hitStrength == 2) {
            return 1;
        }
        break;
    case 0x41:
        if (a->set == 2 || a->set == 6 || a->set == 7) {
            return 1;
        }
        break;
    }
    return 0;
}

/* Takes or lets go of an online claim: a lock that lets only one player at a time use a thing (an item, a switch).
   Online it sets the claim's time and count and sends the change to the other machines (message 5, kind 2). Offline (or
   in other session modes) it gives the claim to owner when no one else holds it, or frees it. The item jobs and room
   scripts call it.
   In: slot, the claim's number; set, 1 take or 0 let go; time, frames it lasts; owner, the player. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Claim_TakeOrRelease(s32 slot, s32 set, s16 time, u8 owner) {
    ClaimMsg msg;
    u8 *claimed;
    u8 held;

    if (is_session_submode_1_or_2() == 1 && is_session_offline() == 0) {
        if (set != 0) {
            held = gClaimHolders[slot];
            if (held != 0xFF && held != gGamePlayerNo[0]) {
                gClaimTimes[slot] = 0;
            }
            gClaimTimes[slot] = time;
            gClaimCounts[slot]++;
        } else {
            gClaimTimes[slot] = time;
        }
        msg.slot = slot;
        msg.kind = 2;
        msg.size = 8;
        msg.type = 3;
        msg.set = set;
        msg.count = gClaimCounts[slot];
        Session_SendMessage(5, &msg, 1, 4);
        return;
    }
    if (set != 0) {
        claimed = &gClaimHolders[slot];
        held = *claimed;
        if (held != 0xFF && held != owner) {
            gClaimTimes[slot] = 0;
            return;
        }
        *claimed = owner;
        return;
    }
    gClaimHolders[slot] = 0xFF;
}

/* Hides a monster, and nothing can hit it. Nothing names this function in the C yet.
   In: a, the monster. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Actor_Hide(ActorF2 *a) {
    a->visible = 0; /* not drawn */
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
}

/* A monster's action, once a frame: it runs its current step from the step table jtbl_24A410. Which monster is not
   worked out yet; nothing names this function in the C yet.
   In: t, the monster. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_006F6BE0(Thing *t) {
    (&jtbl_24A410)[t->act[1]](t);
}

/* Entry 4 of the room-job table D_0074EE20: it shows text args[2] for 60 frames (2 seconds, TimedText_ShowMode0), then
   ends. When the player is not busy (Player_IsBusyOrFlagged answers 0) it also stops the map from being opened (gGame
   .unkB9 3).
   In: job, the job. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_006FB020(Job *job) {
    if (Player_IsBusyOrFlagged() != 0) {
        job->step = 4;
    } else {
        gGame.unkB9 = 3;
    }
    TimedText_ShowMode0((u16)job->args[2], 60);
    Job_Clear(job);
}

/* Entry 8 of the room-job table D_0074EE20: for a human player it sets script counter 2 from the table D_0074EF10 by
   the difficulty (the first row offline, the second online), then ends; a computer partner ends at once. What the
   counter counts is set by the room's script.
   In: j, the job. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_006FB9F0(Job *j) {
    Times16 t = D_0074EF10;
    ActorD *p = &gPlayers[j->player];

    if (p->unkBB4 != 0) {
        Job_Clear(j);
        return;
    }
    if (is_session_offline() == 1) {
        gScriptCounters[2] = t.v[0][gGame.difficulty % 4];
    } else {
        gScriptCounters[2] = t.v[1][gGame.difficulty % 4];
    }
    Job_Clear(j);
}

/* Entry 0 of the action table D_0074FF30 (the monster that walks between rooms): runs its current step from
   jtbl_24A570, once a frame.
   In: t, the monster. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_006FE170(Thing *t) {
    (&jtbl_24A570)[t->act[1]](t);
}

/* Entry 9 of the action table D_0074FF30: the monster is hidden and out of play: walls do not stop it, it keeps its
   floor, nothing can hit it, and its unkC55 goes to 0.
   In: a, the monster. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_006FE870(ActorF2 *a) {
    a->visible = 0; /* not drawn */
    a->moveFlags = 0xF;
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->unkC55 = 0;
}

/* Entry 2 of the action table D_0074FF30: runs its current step from jtbl_0074FF90, once a frame.
   In: t, the monster. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_006FF230(Thing *t) {
    jtbl_0074FF90[t->act[1]](t);
}

/* An NPC's whole update, once a frame: its state picks the job (0 reset, 1 shown and set to mode 2, 2 talking
   (Npc_RunTalk), 3, 5 and 6 not named yet, 7 its turn in the room's talk, 4 nothing), then it runs a short form of the
   player step (Player_StepReduced), plays a queued change of scene message, and sends its actions to the other machines
   from time to time.
   In: n, the NPC. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_00703560(Npc *n) {
    switch (n->state) {
    case 0:
        Npc_Reset(n);
        break;
    case 1:
        func_007036D0(n);
        break;
    case 2:
        Npc_RunTalk(n);
        break;
    case 3:
        func_00703710(n);
        break;
    case 5:
        func_007036F0(n);
        break;
    case 6:
        func_00703700(n);
        break;
    case 7:
        func_00703720(n);
        break;
    case 4:
        func_00703730(n);
        break;
    }
    Player_StepReduced(n);
    Npc_PlayQueuedTransitionMessage(n);
    send_periodic_actions_to_others(n);
    actor_command_post_update_original_noop(n);
}

/* Entry 9 of the action table D_00750110: the same as func_006FE870 (hidden and out of play, nothing can hit it).
   In: a, the monster. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_007046A0(ActorF2 *a) {
    a->visible = 0; /* not drawn */
    a->moveFlags = 0xF;
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->unkC55 = 0;
}

/* Starts player p on a door or pose (Char_StartDoorOrPose, way 2) with number b - 0x10. Nothing names this function in
   the C yet; it always answers 2.
   In: p, the player; b, the number. Out: 2.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00707E90(DrawObjFull *p, u8 b) {
    Char_StartDoorOrPose(2, (u8)(b - 0x10), p);
    return 2;
}

/* Entry 0x29 of gEnemySlideStarts (what a monster does after an online glide): action 0xA, step 0, from the first
   piece. What action 0xA is is not worked out yet.
   In: a, the monster. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_00708D80(ActorF2 *a) {
    a->act[0] = 0xA;
    a->act[1] = 0;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* Entry 3 of the action table D_007502E0 (a File 2 monster not worked out yet): hides it.
   In: a, the monster. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_00709BF0(ActorF2 *a) {
    a->visible = 0; /* not drawn */
}

/* Entry 3 of the step table D_007507D0: marks the monster's enemy group as hurt (gEnemySets flag 0x10).
   In: a, the monster. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_0070D200(ActorF2 *a) {
    gEnemySets[a->set].dead |= 0x10;
}

/* Starts a new action and step for a monster: it keeps the old action and step, starts the new one from its first
   piece, sets its timers (Enemy44_SetStepTimer) and marks message 1 to send to the other machines. Its steps
   call it (Enemy_CheckDeathOrHit and others).
   In: a, the monster; act, step: the new action and step. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_0070DE40(ActorF2 *a, u8 act, u8 step) {
    a->unkBFC = a->act[0];
    a->unkBFD = a->act[1];
    a->act[0] = act;
    a->act[1] = step;
    a->act[2] = 0;
    a->act[3] = 0;
    Enemy44_SetStepTimer(a);
    a->unkC54 = 1;
}

/* Says whether a monster stands in the square of the room from x 6250 to 6850 and z 6550 to 7150 (game units). Which
   room and what that square is are not worked out yet; nothing names this function in the C yet.
   In: a, the monster. Out: 1 inside, else 0.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_0070FA20(ActorF2 *a) {
    f32 x = a->pos[0];
    f32 z;
    s8 inside;

    if (x < 6250.0f) {
        return 0;
    }
    if (x > 6850.0f) {
        return 0;
    }
    z = a->pos[2];
    if (z < 6550.0f) {
        return 0;
    }
    inside = !(z > 7150.0f);
    return inside;
}

/* Entry 0x2C of gEnemySlideStarts (what a monster does after an online glide): action 1, step 8, from the first piece.
   In: a, the monster. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_00710190(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 8;
    a->act[2] = 0;
    a->act[3] = 0;
}
