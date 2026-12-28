/* FILE 1 ONLY | game > enemies > leechman > leechman_steps_f1.c */
/* The Leech Man (enemy type 27), File 1: most of its steps.

   What it does in the game: the Leech Man wanders, listens, and goes for people; it also goes for items lying on the
   floor, stands over them, and takes them away. It can leave its room and come out again in another, at one of the
   points the room has for it. Knocked down, it lies for a while and gets up again.

   How to read it. t->act[0] is the Leech Man's action, t->act[1] the step of that action, and t->act[2] how far through
   the step it is ("piece" in the comments). The game runs the Leech Man once a frame (Leechman_Update, in
   leechman_f1.c); the action's function calls the step's function from a list.

   The actions, and the steps this project has as C:
      action 0  setting up (Leechman_Init)
      action 1  moving about: 0 IdleStep, 1 ListenStep, 2 TurnWhileIdleStep, 3 WalkAlongRouteStep, 4 WaitStep,
                5 ChaseTarget, 6 TurnInPlaceStep, 7 LungeStep, 8 ChaseItem, 9 ReachItem, 10 TakeItemStep,
                11 WalkToPoint, 12 LeaveRoomStep, 13 UseSpecialDoorStep, 14 StrikeDoor, 15 GlideStep
      action 2  attacking (Leechman_Attack): 0 SwipeTarget, 1 GrabAttackStep, 2 GrabMotion15, 3 GrabMotion19
      action 3  hurt (Leechman_Hurt): 0 Flinch, 1 ReactToHit (knocked down)
      action 4  down (Leechman_Down): 0 LieDownStep, 1 GetUpStep, 2 LieStillStep, 3 GetUpAfterLieStillStep,
                4 HoldTurnedStep, 5 PlayTurnedMotionStep, 6 HoldTurnedOtherWayStep, 7 PlayTurnedOtherWayMotionStep
      action 5  hidden (Leechman_Hidden): 0 StayHidden, 1 EnterAtPlace, 2 WaitToEmergeStep,
                3 EmergeAtSpawnPoint, 4 HideForAWhileStep
   Some of these are in the other files of this folder.

   Words used: a "motion" is an animation, known by its number. A "route node" is one of the marked points a room has
   for finding a way across it. Times are counted in ticks (a sixtieth of a second); gFrameStep is the ticks in one
   frame, so "3600 / gFrameStep" is one minute in frames.

   Only File 1's programs hold this code. Whether File 2 has no Leech Man at all is not proven.

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "game.h"
#include "object.h"
#include "leechman.h"
#include "vu0.h"
#include "item.h"
#include "job.h"
#include "shot.h"
#include "gamedecl.h"
#include "zonerec.h"
#include "effect.h"
#include "relation.h"
#include "options.h"
#include "room.h"
#include "talkcond.h"
#include "hit_shapes.h"
#include "alpha_hunter_actions.h"
#include "game_setup.h"
#include "game_enemies_leechman_decls.h"
#include "game_items_inventory_decls.h"
#include "game_types.h"
#include "enemy_update.h"
#include "enums/act_leechman.h"

u8 Leechman_FindTargetOrItem(Thing *t);
void Leechman_NoticeTarget(Thing *t);
u8 ItemActor_FindNearestToPos(f32 *pos, f32 *out);

void Enemy_ForgetTargets(Thing *t);

/* Action 1, step 1: the Leech Man listens.

   What the player sees: the Leech Man stands and plays its "listening" motion once. If it finds someone, or an item, it
   goes for it; otherwise it picks another idle step.
   When the game runs it: once a frame while the Leech Man is in action 1, step 1.
   In: t, the Leech Man. Out: nothing; the Leech Man itself is changed.

   Games: File 1 only.
   Versions: Japanese. */
void Leechman_ListenStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Leechman_PlayMotion(t, 1, 0.0f); /* motion 1, from its first frame */
        break;
    case 1:
        /* Play the motion. When it ends, choose the next idle step; until then, look for a target or an item, and react
           to one found. */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Leechman_ChooseIdleStep(t);
        } else if (Leechman_FindTargetOrItem(t)) {
            Leechman_NoticeTarget(t);
        }
        break;
    }
}

/* Action 1, step 4: the Leech Man waits.

   What the player sees: the Leech Man stands still for a while, then attacks, comes closer or waits again.
   When the game runs it: once a frame while the Leech Man is in action 1, step 4.
   In: t, the Leech Man. Out: nothing; the Leech Man itself is changed.

   The pieces, by the number in t->act[2]: 0 start the standing motion; 1 count the wait down, then choose what to do;
   10 and 11 play motion 0xB once first (Leechman_ChooseAction starts at piece 10 after a grab or a reach; what motion
   0xB shows is not known yet).

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Leechman_WaitStep(Thing *t) {
    /* one more frame spent waiting or chasing in this room */
    ((Leechman *)t)->chaseTime++;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Leechman_PlayMotion(t, 0, 0.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        /* Piece 1: when the wait is over, choose the next action. */
        if (--t->timer1 < 0) {
            Leechman_ChooseAction(t);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    case 0xA:
        /* Piece 10: play motion 0xB first. */
        t->act[2]++; /* on to the next piece */
        Leechman_PlayMotion(t, 0xB, 0.0f);
        break;
    case 0xB:
        /* Piece 11: when that motion ends, start the step again from piece 0. */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2] = 0;
        }
        break;
    }
}

