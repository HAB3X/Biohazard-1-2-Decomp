/* FILE 2 ONLY | game > player > player_30_f2.c */
/* File 2's pieces of several monsters (most not identified yet; the scissortail's are named), some player pieces (the
   virus gauge, killing our player for a script, eight bonus rolls for a weapon, leaving a room for a moment, claims of
   timed slots) and a few room jobs. Each opening says which table its function sits in or who calls it.

   A monster or character runs one action at a time (act[0]: 1 normal moves, 2 attacking or aiming, 3 hurt, 4 dead, 5
   hidden), a step of it (act[1]) and pieces of the step (act[2]). Ticks: a sixtieth of a second; a count of ticks
   divided by gFrameStep gives frames (2 at the game's 30 frames a second; 1 only in File 2's COLLECTION, at 60).
   Distances and places are in game units.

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

/* Idle step: piece 0 starts motion 0 and, right after action 0, arms a wait of 60 ticks; a variant 4 enemy goes to
   step 2. Piece 1 hands over to func_005D8C20 after the timer at 0xE has counted that many passes of the animation, or
   to Enemy32_ChooseNextAction once the wait is over and it has a target. Piece 2 plays the motion out and goes to
   action 2, step
   4. Runs from step table D_0071C400[0x0].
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

/* Walk step: piece 0 starts motion 3 and, when the room has route points, refreshes the route goal (keeping the old
   one when the previous action was the same step). Piece 1 hands over to func_005D8C20 when the timer at 0xE runs out
   or to Enemy32_ChooseNextAction once a target is picked, and otherwise turns toward the goal at 0xC60. Runs from step
   table D_0071C400[0x1].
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

/* Enemy_StepFollowRoute's walk step for another enemy: piece 0 starts motion 1 (unless it is already playing) and sets
   its route goal; piece 1 hands over to Enemy_ResetToIdle when the timer at 0xE runs out, or to Enemy16_ChooseStep
   once a target is picked (with sound 4 or 5 when it stands), and otherwise turns toward the goal at 0xC60. Runs from
   step table D_007186E0[0x1].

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

/* Turn step: piece 0 picks motion 8 or 7 and a turn rate by the side its target is on (the bearing at 0xBF4); piece 1
   turns the actor each frame and hands over to Enemy32_ChooseNextAction when the animation ends or the target is
   within 0x800 of straight ahead. Runs from step table D_0071C400[0x7].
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

/* Sets player flag 0x2B while the actor is below 4500 on the Z axis. Piece 0 starts motion 0 and activates the track
   banks; piece 1 starts action 1, step 0xB unless event flag 0x5E is set, and advances the tracks. Runs from step
   table D_0071C400[0xc].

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

/* A monster's step: piece 0 sets track flags and starts motion 0xC, piece 1 starts motion 4 when it ends, and piece 2
   turns the actor toward the fixed point at D_0071C4A0 until the motion ends, then hands over to action 2, step 4.
   Runs from step table D_0071C400[0xd].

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

/* Slides the actor back to a saved place: piece 0 divides the move at 0xCC8 and the turn by 20 frames and starts
   motion 3; piece 1 applies them each frame and, after 20, puts back the position, heading, action and timers saved
   from 0xCBC. Runs from step table D_0071C400[0x12].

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

/* A monster's action: it runs the function of its step (act[1]) from its step table, and hides the actor and ends it
   in action 5, step 6 once it is no longer in its set's room. Runs from step table D_0071C3E0[0x2].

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

/* As func_005D6D30, for the monster that raises flag 0x10 of its set (byte 0x45) and passes the set's number to the
   step function. Runs from step table D_0071C3E0[0x3].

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

/* As func_005D6D30, for the monster that also sets flags 0x301 at 0xCB0 and, on its first step, bit 0 of byte 0x115.
   Runs from step table D_0071C3E0[0x4].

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

/* Picks the actor's next step by its variant (byte 4): 0 chooses step 9 or 2 at random, 4, 2 and 3 run their own start
   functions, anything else starts step 1. Called by Enemy_StepFollowRoute, Enemy_StepIdle.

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

/* Calls Actor_SetAction with 2 and 4 while the actor is below 3900 on the Z axis, otherwise with 1 and 0xD. Called by
   func_005D8C20.

   Games: File 2 only.
   Versions: Japanese. */
void func_005D9440(ActorD *a) {
    if (a->pos[2] < 3900) {
        Actor_SetAction(a, 2, 4);
    } else {
        Actor_SetAction(a, 1, 0xD);
    }
}