/* Action 1, step 5: the Leech Man chases its target.

   What the player sees: the Leech Man comes after someone across the room, round obstacles. It runs after a bleeding
   player (status 2) and walks after anyone else.
   When the game runs it: once a frame while the Leech Man is in action 1, step 5. Nothing happens without a target.
   In: t, the Leech Man. Out: nothing; the Leech Man itself is changed.

   It stops chasing and chooses again when its time runs out or the target is within 100 units; and it goes to step 13
   when it stands facing a door.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Leechman_ChaseTarget(Thing *t) {
    Leechman *l = (Leechman *)t; /* the same Leech Man, seen as its own part of the record */
    DrawObjFull *target = t->target; /* who it is after */

    if (target == NULL) {
        return;
    }
    l->chaseTime++; /* one more frame spent chasing in this room */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        /* Piece 0: the run (motion 3) if the target is bleeding (status 2), else the walk (motion 2). */
        if (target->status & 2) {
            Leechman_PlayMotion(t, 3, 0.0f);
        } else {
            Leechman_PlayMotion(t, 2, 0.0f);
        }
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        /* Work out where to head first: afresh (0), or carrying on (1) if it was already chasing. */
        if (t->prevAct[0] != 1 || t->prevAct[1] != 5) {
            Enemy_UpdateChaseGoal(t, 0);
        } else {
            Enemy_UpdateChaseGoal(t, 1);
        }
        break;
    case 1:
        /* Piece 1. Time up, or the target within 100 units: choose the next action. Facing a door: step 13. Otherwise,
           once the animation is past the frame kept in motionTracks[0].unk8 (what that frame marks is not known yet),
           turn towards the next point on the way (at most turnSpeed, 4 degrees, a frame) and work out the way again. */
        if (--t->timer1 < 0) {
            Leechman_ChooseAction(t);
        } else if (t->targetDist < 100.0f) {
            Leechman_ChooseAction(t);
        } else if (Leechman_IsFacingDoor((DrawObjFull *)t) != 0) {
            Leechman_StartAction(t, 1, 13);
        } else if (!(t->motionTracks[0].frame <= t->motionTracks[0].unk8)) {
            t->rot[1] += S16_ClampAbs(Geom_HeadingTo(t->pos, t->goalPos) - t->rot[1], t->turnSpeed);
            Enemy_UpdateChaseGoal(t, 1);
        }
        /* Play the motion at the Leech Man's own speed (gEnemySpeeds holds one for each kind of enemy). */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeeds[t->speedRow].speed);
        break;
    }
}

/* Action 1, step 6: the Leech Man turns on the spot.

   What the player sees: the Leech Man turns round where it stands, then chooses what to do.
   When the game runs it: once a frame while the Leech Man is in action 1, step 6.
   In: t, the Leech Man. Out: nothing; the Leech Man itself is changed.

   Games: File 1 only.
   Versions: Japanese. */
void Leechman_TurnInPlaceStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Leechman_PlayMotion(t, 4, 0.0f); /* motion 4, the turning motion */
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        t->turnStep = gFrameStep * 273; /* the turn for each frame: 273 a tick (about 1.5 degrees) */
        break;
    case 1:
        /* Piece 1: turn, and play the motion; when it ends, choose the next action. */
        t->rot[1] += t->turnStep;
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Leechman_ChooseAction(t);
        }
        break;
    }
}

/* Action 1, step 7: the Leech Man plays one motion (number 9), then chooses what to do. It comes when the Leech Man
   notices a bleeding player. What motion 9 shows is not known yet; "lunge" in the name is a guess.

   When the game runs it: once a frame while the Leech Man is in action 1, step 7. Leechman_NoticeTarget starts this
   step when the target it noticed is bleeding (status 2).
   In: t, the Leech Man. Out: nothing; the Leech Man itself is changed.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Leechman_LungeStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Leechman_PlayMotion(t, 9, 0.0f);
        break;
    case 1:
        /* Piece 1: when the motion ends, choose the next action. */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Leechman_ChooseAction(t);
        }
        break;
    }
}