/* Picks the step for Actor_SetAction. With event flag 0x5E set, 0xC below 4000 on the Z axis and 0xB beyond it.
   Otherwise a set whose byte 0x39 is 1 starts step 9 below 0xD48 on Z; then the actor keeps step 9 or 0xB if it is in
   one, else takes 9 when its heading is within a quarter turn of 0 and 0xB when not. Called by func_005D8C20.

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

/* Picks the next step in action 1: step 7 when the target is more than 0x2000 to either side, a random one of two
   steps from a table when it is within 600 units, otherwise step 4.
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

/* Arms the actor's timers for its next step: clears 0xC and 0xE, then in action 1 sets 0xE to a random wait (180 to
   299 ticks for steps 1 and 0x11, 60 to 119 for step 3, 120 to 239 for step 4) divided by gFrameStep. Called by
   Actor_SetAction.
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

/* Starts motion `motion` with a 40 frame blend (16 times gFrameStep for motion 0x10) unless it is already playing, in
   which case it only advances the animation tracks. Called by Actor_RunCollapse, Actor_RunDash, Actor_RunStrike,
   Enemy_GetUpFromKnockdown, Enemy_StartMotion1 and others.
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

/* Moves an enemy that is ours to run along its room route: its set's route position is looked up from the room (in
   room 4 with byte 0xBBB 0) or advanced, then EnemySet_SendToRoom gets the room and byte 0xBC7 is cleared. For anyone
   else's enemy it sets byte 0xBC7.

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

/* The room after the set's current one on its route (D_00753180, two bytes a stop), looking from the set's route
   position (byte 0x40) on and wrapping after five stops; the first room when the next entry is not positive. 5 for a
   set in room 4 whose byte 0x20 is 0, and -1 when the room is not on the route. Called by func_005DA710.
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

/* Shows the actor on its first step and starts motion 0x64 on every track bank; after that it advances the animation
   tracks. Runs from step table D_00719220[0x0].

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

/* When flag 0x80 of the actor's byte at 0xCEA is set and one of the buttons 0xF3F is held, sets flag 0x20, enters
   action 1 with motion 0x2050, sends the state and runs the action; returns 1 when it did. It is File 2's control
   check of action 1's steps 0x13, 0x14, 0x47 and 0x62 (table D_0071ED30): a button press gets the character up from
   those steps.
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

/* Turn step: piece 0 picks the turn direction and motion 0x11 or 0x10 by the fourth action byte; piece 1 turns the
   actor each frame, rerolls its step when the timer at 0xE runs out and, until then, reacts to a target as soon as
   Enemy_LookForTarget finds one; steps 10 and 11 play the phase with motion 6. Runs from step table D_0071F680[0x3].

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

/* As func_0062A6D0 with motion 0x27, for the kind that also sets byte 0x32 to 0xFF; it hands over to action 4, step 1.
   Runs from step table D_0071F6F0[0x3].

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

/* Fade-out step: piece 0 sets the timers to 60 ticks (over gFrameStep); piece 1 fades the actor's colour and alpha to
   0 as the timer runs down, then hands over to action 5, step 0 and sets its set's byte 0x2A to 1. Runs from step
   table D_0071F6F0[0x4].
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
    Actor_AdvanceMotionTracks(a, 0.0f); /* move the animation on by one frame */
}