/* Action 1, step 8: the Leech Man goes for an item on the floor.

   What the player sees: the Leech Man runs across the room to the nearest item lying about.
   When the game runs it: once a frame while the Leech Man is in action 1, step 8.
   In: t, the Leech Man. Out: nothing; the Leech Man itself is changed.

   It gives up after a minute (and that item is then taken out of the game), goes on to step 9 within 100 units of the
   item, and to step 13 when it stands facing a door.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Leechman_ChaseItem(Thing *t) {
    Leechman *l = (Leechman *)t; /* the same Leech Man, seen as its own part of the record */
    f32 dx; /* left-right distance */
    f32 dz; /* front-back distance */

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Leechman_PlayMotion(t, 3, 0.0f); /* motion 3, the run */
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        /* Piece 0: find the nearest item. With none, choose an idle step instead. */
        t->pickup = ItemActor_FindNearestToPos(t->pos, &l->itemPos.x);
        if (t->pickup == 0) {
            Leechman_ChooseIdleStep(t);
            return;
        }
        /* Remember where the item lies. A new item starts a one-minute timer; the same item as before keeps its timer.
           */
        l->itemPos = gRoomItems[t->pickup].posVec;
        if (l->timedItem != t->pickup) {
            t->timer2 = 3600 / gFrameStep;
            l->timedItem = t->pickup;
        }
        /* Find the first route point on the way there (0xFF: none). If there is one, (online) tell the other
           players' machines which point it heads for (message 0x38). */
        t->node = 0xFF;
        t->nextNode = Nav_NextPoint(t->goalPos, &l->itemPos.x, t->pos);
        if (t->nextNode != 0xFF) {
            Enemy_SendChangedMessage(t, 0x38);
        }
        break;
    case 1:
        /* Piece 1. The minute is up: the item is removed from the game (and the other machines are told) and the Leech
           Man picks an idle step. */
        if (--t->timer2 < 0) {
            ItemSlot_FreeType3200AndSendOp4(t->pickup);
            Leechman_ChooseIdleStep(t);
            return;
        }
        /* Run, at the Leech Man's own speed. */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeeds[t->speedRow].speed);
        /* Within 100 units of the item: step 9. Facing a door: step 13. */
        dx = l->itemPos.x - t->pos[0];
        dz = l->itemPos.z - t->pos[2];
        if (Math_SafeSqrt(dx * dx + dz * dz) < 100.0f) {
            Leechman_StartAction(t, 1, 9);
            return;
        }
        if (Leechman_IsFacingDoor((DrawObjFull *)t) != 0) {
            Leechman_StartAction(t, 1, 13);
            return;
        }
        /* Still on the way: on coming within 50 units of the route point it heads for, take the next point (and tell
           the others, message 0x38). With no points left (0xFF), head straight for the item. */
        if (t->nextNode != 0xFF && t->node != t->nextNode) {
            dx = t->goalPos[0] - t->pos[0];
            dz = t->goalPos[2] - t->pos[2];
            if (Math_SafeSqrt(dx * dx + dz * dz) < 50.0f) {
                t->node = t->nextNode;
                t->nextNode = Nav_NextPoint(t->goalPos, &l->itemPos.x, t->pos);
                if (t->nextNode != 0xFF) {
                    Enemy_SendChangedMessage(t, 0x38);
                }
            }
        } else {
            t->goalPosVec = l->itemPos;
        }
        /* turn towards where it is heading, at most turnSpeed (4 degrees) a frame */
        t->rot[1] += S16_ClampAbs(Geom_HeadingTo(t->pos, t->goalPos) - t->rot[1], t->turnSpeed);
        break;
    }
}

/* Action 1, step 9: the Leech Man stands over the item.

   What the player sees: the Leech Man turns to the item, bends to it and stays there for 40 seconds.
   When the game runs it: once a frame while the Leech Man is in action 1, step 9.
   In: t, the Leech Man. Out: nothing; after the 40 seconds it goes on to step 10, taking the item.

   The pieces, by the number in t->act[2]: 0 start motion 35 and find the item; 1 turn towards it until the motion ends;
   2 face it exactly and start motion 36; 3 hold for 40 seconds (2400 ticks).

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Leechman_ReachItem(Thing *t) {
    Leechman *l = (Leechman *)t; /* the same Leech Man, seen as its own part of the record */

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Leechman_PlayMotion(t, 35, 0.0f);
        t->pickup = ItemActor_FindNearestToPos(t->pos, &l->itemPos.x);
        l->itemPos = gRoomItems[t->pickup].posVec;
        /* Offline, it becomes heavy (weight 100), so characters cannot push it aside. */
        if (is_session_offline() == 1) {
            t->weight = 100;
        }
        break;
    case 1:
        t->rot[1] += S16_ClampAbs(Geom_HeadingTo(t->pos, &l->itemPos.x) - t->rot[1], t->turnSpeed);
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->act[2]++; /* on to the next piece */
        }
        break;
    case 2:
        t->act[2]++; /* on to the next piece */
        t->rot[1] = Geom_HeadingTo(t->pos, &l->itemPos.x);
        Leechman_PlayMotion(t, 36, 0.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        t->timer1 = 2400 / gFrameStep;
        break;
    case 3:
        if (--t->timer1 < 0) {
            Leechman_StartAction(t, 1, 10);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Action 1, step 10: the Leech Man takes the item.

   What the player sees: the Leech Man plays one motion (0x25) and the item is gone.
   When the game runs it: once a frame while the Leech Man is in action 1, step 10.
   In: t, the Leech Man. Out: nothing; the item is removed from the game, and the Leech Man picks an idle step.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Leechman_TakeItemStep(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Leechman_PlayMotion(t, 0x25, 0.0f);
        /* Find the nearest item again and note it as the one it takes (pickup). Code note: written through its place
           in the record (0xC38) so it rebuilds exactly. */
        *(u8 *)((s32)t + VER(0xC38, 0xC56)) = ItemActor_FindNearestToPos(t->pos, &((Leechman *)t)->itemPos.x);
        /* remove that item from the game and tell the other players' machines */
        ItemSlot_FreeType3200AndSendOp4(t->pickup);
        /* Offline, its weight goes back to the usual one for its kind (Leechman_ReachItem made it heavy). */
        if (is_session_offline() == 1) {
            t->weight = Actor_GetPushWeight((DrawObjFull *)t);
        }
        break;
    case 1:
        /* Piece 1: when the motion ends, pick an idle step. */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Leechman_ChooseIdleStep(t);
        }
        break;
    }
}

/* Action 1, step 11: the Leech Man walks to the point where it leaves the room.

   What the player sees: the Leech Man walks off towards a certain spot in the room.
   When the game runs it: once a frame while the Leech Man is in action 1, step 11.
   In: t, the Leech Man. Out: nothing; within 10 units of the point it goes on to step 12 (leaving).

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Leechman_WalkToPoint(Thing *t) {
    Leechman *l = (Leechman *)t; /* the same Leech Man, seen as its own part of the record */
    f32 dx;
    f32 dz;
    f32 dist; /* how far it is from the point */

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Leechman_PlayMotion(t, 2, 0.0f); /* motion 2, the walk */
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        /* Piece 0: find the nearest of the room's Leech Man points and the first route point on the way there (0xFF:
           none); (online) tell the others which route point it heads for (message 0x38). The time spent in this room
           starts again from 0. */
        Leechman_FindNearestRoomPoint((DrawObjFull *)t, &l->pointPos.x);
        t->node = 0xFF;
        t->nextNode = Nav_NextPoint(t->goalPos, &l->pointPos.x, t->pos);
        if (t->nextNode != 0xFF) {
            Enemy_SendChangedMessage(t, 0x38);
        }
        l->chaseTime = 0;
        break;
    case 1:
        /* move the animation on by one frame */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeeds[t->speedRow].speed);
        /* Piece 1: how far to the point? Within 10 units: walls stop being solid for it, and step 12 begins. */
        dx = l->pointPos.x - t->pos[0];
        dz = l->pointPos.z - t->pos[2];
        dist = Math_SafeSqrt(dx * dx + dz * dz);
        if (dist < 10.0f) {
            t->moveFlags |= 1; /* for this frame: walls do not stop it */
            Leechman_StartAction(t, 1, 12);
            return;
        }
        /* Still on the way: within 50 units of the route point it heads for, take the next one (and tell the others,
           message 0x38). With no route points left (0xFF), head straight for the leaving point; within 40 units of it,
           walls stop being solid. */
        if (t->nextNode != 0xFF && t->node != t->nextNode) {
            dx = t->goalPos[0] - t->pos[0];
            dz = t->goalPos[2] - t->pos[2];
            if (Math_SafeSqrt(dx * dx + dz * dz) < 50.0f) {
                t->node = t->nextNode;
                t->nextNode = Nav_NextPoint(t->goalPos, &l->pointPos.x, t->pos);
                if (t->nextNode != 0xFF) {
                    Enemy_SendChangedMessage(t, 0x38);
                }
            }
        } else {
            t->goalPosVec = l->pointPos;
            if (dist < 40.0f) {
                t->moveFlags |= 1; /* for this frame: walls do not stop it */
            }
        }
        /* turn towards where it is heading */
        t->rot[1] += S16_ClampAbs(Geom_HeadingTo(t->pos, t->goalPos) - t->rot[1], t->turnSpeed);
        break;
    }
}

/* Action 2, attacking: runs the step it is in (act[1]) from its list of attack steps (jtbl_006D6F80 in
   step_tables_f1.c: the swipe, the reach and the two grabs).

   When the game runs it: once a frame while the Leech Man is in action 2.
   In: t, the Leech Man. Out: nothing.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Leechman_Attack(Thing *t) {
    /* its attack note (unkC37) starts at 1 each frame; the swipe adds bits for a touch or a miss (Leechman_SwipeTarget)
       */
    t->unkC37 = 1;
    /* On the step's first frame, make sure it is drawn. */
    if (t->act[2] == 0) {
        t->visible = 1; /* drawn */
    }
    jtbl_006D6F80[t->act[1]](t);
}