/* Saves the actor's action and step and restarts it in action 1: steps 0 to 3 are followed by a new one of them at
   random (mostly 2), any other by step 0, with phase 0xA after action 1 step 5. Called by Scissortail_ReactToTarget,
   func_0062A330, func_0062A430, func_0062A6D0, func_0062D980.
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

/* Picks the actor's next action from the interaction response code for its target: code 1 gives action 1 step 6 or 7
   by chance; code 3 runs Scissortail_ChooseTargetActionF2 when the target can be hit and a roll succeeds, else action
   1 step 5
   (close) or 4; code 4 always runs Scissortail_ChooseTargetActionF2; anything else gives action 1 step 4.
   Returns the code, or
   0 without a target. Called by Scissortail_ReactToTarget.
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

/* Picks the actor's next step: while it has health left, restarts action 1 or hands over to Scissortail_ReactToHit by
   its second action byte; otherwise starts action 4, step 2. Called by Scissortail_RecoilThenRecover,
   play_category_motion_then_follow_up.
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

/* While its set's byte 0x39 is set and it is not in action 1 step 9 or 0xA, keeps the enemy hidden. The player who
   owns its room counts down the timer at 0x12; when that runs out it either picks a target and starts action 1 step
   0xA or rearms the timer (180 ticks scaled by gFrameStep).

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

/* Starts the motion for the actor's step: 0x27 in action 4, 0 in action 5, otherwise the one named by its fourth
   action byte, then activates the track banks.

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

/* Copies the position of bone `idx` of the actor's model into `out`, or the actor's own position when it has no model
   or no bones. Called by Char_UpdateHeadLook, Crow_PeckGrabbedPlayer.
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

/* In action 5 with flag 0x800000 set, lets a player use the item in hand (an offline partner counts as holding the
   buttons 0x440): when the weapon's flags at gWeapons allow it and the slot still holds some, sets the high bit of
   byte 0xCE5 and returns 1. Called by Player_ReduceMashCount.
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

/* Sets or clears flag 0x800000 of a player. For an offline partner a random percentage below the character's entry in
   D_006E6C50 sets it; everyone else always gets it. Called by Player_StepStruggle, Struggle_RunStepF2.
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

/* Runs Char_TakeIfNearer against every player other than the actor itself and returns the last non-zero result. Called
   by Char_PickAimTarget, Player_PutAwayHandItem.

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

/* Runs Char_TakeIfNearer against every actor of another kind in the table and every actor of the linked list, and
   returns the last non-zero result.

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

/* Kills our own player (the first one offline): drops what they hold, sets action 4 step 7 with the dead status flags
   and sends that state. With `restore` 1 it then puts back the health, status flags, action and byte 0x54B. Called by
   Scr_MessageF2, Script_KillPlayer.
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

/* The actor's virus count as a percentage of what its character can take. Called by Player_GetVirusPercent.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
f32 Virus_GetPercent(ActorD *a) {
    u32 total = gVirusMax[a->set];
    u32 have = a->unkBC4.word;

    return 100.0f * ((f32)have / (f32)total);
}

/* The virus count that is `percent` of what the player's character can take, plus 5. Called by Char_ChangeVirusGauge,
   Virus_PointsForLevel, adjust_virus_gauge_with_gates.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
u32 actor_gauge_threshold(ActorD *a, f32 percent) {
    return (u32)(percent / 100.0f * gVirusMax[a->set]) + 5;
}

/* Rolls eight times against a percentage (the argument plus the value at 0xBD4, plus 5 when the actor has item 0x1A3,
   kept between 0 and 100) and returns a byte with a bit set for each success; flag 0x800 of the actor's status counts
   as a free success and is used up by it. The weapon is not looked at. Called by Char_SendUpdate, Weapon_RollBonus.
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

/* Starts action 1, step 0xB8 unless the blocking test 7 says no; returns 1 when blocked, 0 when started. Called by
   Partner_StepUseItem, func_007DB970.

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

/* For the local player's actor: sends its full state and, if it carries held-item flags, an item event, while the
   actor is briefly in action 0x30; then restores the status flags, action bytes and motion it had. Called by
   Script_SendOutLocalPlayer, script_op_publish_terminal_actor.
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

/* Offline, scales a partner's two counters at 0x138 and 0x14E by the difficulty's factor (D_00728430). Called by
   Char_TakePendingHit.

   Games: File 2 only.
   Versions: Japanese. */
void func_0063E180(ActorD *a) {
    if (is_session_offline() != 0 && a->type == ACTOR_TYPE_PLAYER && a->unkBB4 != 0) {
        a->damage = (s32)((f32)a->damage * D_00728430[*(u8 *)0x49135A & 3]);
        a->staggerDamage = (u32)((f32)(u32)a->staggerDamage * D_00728430[*(u8 *)0x49135A & 3]);
    }
}

/* The room object record under the actor, when its height is within 90 units of the actor's; NULL otherwise. Called by
   nudge_actor_by_surface_offset.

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

/* Works out where a room object stands: the grid's origin plus 50 units a tile and 25 a half tile. Leaves `out` alone
   when the record is unused. Called by func_0063E440.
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

/* Finds how far a room object's item object must move to stand 51 units from the object's place, along the line
   between them on the ground: writes the move to `out` and returns 0, or returns 1 when they are less than a unit
   apart. Called by nudge_actor_by_surface_offset.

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
    /* on the ground only: no height (match: a plain delta.y store goes through the cached member pointer) */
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