/* Action 2, step 0: the Leech Man swipes at its target.

   What the player sees: the Leech Man swings an arm at you, the left or the right by where you stand, with a sound. It
   keeps turning towards you for the first 28 animation frames of the swing.
   When the game runs it: once a frame while the Leech Man is in action 2, step 0. Nothing happens without a target.
   In: t, the Leech Man. Out: nothing; when the swing ends it chooses its next action.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Leechman_SwipeTarget(Thing *t) {
    if (t->target == NULL) {
        return;
    }
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->contactFlags &= ~1; /* contact flag 1 off: touching someone now counts as a hit */
        /* Piece 0: target to one side, motion 12 and sound 0x4A; to the other, motion 13 and sound 0x4B. */
        if (t->targetAngle < 0) {
            Leechman_PlayMotion(t, 12, 0.0f);
            Sound_StartFromBank((SndOwner *)t, 0x4A, 1);
        } else {
            Leechman_PlayMotion(t, 13, 0.0f);
            Sound_StartFromBank((SndOwner *)t, 0x4B, 1);
        }
        break;
    case 1:
        /* Piece 1: up to frame 28, keep turning towards the target. */
        if (t->motionTracks[0].frame <= 28.0f) {
            t->rot[1] += S16_ClampAbs(t->targetAngle, t->turnSpeed);
        }
        /* When the swing ends: contact flag back on, choose the next action, and start the 150-tick wait (two and a
           half seconds) before it may swipe again (Leechman_ChooseAction checks timer0). */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->contactFlags |= 1;
            Leechman_ChooseAction(t);
            t->timer0 = 150 / gFrameStep;
        }
        /* Note what happened in its attack note (unkC37): a touch (8 for the left arm, motion 12; 0x10 for the right,
           motion 13); or, at frame 44 with no touch, a miss (2 for the left, 4 for the right). */
        if (Enemy_HasTouchedCharacter(t) != 0) {
            if (t->motion == 12) {
                t->unkC37 |= 8;
            } else {
                t->unkC37 |= 0x10;
            }
        } else if (t->motionTracks[0].frame == 44.0f) {
            if (t->motion == 12) {
                t->unkC37 |= 2;
            } else {
                t->unkC37 |= 4;
            }
        }
        break;
    }
}

/* Action 3, hurt: runs the step it is in (act[1]) from its list of hurt steps (jtbl_23A890: the flinch and the
   knock-down).

   When the game runs it: once a frame while the Leech Man is in action 3.
   In: t, the Leech Man. Out: nothing.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Leechman_Hurt(Thing *t) {
    /* its set is marked hurt this frame (bit 0x10 of the dead byte, cleared every frame) */
    gEnemySets[t->set].dead |= 0x10;
    t->unkC37 = 1; /* its attack note starts at 1 */
    if (t->act[2] == 0) {
        t->visible = 1; /* drawn */
    }
    (&jtbl_23A890)[t->act[1]](t);
}

/* Action 3, step 0: the Leech Man flinches.

   What the player sees: the Leech Man jerks from the hit, to one side or the other by where it was hit, then carries
   on.
   When the game runs it: once a frame while the Leech Man is in action 3, step 0.
   In: t, the Leech Man. Out: nothing; when the motion ends it is in action 1, step 4 (waiting), at piece 10.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Leechman_Flinch(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        /* Motion 0x17 or 0x18, by the side the hit came from (hitWhere is 0 or 1, set by Leechman_TakeHit). */
        Leechman_PlayMotion(t, (t->hitWhere & 1) + 0x17, 0.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        break;
    case 1:
        /* Piece 1: when it ends, wait (action 1, step 4), coming in at piece 10. */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Leechman_StartAction(t, 1, 4);
            t->act[2] = 10;
        }
        break;
    }
}

/* Action 4, down: runs the step it is in (act[1]) from its list of down steps (jtbl_006D6F90, step_tables_f1.c).

   When the game runs it: once a frame while the Leech Man is in action 4.
   In: t, the Leech Man. Out: nothing.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Leechman_Down(Thing *t) {
    t->unkC37 = 0; /* its attack note is cleared */
    if (t->act[2] == 0) {
        t->visible = 1; /* drawn */
    }
    jtbl_006D6F90[t->act[1]](t);
}

/* Action 4, step 0: the Leech Man lies on the ground.

   What the player sees: the knocked-down Leech Man lies there, now still, now twitching, until it is time to get up.
   When the game runs it: once a frame while the Leech Man is in action 4, step 0.
   In: t, the Leech Man. Out: nothing; when its wait ends it goes to step 1 (getting up).

   The pieces, by the number in t->act[2]: 0 start; 1 hold still for a random half to one second; 2 play the motion
   once, then hold again for 1 to 3 seconds; 5 start the motion afresh.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Leechman_LieDownStep(Thing *t) {
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->moveFlags |= 4; /* for this frame: nothing can hit it */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Leechman_PlayMotion(t, 0x1F, 0.0f); /* motion 0x1F, lying on the ground */
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        Enemy_ForgetTargets(t); /* forget who it was after */
        Enemy_StartReactionTimer(t); /* start the wait before it gets up */
        t->timer3 = (random_number(1) % 30 + 30) / gFrameStep; /* hold still for 30 to 59 ticks first */
        break;
    case 1:
        /* Piece 1: the wait is over: get up (step 1). Otherwise hold the motion still until the short timer ends, then
           piece 2. */
        if (--t->timer1 < 0) {
            Leechman_StartAction(t, 4, 1);
        } else {
            if (--t->timer3 < 0) {
                t->act[2] = 2;
            }
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
        break;
    case 2:
        /* Piece 2: the wait is over: get up. Otherwise play the motion; when it ends, hold still again for 60 to 179
           ticks (piece 1). */
        if (--t->timer1 < 0) {
            Leechman_StartAction(t, 4, 1);
        } else if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            t->act[2] = 1;
            t->timer3 = (random_number(1) % 120 + 60) / gFrameStep;
        }
        break;
    case 5:
        /* Piece 5: Leechman_Init starts here when a room loads with the Leech Man lying down. Start the motion afresh
           and hold still for 30 to 59 ticks. */
        t->act[2] = 1;
        Leechman_PlayMotion(t, 0x1F, 0.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        t->timer3 = (random_number(1) % 30 + 30) / gFrameStep;
        break;
    }
}

/* Action 4, step 2: the Leech Man lies still. The same as Leechman_LieDownStep above with another lying motion (0x20),
   and when the wait ends it goes to step 3 (the other get-up).

   What the player sees: the Leech Man lies as if dead, twitching now and then, until it gets up.
   In: t, the Leech Man. Out: nothing.

   When the game runs it: once a frame while the Leech Man is in action 4, step 2.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Leechman_LieStillStep(Thing *t) {
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->moveFlags |= 4; /* for this frame: nothing can hit it */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Leechman_PlayMotion(t, 0x20, 0.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        Enemy_ForgetTargets(t);
        Enemy_StartReactionTimer(t);
        t->timer3 = (random_number(1) % 30 + 30) / gFrameStep;
        break;
    case 1:
        /* Piece 1: the wait is over: get up (step 3). Otherwise hold still until the short timer ends. */
        if (--t->timer1 < 0) {
            Leechman_StartAction(t, 4, 3);
        } else if (--t->timer3 < 0) {
            t->act[2] = 2;
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
        break;
    case 2:
        /* Piece 2: the wait is over: get up. Otherwise play the motion once, then hold still again. */
        if (--t->timer1 < 0) {
            Leechman_StartAction(t, 4, 3);
        } else if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 1) {
            t->act[2] = 1;
            t->timer3 = (random_number(1) % 120 + 60) / gFrameStep;
        }
        break;
    case 5:
        /* Piece 5: as in Leechman_LieDownStep (a room loads with it lying here). Start the motion afresh and hold
           still. */
        t->act[2] = 1;
        Leechman_PlayMotion(t, 0x20, 0.0f);
        Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
        t->timer3 = (random_number(1) % 30 + 30) / gFrameStep;
        break;
    }
}

/* Action 5, hidden: the Leech Man is out of sight. Runs the step it is in (act[1]) from its list of hidden steps
   (jtbl_006D6FB0, step_tables_f1.c).

   When the game runs it: once a frame while the Leech Man is in action 5.
   In: t, the Leech Man. Out: nothing.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Leechman_Hidden(Thing *t) {
    t->unkC37 = 0; /* its attack note is cleared */
    t->noFloor = 1; /* it is not put on the floor */
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x301; /* players' aim skips it (1); partners ignore it (0x200); flag 0x100 (not known yet) */
    jtbl_006D6FB0[t->act[1]](t);
}

/* Action 5, step 0: the Leech Man stays hidden.

   What the player sees: nothing; the Leech Man is not in the room.
   When the game runs it: once a frame while the Leech Man is in action 5, step 0.
   In: t, the Leech Man. Out: nothing.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Leechman_StayHidden(Thing *t) {
    /* For this frame: walls do not stop it (1), it keeps its floor (2), nothing can hit it (4), it is not scaled to its
       size (8), and movement flag 0x10 (what it does is not known yet). */
    t->moveFlags |= 0x1F;
    t->visible = 0; /* not drawn */
    t->skipRootMotion = 1; /* its animation does not move it this frame */
    if (t->act[2] == 0) {
        t->act[2]++; /* on to the next piece */
        /* On the first frame, clear the step its animation last asked to move it (rootMove), so nothing is left over.
           */
        t->rootMove[2] = 0;
        t->rootMove[1] = 0;
        t->rootMove[0] = 0;
    }
}