/* Clears the actor's per-frame fields, then runs the start-of-frame helpers (position displacement and matrix). Called
   by MsgPlay_UpdateActors.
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

/* Whether player `id` cannot be caught: not in the game or down, failing the id's flag test, in state 0x1A, 0xA0 or
   0xB0 (byte 0x54B), in state 0x90 with byte 0x140 at 2, or in state 0x41 as character 2, 6 or 7.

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

/* Claims or releases a player's timed slot and, in a running session, sends the new state to the other players. Called
   by InteractionJob_ClaimItemSlot, script_op_start_actor_callback.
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

/* Hides the actor and sets its byte 0x32 to 0xFF.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Actor_Hide(ActorF2 *a) {
    a->visible = 0; /* not drawn */
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
}

/* A monster's action: it runs the function of its current step.

   Games: File 2 only.
   Versions: Japanese. */
void func_006F6BE0(Thing *t) {
    (&jtbl_24A410)[t->act[1]](t);
}

/* A room job: it shows the message of the job's third argument for 60 frames and ends the job; unless
   Player_IsBusyOrFlagged allows the local player, the map cannot be opened any more. Runs from step table
   D_0074EE20[0x4].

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

/* A room job: it ends at once for a computer partner; otherwise sets script counter 2 to the difficulty's entry of
   D_0074EF10 (the first row offline, the second online), then ends. Runs from step table D_0074EE20[0x8].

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

/* A monster's action: it runs the function of its current step. Runs from step table D_0074FF30[0x0].

   Games: File 2 only.
   Versions: Japanese. */
void func_006FE170(Thing *t) {
    (&jtbl_24A570)[t->act[1]](t);
}

/* Hides the actor: its flags at 0x546 become 0xF, its bytes 0x32 and 0xC55 0xFF and 0. Runs from step table
   D_0074FF30[0x9].

   Games: File 2 only.
   Versions: Japanese. */
void func_006FE870(ActorF2 *a) {
    a->visible = 0; /* not drawn */
    a->moveFlags = 0xF;
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->unkC55 = 0;
}

/* A monster's action: it runs the function of its current step. Runs from step table D_0074FF30[0x2].

   Games: File 2 only.
   Versions: Japanese. */
void func_006FF230(Thing *t) {
    jtbl_0074FF90[t->act[1]](t);
}

/* Per-frame update of an NPC: the handler of its state, its common resources and pose, then the messages about it.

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

/* Hides the actor: its flags at 0x546 become 0xF, its bytes 0x32 and 0xC55 0xFF and 0. Runs from step table
   D_00750110[0x9].

   Games: File 2 only.
   Versions: Japanese. */
void func_007046A0(ActorF2 *a) {
    a->visible = 0; /* not drawn */
    a->moveFlags = 0xF;
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->unkC55 = 0;
}

/* Runs the interaction update of mode 2 for player p with b - 0x10. Returns 2.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00707E90(DrawObjFull *p, u8 b) {
    Char_StartDoorOrPose(2, (u8)(b - 0x10), p);
    return 2;
}

/* Puts the actor in action 0xA, step 0. Runs from table gEnemySlideStarts[0x29].

   Games: File 2 only.
   Versions: Japanese. */
void func_00708D80(ActorF2 *a) {
    a->act[0] = 0xA;
    a->act[1] = 0;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* Hides the actor. Runs from step table D_007502E0[0x3].

   Games: File 2 only.
   Versions: Japanese. */
void func_00709BF0(ActorF2 *a) {
    a->visible = 0; /* not drawn */
}

/* Sets bit 4 of byte 0x45 of the actor's enemy set. Runs from step table D_007507D0[0x3].

   Games: File 2 only.
   Versions: Japanese. */
void func_0070D200(ActorF2 *a) {
    gEnemySets[a->set].dead |= 0x10;
}

/* Saves the actor's action and step, starts the given ones with their timers (Enemy44_SetStepTimer) and sets its
   message number (0xC54) to 1. Called by Enemy_CheckDeathOrHit, Enemy_ChooseApproachStep, func_0070C2B0.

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

/* Whether the actor stands in the box x 6250 to 6850, z 6550 to 7150.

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

/* Puts the actor in action 1, step 8. Runs from table gEnemySlideStarts[0x2c].

   Games: File 2 only.
   Versions: Japanese. */
void func_00710190(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 8;
    a->act[2] = 0;
    a->act[3] = 0;
}