/* Action 5, step 1: the Leech Man comes into the room at one of its points.

   What the player sees: a short while after the room's effect at that point starts, the Leech Man appears there and
   plays its entering motion.
   When the game runs it: once a frame while the Leech Man is in action 5, step 1.
   In: t, the Leech Man. Out: nothing; at the end it is no longer hidden and picks an idle step.

   The pieces, by the number in t->act[2]:
        0  hidden; put it at the room's point for it, 221 units up; a one-second wait
        1  after the second: start the room's effect for that point, and wait the time the effect asks for
        2  after that: show it and start the entering motion (5)
        3  when the motion ends: no longer hidden; tell the others; pick an idle step
   A room with no such point sets the piece to 0xFF, which no piece handles: the Leech Man stays hidden.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Leechman_EnterAtPlace(Thing *t) {
    Leechman *l = (Leechman *)t; /* the same Leech Man, seen as its own part of the record */
    ReenterDelays delays; /* a small table of waiting times */

    t->moveFlags |= 0xC; /* for this frame: nothing can hit it (4), it is not scaled to its size (8) */
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->visible = 0; /* not drawn */
        t->skipRootMotion = 1; /* its animation does not move it this frame */
        t->moveFlags |= 3; /* for this frame: walls do not stop it, it keeps its floor */
        t->timer1 = 60 / gFrameStep; /* one second */
        /* The room has points for a Leech Man: take the one its record names (place), and (online) tell the others
           its new place (message 0x35). */
        if (gRoomLeechmanPointCounts[t->room] > 0) {
            Leechman_GetSpawnPoint(t->pos, (u8)t->room, gEnemySets[t->set].place);
            t->pos[1] += 221.0f;
            Enemy_SendChangedMessage(t, 0x35);
        } else {
            t->act[2] = 0xFF;
        }
        l->wait = 3600 / gFrameStep; /* it will stay in this room at least a minute before it may leave */
        /* Start its trail of leech effects, unless that was done before (unkD33 counts up once they start). */
        if (l->unkD33 == 0) {
            Leechman_SpawnLeechEffects(t);
        }
        break;
    case 1:
        t->skipRootMotion = 1; /* its animation does not move it this frame */
        t->moveFlags |= 3; /* for this frame: walls do not stop it, it keeps its floor */
        /* Piece 1: after the second, start the room's effect for this point once. The effect's answer picks how long
           to wait from a small table (D_0023A8A0). */
        if (--t->timer1 < 0) {
            delays = D_0023A8A0;
            t->act[2]++; /* on to the next piece */
            t->timer1 = delays.frames[Room_StartPairCurveOnce(
                (s8)t->room, gEnemySets[t->set].place)];
        }
        break;
    case 2:
        t->skipRootMotion = 1; /* its animation does not move it this frame */
        t->moveFlags |= 3; /* for this frame: walls do not stop it, it keeps its floor */
        /* Piece 2: after that wait, show the Leech Man and start motion 5. */
        if (--t->timer1 < 0) {
            t->act[2]++; /* on to the next piece */
            t->visible = 1; /* drawn */
            Leechman_PlayMotion(t, 5, 0.0f);
        }
        break;
    case 3:
        /* Piece 3: when the motion ends, clear the hidden-step note (unkC2B: the hidden step plus 1; 0 is not hidden)
           in the Leech Man and in its record, tell the others (message 0x32 carries the note), and pick an idle step.
           */
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            t->unkC2B = 0;
            gEnemySets[t->set].hiddenStep = 0;
            Enemy_SendChangedMessage(t, 0x32);
            Leechman_ChooseIdleStep(t);
        }
        break;
    }
}

/* The Leech Man reacts to a target it has just noticed.

   What the player sees: the Leech Man turns its attention to someone: usually it chooses an attack or an approach; for
   a bleeding target (status 2) it starts step 7 first.
   When the game runs it: when an idle step finds a target.
   In: t, the Leech Man. Out: nothing. Nothing happens without a target, or while it is going for an item (step 8).

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Leechman_NoticeTarget(Thing *t) {
    DrawObjFull *target = t->target; /* who it noticed */

    if (target == NULL) {
        return;
    }
    /* Going for an item (step 8): ignore the target. The test is written as a "switch" with one case, as the original
       has it. */
    switch (t->act[1]) {
    case 8:
        return;
    }
    /* the time spent in this room starts again */
    ((Leechman *)t)->chaseTime = 0;
    if (!(target->status & 2)) {
        Leechman_ChooseAction(t);
        return;
    }
    /* Bleeding: remember what it was doing and start action 1, step 7. */
    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[0] = 1;
    t->act[1] = 7;
    t->act[2] = 0;
    t->act[3] = 0;
    t->tellOthers = 1; /* (online) tell the other players' machines */
}

/* Picks at random which way the Leech Man turns in its "turn while idle" step (action 1, step 2): 0 or 1, kept in
   act[3]. In any other step it does nothing.

   In: o, the Leech Man. Out: nothing.

   When the game runs it: from Leechman_SetStepTimers, when a step starts.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Leechman_RollTurnSide(Actor *o) {
    if (o->act[0] == 1) {
        /* Only in the idle turn (step 2). Code note: written as a "switch" with one case so it rebuilds exactly. */
        switch (o->act[1]) {
        case 2:
            o->act[3] = (u16)random_number(1) & 1;
            break;
        }
    }
}

/* Starts the motion that goes with the Leech Man's current action and step.

   When the game runs it: when the Leech Man is put straight into a step: when a room loads (Leechman_Init), or from
   another player's machine's message.
   In: t, the Leech Man. Out: nothing.

   Down (action 4): the lying motion of that step: 0x1F for step 0, 0x20 for step 2 (lying still), 0x21 for step 4
   and 0x22 for step 6 (the two turned ways), and 0x1F for any other. Any other action: motion 0 (standing).

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Leechman_SetStartMotion(Thing *t) {
    if (t->act[0] == LEECHMAN_ACT_DOWN) {
        switch (t->act[1]) {
        case 0:
            Leechman_PlayMotion(t, 0x1F, 0.0f);
            break;
        case 2:
            Leechman_PlayMotion(t, 0x20, 0.0f);
            break;
        case 4:
            Leechman_PlayMotion(t, 0x21, 0.0f);
            break;
        case 6:
            Leechman_PlayMotion(t, 0x22, 0.0f);
            break;
        default:
            Leechman_PlayMotion(t, 0x1F, 0.0f);
            break;
        }
    } else {
        Enemy_StartMotion(t, 0, 0.0f, 0.0f);
    }
    Actor_SetTrackRestartMarks((DrawObjFull *)t); /* mark every animation layer to start over */
}

/* Gives one of the points a room has for a Leech Man to come out at.

   When the game runs it: when the Leech Man comes out in a room.
   In: out, where to write the point's place (left-right, up-down, front-back); room, the room; index, which of the
   room's points (counted from 0). Out: 1 and the point; or 0 when the room has no point of that number.

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 Leechman_GetSpawnPoint(f32 *out, u8 room, s8 index) {
    f32 *src; /* the point in the table */

    if (index >= 0 && index < gRoomLeechmanPointCounts[room]) {
        src = gLeechmanRoomPoints[room] + index * 3;
        *(Vec3 *)out = *(Vec3 *)src;
        return 1;
    }
    return 0;
}
#ifdef VERSION_F1_PAL
typedef struct LeechmanTracker {
    u8 pad0[0xD49];
    u8 seen; /* one bit per player */
    s8 last; /* the player who came last, or -1 */
} LeechmanTracker;
#define LEECH_SEEN(o) ((o)->seen)
#define LEECH_LAST(o) ((o)->last)
#else
#define LEECH_SEEN(o) ((o)->unkD30[1])
#define LEECH_LAST(o) ((o)->fired)
#define LeechmanTracker DrawObjFull
#endif

/* Keeps track of which players are bleeding (status 2), the state the Leech Man goes after.

   What the player sees: the Leech Man goes after the last player who started bleeding, even into another room.
   When the game runs it: once a frame for the Leech Man.
   In: o, the Leech Man. Out: nothing. It keeps a list of who is bleeding (status2Mask: player 0 is the value 1,
   player 1 the value 2, player 2 the value 4, player 3 the value 8) and the number of the last player to start
   (rememberedSlot; -1: nobody).

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Leechman_TrackFlaggedPlayers(LeechmanTracker *o) {
    Leechman *l = (Leechman *)o; /* the same Leech Man, seen as its own part of the record */
    s32 i; /* the player's number */
    DrawObjFull *p = gPlayers; /* the player */

    for (i = 0; i < *(s8 *)&gCharacterCount; i++, p++) {
        if (p->active != 0) {
            /* This player is bleeding. If that is new, they are the latest. Note them on the list. */
            if (p->status & 2) {
                if (!(l->status2Mask & (1 << i))) {
                    l->rememberedSlot = i;
                }
                l->status2Mask |= 1 << i;
            } else {
                /* This player is not bleeding: if they were the latest, nobody is; take them off the list. */
                if (l->rememberedSlot == i) {
                    l->rememberedSlot = -1;
                }
                l->status2Mask &= ~(1 << i);
            }
        }
    }
}

/* Runs two repeating countdowns for the Leech Man and gives each as a fraction from 1 down to 0.

   What the player sees: probably parts of the Leech Man bobbing up and down, one over 450 frames (15 seconds) and one
   over 90 (3 seconds). Char_SetRenderOffset reads the same two places of an actor as heights by which to lift what is
   drawn.
   When the game runs it: once a frame, as a task of its own (a small job the game runs each frame) that belongs to
   one Leech Man; Leechman_Init starts it.
   In: o, the task. Out: nothing; the fractions are written into the Leech Man (phaseA and phaseB).

   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Leechman_UpdatePulses(DrawObjFull *o) {
    Leechman *target = (Leechman *)((PhaseView *)o)->unk28; /* the Leech Man this task belongs to */

    switch (o->act[0]) {
    case 0:
        /* First call: start both countdowns, at 450 and 90. */
        o->act[0]++;
        o->act[1] = 0;
        o->timer0 = 450;
        o->timer1 = 90;
        o->visible = 1; /* drawn */
        break;
    case 1:
        /* After that: count both down; each starts again when it runs out (at 449 and 89). */
        if (--o->timer0 < 0) {
            o->timer0 = 449;
        }
        if (--o->timer1 < 0) {
            o->timer1 = 89;
        }
        target->phaseA = (f32)o->timer0 / 450.0f;
        target->phaseB = (f32)o->timer1 / 90.0f;
        break;
    }
}
