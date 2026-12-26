/* FILE 2 ONLY | game > player > player_37_f2.c */
/* File 2's pieces of monsters and NPCs, not yet sorted into their own files: simple animation steps, the scissortail's
   flying chases, idle lookouts and the choice of the next idle step, File 2 zombie steps, start places for the players,
   the poison effect under a character, a Wild Things enemy-group route step, and NPC talk.

   A character or monster runs one action at a time (act[0]), a step of that action (act[1]) and pieces of the step
   (act[2]). Frames: 30 a second; a count divided by gFrameStep (2 at 30 a second) is in 60ths of a second, and a plain
   count that drops by 1 each frame is in frames. Distances and places are in game units; turns are 0x10000 to a full
   turn.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "enemy_set_routes_f2.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"
#include "options.h"
#include "rwork.h"
#include "enemy.h"
#include "zone.h"
#include "game.h"
#include "effect.h"
#include "item.h"
#include "talkcond.h"
#include "vu0.h"
#include "task.h"
#include "gamma_hunter.h"
#include "gamma_hunter_f1.h"
#include "game_player_f2_decls.h"
#include "game_player_f1_decls.h"
#include "game_player_decls.h"
#include "player_37_f2_decls.h"

void Actor_ChangeMotionSlow(Thing *t, s32 motion, f32 start);
void Enemy32_ChooseNextAction(Thing *t);
void Enemy44_PickMotion();
s8 Enemy44_AdvanceMotions(Thing *t, f32 speed);

/* A character's start position: whole-unit coordinates and heading. */

extern void (*jtbl_0071F708[])(ActorD *a);

void Char_ClearStart(ActorD *a);
RenderWork *Effect_Spawn(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant,
                                                                        s32 flags, void *update);

extern SpeedRow gEnemySpeeds[];
extern SpeedRow gEnemySpeedsColumn1[];

s32 func_006511E0(Thing *t);
void Char_SaveStart(Thing *t);
void Enemy_SetMotion(Thing *t, s32 motion, f32 start);
void Enemy_PickNextIdleStep(Thing *t);

void Actor_ApplyRootMotion(Thing *t);

void Enemy_InitStepTimer(Thing *t);

s32 Npc_StepConversationTurn(u8 *, u8 *);
s32 Npc_SendActionToOthers(u8 *, s32);
s32 func_007037C0(u8 *);
s32 func_00703840();
s32 Npc_SaveRecordPlace();
void func_007036D0(void *arg0);
void Npc_RunTalk(u8 *arg0);
void func_007039B0(void *arg0);

/* Step 2 of the step table D_0071C400 (one File 2 monster's; which is not worked out yet): plays its animation 1 once
   (blended over 40 frames, Actor_ChangeMotionSlow), then goes on to action 1, step 9. Runs once a frame while the step
   lasts.
   In: t, the monster. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_StartMotion1(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Actor_ChangeMotionSlow(t, 1, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Actor_SetAction(t, 1, 9);
        }
        break;
    }
}

/* Step 3 of the same table D_0071C400: the monster stands with animation 0 until its wait (timer1, frames, set before
   the step) runs out, then Enemy32_ChooseNextAction picks what it does next. Runs once a frame while the step
   lasts.
   In: t, the monster. Out: nothing.
   Name: worked out from what it does (the "finish" is the end of the wait).

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_WaitThenFinish(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Actor_ChangeMotionSlow(t, 0, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        if (--t->timer1 < 0) {
            Enemy32_ChooseNextAction(t);
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Step 8 of the same table D_0071C400: plays animation 0xC once, with two marks on its main animation (2 and 0x80; what
   they do is not known yet), then goes on to action 1, step 6. Runs once a frame while the step lasts.
   In: t, the monster. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_StartMotionC(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        /* put two marks on the main animation (2 and 0x80; what they do is not known yet) */
        or_primary_motion_track_flags_82(t);
        Actor_ChangeMotionSlow(t, 0xC, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Actor_SetAction(t, 1, 6);
        }
        break;
    }
}

/* A monster gets up after being knocked down: its knock-down count goes back to 0, it plays animation 0x15 once, and
   then Enemy32_ChooseNextAction picks what it does next. Runs once a frame while the step lasts; nothing names
   this function in the code yet.
   In: t, the monster. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_GetUpFromKnockdown(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->knockDown = 0;
        Actor_ChangeMotionSlow(t, 0x15, 0.0f);
        break;
    case 1:
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
            Enemy32_ChooseNextAction(t);
        }
        break;
    }
}

/* Entry 0x7F of the table D_0071ED30: on a step's first frame (piece 0) it sets the monster's colour byte unkCE5 to 30
   and its wait (timer3) to half a second (15 frames in normal play at 30 a second; 30 at 60 a second). What the colour
   byte does is not worked out yet.
   In: a, the monster. Out: 0.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
s32 init_actor_frame_counts(ActorD *a) {
    switch (a->act[2]) {
    case 0:
        a->unkCE5 = 0x1E;
        a->timer3 = gOptions.halfRate ? 0xF : 0x1E;
    }
    return 0;
}

/* The poison effect a poisoned player carries (started by Effect_NewPoisonEffect), once a frame. The player sees
   bubbles rise at the poisoned character's feet from time to time, with a sound. While the character is poisoned
   (status bit 2), moving (func_00633B30), in the room this machine shows, and not under water: each time its wait runs
   out it starts effect 7 at the character's feet (5 game units above the floor) and plays sound 0x16, and waits 30 to
   37 frames (1 to 1.2 seconds) for the next. When the character is gone or no longer poisoned, the effect is freed.
   In: rw, the effect. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Effect_SpawnUnderOwnerPeriodically(RenderWork *rw) {
    ActorD *owner = rw->unk24;
    RenderWork *fx;
    f32 pos[3];

    if (owner != NULL && (owner->unkBB8.word & 2) != 0) {
        if ((func_00633B30(owner) & 0xFF) != 0 && owner->room == gOptions.room
            && (owner->inWater != 1 || !(owner->pos[1] <= owner->waterY))) {
            if (--rw->unkC < 0) {
                pos[0] = owner->pos[0];
                pos[2] = owner->pos[2];
                pos[1] = owner->floorY + 5.0f;
                fx = Effect_Spawn(NULL, pos, -1, 7, -1, 0x1A193,
                                                                                  Effect_UpdateThenFadeOut);
                if (fx != NULL) {
                    fx->unk12 = 0x5A;
                    fx->unkF0 = D_24918C;
                }
                rw->unkC = (random_number(1) & 7) + 0x1E;
                request_class0_actor_sound(owner, 0x16);
            }
        }
    } else {
        Effect_ReleaseParts(rw);
        Effect_Free(rw);
    }
}

/* The scissortail flies after its target (step 6 of its moving action, D_0071F680), once a frame. The player sees it
   come at the player in flight.
   Pieces (act[2]):
     0       start its flying animation 8 and, in a room with route points, plan its way (afresh unless it came from
             this step)
     1       count its wait (timer1, frames) down; when it runs out, or the target is within its chase reach, choose
             what to do about the target (Scissortail_ReactToTarget); else turn toward its way point (or the target,
             with no route points) by at most its turn speed a frame, and move on
     0xA-0xB its animation 6 to its end, then back to piece 0 (Scissortail_PlayMotion6)
   In: t, the scissortail. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_FlyChaseA(Thing *t) {
    s16 left;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Scissortail_StartMotion(t, 8);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        if (gNavNodeCount > 0) {
            if (t->prevAct[0] != 1 || t->prevAct[1] != 6) {
                Enemy_UpdateChaseGoal(t, 0);
            } else {
                Enemy_UpdateChaseGoal(t, 1);
            }
        }
        break;
    case 1:
        left = t->timer1 - 1;
        t->timer1 = left;
        if (left < 0) {
            Scissortail_ReactToTarget(t);
        } else if (t->targetDist < t->chaseRange) {
            Scissortail_ReactToTarget(t);
        } else {
            if (gNavNodeCount > 0) {
                t->rot[1] += S16_ClampAbs((s16)Geom_HeadingTo(t->pos, (f32 *)((u8 *)t + 0xC60)) - t->rot[1],
                        t->turnSpeed);
                Enemy_UpdateChaseGoal(t, 1);
            } else {
                t->rot[1] += S16_ClampAbs(t->targetAngle, t->turnSpeed);
            }
            Scissortail_SteerOffSurface(t);
        }
        /* move the animation on by one frame */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeeds[t->speedRow].speed);
        break;
    case 0xA:
    case 0xB:
        Scissortail_PlayMotion6(t);
        break;
    }
}

/* The same as Enemy_FlyChaseA with flying animation 9, its second turn speed and its second speed table (step 7 of
   D_0071F680). Once a frame while the step lasts.
   In: t, the scissortail. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_FlyChaseB(Thing *t) {
    s16 left;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Scissortail_StartMotion(t, 9);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        if (gNavNodeCount > 0) {
            if (t->prevAct[0] != 1 || t->prevAct[1] != 7) {
                Enemy_UpdateChaseGoal(t, 0);
            } else {
                Enemy_UpdateChaseGoal(t, 1);
            }
        }
        break;
    case 1:
        left = t->timer1 - 1;
        t->timer1 = left;
        if (left < 0) {
            Scissortail_ReactToTarget(t);
        } else if (t->targetDist < t->chaseRange) {
            Scissortail_ReactToTarget(t);
        } else {
            if (gNavNodeCount > 0) {
                t->rot[1] += S16_ClampAbs((s16)Geom_HeadingTo(t->pos, (f32 *)((u8 *)t + 0xC60)) - t->rot[1],
                        t->turnSpeed2);
                Enemy_UpdateChaseGoal(t, 1);
            } else {
                t->rot[1] += S16_ClampAbs(t->targetAngle, t->turnSpeed2);
            }
            Scissortail_SteerOffSurface(t);
        }
        /* move the animation on by one frame */
        Actor_AdvanceMotionTracks((DrawObjFull *)t, gEnemySpeedsColumn1[t->speedRow].speed);
        break;
    case 0xA:
    case 0xB:
        Scissortail_PlayMotion6(t);
        break;
    }
}

/* The File 2 scissortail's action 5 (entry 5 of D_0071F660): once a frame it runs the action's current step from
   jtbl_0071F708. In this action nothing can hit it, walls do not stop it and players' and partners' aim skips it
   (enemyFlags 0x301). On a step's first frame (piece 0) it shows it at full colour.
   In: a, the scissortail. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Actor_UpdateInvulnerable(ActorD *a) {
    a->moveFlags |= 5; /* for this frame: walls do not stop it, nothing can hit it */
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->unkCB0 |= 0x301;
    if (a->act[2] == 0) {
        a->unkCE6 = 0xFF;
        a->unkCE5 = 0xFF;
        a->unkCE4 = 0xFF;
        a->unkCE7 = 0xFF;
    }
    jtbl_0071F708[a->act[1]](a);
}

/* Puts the players at the start places a room's table gives: it copies the room's table of start places (the first word
   is how many, 32 bytes each) and puts each active player not yet placed and not busy (status bits 0x1F0 clear) at the
   place and heading of its start point, then marks it placed. Nothing names this function in the C yet.
   In: table, the room's start places. Out: nothing.
   Name: worked out from what it does.
   Code note: match: (kept this way to rebuild the original exactly) the (u32) in the loop test keeps the original's
   compare.

   Games: File 2 only.
   Versions: Japanese. */
void load_spawn_table_and_place_actors(s32 *table) {
    u8 i;
    ActorD *actor;
    SpawnPoint *spawn;

    D_24AFC8 = table[0];
    flMemcpy(D_48EC70, &table[1], D_24AFC8 << 5);
    for (i = 0; (u32)i < gCharacterCount; i++) {
        actor = &gPlayers[i];
        if (actor->active != 0) {
            if (gWorldState.players[i].placed == 0 && (actor->unkBB8.word & 0x1F0) == 0) {
                spawn = &D_48EC70[gWorldState.players[i].point];
                actor->pos[0] = spawn->x;
                actor->pos[1] = spawn->y;
                actor->pos[2] = spawn->z;
                actor->rot[0] = 0;
                actor->rot[1] = spawn->yaw;
                actor->rot[2] = 0;
                gWorldState.players[i].placed = 1;
                actor->unkBBC.word |= 1;
                Char_ClearStart(actor);
            }
        }
    }
}

/* Takes an NPC out of the room's NPC list (gNpcList, which ends at D_0023BE00), notes it in the list D_00386BA0 (room
   for 10; D_0023BDFC counts them) and empties it, keeping only its kind, so the slot can be used again. func_00652820
   runs it when an NPC is swapped for an enemy.
   In: t, the NPC. Out: 1 when done, 0 when the note list is full.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_006511E0(Thing *t) {
    u8 kind;

    if (D_0023BDFC == 0xA) {
        return 0;
    }
    kind = t->kind;
    D_00386BA0[D_0023BDFC] = t;
    D_0023BDFC++;
    if (gNpcList == t) {
        if (t->next == NULL) {
            D_0023BE00 = NULL;
            gNpcList = NULL;
        } else {
            t->next->prev = NULL;
            gNpcList = t->next;
        }
        memset(t, 0, 0x1180);
        t->kind = kind;
        return 1;
    } else if (D_0023BE00 == t) {
        if (t->prev == NULL) {
            D_0023BE00 = NULL;
            gNpcList = NULL;
        } else {
            t->prev->next = NULL;
            D_0023BE00 = t->prev;
        }
        memset(t, 0, 0x1180);
        t->kind = kind;
        return 1;
    } else {
        t->prev->next = t->next;
        t->next->prev = t->prev;
        memset(t, 0, 0x1180);
        t->kind = kind;
        return 1;
    }
}

/* Room script op 0x82's job (Scr_NpcAction): swaps an NPC for an enemy that stands in its place. The player sees the
   NPC vanish and an enemy carry on from the NPC's pose. It finds the shown NPC whose number (set) is who. When that NPC
   is in the room the player is in (gOptionsRoom), it finds a shown enemy in the same room, copies the NPC's pose to the
   enemy (Enemy_CopyPoseAndAdvanceStep), takes the NPC out of the room's NPC list (func_006511E0), hides it and puts it
   in action 7.
   In: who, the NPC's number. Out: 0 when it swapped them; 1 when the NPC or the enemy was not found, or the NPC is not
   in this room.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_00652820(s32 who) {
    Thing *a;
    Thing *b;
    u16 id;

    for (a = gNpcList; a != NULL; a = a->next) {
        if ((a->active & a->visible) && a->set == who) {
            break;
        }
    }
    if (a == NULL) {
        return 1;
    }
    id = a->room;
    if (id != gOptionsRoom[0]) {
        return 1;
    }
    for (b = gEnemyList; b != NULL; b = b->next) {
        if ((b->active & b->visible) && b->room == id) {
            break;
        }
    }
    if (b == NULL) {
        return 1;
    }
    Enemy_CopyPoseAndAdvanceStep(a, b);
    func_006511E0(a);
    a->visible = 0; /* not drawn */
    a->act[0] = 7;
    a->act[1] = 0;
    a->act[2] = 0;
    a->act[3] = 0;
    Char_SaveStart(a); /* remember where it stands as this begins */
    return 0;
}

/* Piece 0 of a File 2 zombie's idling (action 1, step 0; gZombieIdlePieces): starts its idle animation. It picks a new
   one (Enemy_PickIdleMotion) unless it was already idling (action 1, step 0 or 6), then clears its idle count and
   timer2 and moves on to piece 1.
   In: t, the zombie. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Zombie_StartIdle(Thing *t) {
    t->act[2]++; /* on to the next piece */
    if (t->prevAct[0] != 1 || (t->prevAct[1] != 0 && t->prevAct[1] != 6)) {
        FIELD(t, u8, 0xC56) = Enemy_PickIdleMotion(t);
    }
    Zombie_SetMotionBlend(t, FIELD(t, u8, 0xC56), 0);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    t->unkC37 = 0;
    t->timer2 = 0;
}

/* A zombie's piece that starts its animation 0x13 and moves on to the next piece. Nothing names this function in the C
   yet; Zombie_StartMotion13B is a copy.
   In: t, the zombie. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Zombie_StartMotion13(Thing *t) {
    t->act[2]++; /* on to the next piece */
    Zombie_SetMotionBlend(t, 0x13, 0);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* A File 2 zombie waits, frozen, for a player to come near (step 0x22 of gZombieMoveSteps), once a frame; nothing can
   hit it and the players' aim skips it. The player sees it stand still in animation 0x13 until they walk close.
   Pieces (act[2]):
     0  start animation 0x13
     1  hold it still; when it is set to notice (enemyFlags 0x800) and its target is within 100 game units times its
        setting params[5] (at least 100), set its wait to params[6] seconds (params[6] x 60 / gFrameStep frames) and
        tell the others
     2  hold still until the wait runs out, then start action 4, step 3
   In: t, the zombie. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Zombie_WaitUntilNear(Thing *t) {
    f32 reach;

    t->moveFlags = 5;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(t, 0x13, 0);
        break;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
        if (t->enemyFlags & 0x800) {
            reach = 100.0f * (f32)(u32)t->params[5];
            if (reach < 100.0f) {
                reach = 100.0f;
            }
            if (t->targetDist <= reach) {
                t->act[2]++; /* on to the next piece */
                t->timer1 = t->params[6] * 60 / gFrameStep;
                Enemy_ClearAndSendEvent(t, 0);
            }
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
        if (--t->timer1 <= 0) {
            Enemy_EnterAction(t, 4, 3);
        }
        break;
    }
}

/* The same as Zombie_WaitUntilNear with animation 0x12, ending in action 4, step 1 (step 0x23 of gZombieMoveSteps).
   In: t, the zombie. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Zombie_WaitUntilNear2(Thing *t) {
    f32 reach;

    t->moveFlags = 5;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Zombie_SetMotionBlend(t, 0x12, 0);
        break;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
        if (t->enemyFlags & 0x800) {
            reach = 100.0f * (f32)(u32)t->params[5];
            if (reach < 100.0f) {
                reach = 100.0f;
            }
            if (t->targetDist <= reach) {
                t->act[2]++; /* on to the next piece */
                t->timer1 = t->params[6] * 60 / gFrameStep;
                Enemy_ClearAndSendEvent(t, 0);
            }
        }
        break;
    case 2:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 0.0f); /* speed 0: hold the animation on its frame */
        if (--t->timer1 <= 0) {
            Enemy_EnterAction(t, 4, 1);
        }
        break;
    }
}

/* A copy of Zombie_StartMotion13: starts the zombie's animation 0x13 and moves on to the next piece. Nothing names it
   in the C yet.
   In: t, the zombie. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Zombie_StartMotion13B(Thing *t) {
    t->act[2]++; /* on to the next piece */
    Zombie_SetMotionBlend(t, 0x13, 0);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* Entry 4 of the zombie grab table D_00726A60: when the current animation ends, it starts animation 0x29, sets its
   count (timer1) to 4 rounds of it, and moves on to the next piece. Runs once a frame while the piece lasts.
   In: t, the zombie. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Zombie_ThenMotion29(Thing *t) {
    if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) > 0) {
        t->act[2]++; /* on to the next piece */
        t->timer1 = 4;
        Zombie_SetMotionBlend(t, 0x29, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    }
}

/* Starts a monster's animation, blended over 10 x gFrameStep animation frames (20 in normal play), or at once in its
   first action (action 0); when that animation already plays it only moves it on one frame. Npc_InitActor and
   func_006F20D0 use it.
   In: t, the monster; motion, the animation. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_StartMotionBlended(Thing *t, s32 motion) {
    f32 blend = 10.0f * (f32)gFrameStep;

    if (t->motion != motion) {
        if (t->act[0] == 0) {
            blend = 0.0f;
        }
        Enemy_StartMotionLayers(t, motion, 0.0f, blend);
        return;
    }
    Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
}

/* Wild Things' own enemy-group operation (EnemySet_RunScenarioOp calls it for that scenario): runs one of two kinds of
   route for a group of monsters. Kind x 0 or 1; y 0 starts the route (EnemySet_InitRouteWorkPhase or
   EnemySet_StartOnFixedRoute), y
   1 moves it on (EnemySet_RunRouteSteps or EnemySet_WalkFixedRoute). Other kinds do nothing.
   In: a, b, the group's records; x, the route kind; y, start (0) or move on (1). Out: the route step's answer, or 0.
   Code note: y is read as one byte, as the original does.

   Games: File 2 only.
   Versions: Japanese. */
s32 func_006F2740(void *a, void *b, u8 x, s32 y) {
    s32 r = 0;

    if ((u8)y == 0) {
        switch (x) {
        case 0:
            r = EnemySet_InitRouteWorkPhase(a, b);
            break;
        case 1:
            r = EnemySet_StartOnFixedRoute(a, b);
            break;
        }
    }
    if ((u8)y == 1) {
        switch (x) {
        case 0:
            r = EnemySet_RunRouteSteps(a, b);
            break;
        case 1:
            r = EnemySet_WalkFixedRoute(a, b);
            break;
        }
    }
    return r;
}

/* Step 0 of the crow's table D_0074EC50: the crow idles with animation 0 for a random 2 to 6 rounds, then picks another
   idle step (Enemy_PickNextIdleStep). Runs once a frame while the step lasts. When its wait to attack (timer3) is set
   it goes after its target at once (Enemy_GoAfterTarget); when it finds a target (Enemy_PickTarget) it waits a short
   random time (frames, from its wait row), then goes after it if it still has one.
   In: t, the crow. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_IdleLookout(Thing *t) {
    s16 n;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->timer1 = Enemy_RandomWaitFrames();
        Enemy_SetMotion(t, 0, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        if (t->timer3 != 0) {
            Enemy_GoAfterTarget(t);
            break;
        }
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 2) {
            n = t->timer1 - 1;
            t->timer1 = n;
            if (n < 0) {
                Enemy_PickNextIdleStep(t);
            }
            break;
        }
        if (Enemy_PickTarget(t, 0xFA)) {
            t->act[2]++; /* on to the next piece */
            t->timer0 = Enemy_RollWaitFrames(t->waitRow);
        }
        break;
    case 2:
        if (t->timer3 != 0) {
            Enemy_GoAfterTarget(t);
        } else {
            n = t->timer0 - 1;
            t->timer0 = n;
            if (n < 0) {
                if (Enemy_PickTarget(t, 0xFA)) {
                    Enemy_GoAfterTarget(t);
                } else {
                    t->act[2] = 1;
                }
            }
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Step 1 of the crow's table D_0074EC50: the same as Enemy_IdleLookout with animation 1, played once.
   In: t, the crow. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_IdleLookout2(Thing *t) {
    s16 n;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Enemy_SetMotion(t, 1, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        if (t->timer3 != 0) {
            Enemy_GoAfterTarget(t);
            break;
        }
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 2) {
            Enemy_PickNextIdleStep(t);
            break;
        }
        if (Enemy_PickTarget(t, 0xFA)) {
            t->act[2]++; /* on to the next piece */
            t->timer0 = Enemy_RollWaitFrames(t->waitRow);
        }
        break;
    case 2:
        if (t->timer3 != 0) {
            Enemy_GoAfterTarget(t);
        } else {
            n = t->timer0 - 1;
            t->timer0 = n;
            if (n < 0) {
                if (Enemy_PickTarget(t, 0xFA)) {
                    Enemy_GoAfterTarget(t);
                } else {
                    t->act[2] = 1;
                }
            }
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Step 6 of the crow's table D_0074EC50: the same as Enemy_IdleLookout with animation 6, for a random 2 to 6 rounds.
   In: t, the crow. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_IdleLookout3(Thing *t) {
    s16 n;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->timer1 = Enemy_RandomWaitFrames();
        Enemy_SetMotion(t, 6, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        if (t->timer3 != 0) {
            Enemy_GoAfterTarget(t);
            break;
        }
        if (Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f) == 2) {
            n = t->timer1 - 1;
            t->timer1 = n;
            if (n < 0) {
                Enemy_PickNextIdleStep(t);
            }
            break;
        }
        if (Enemy_PickTarget(t, 0xFA)) {
            t->act[2]++; /* on to the next piece */
            t->timer0 = Enemy_RollWaitFrames(t->waitRow);
        }
        break;
    case 2:
        if (t->timer3 != 0) {
            Enemy_GoAfterTarget(t);
        } else {
            n = t->timer0 - 1;
            t->timer0 = n;
            if (n < 0) {
                if (Enemy_PickTarget(t, 0xFA)) {
                    Enemy_GoAfterTarget(t);
                } else {
                    t->act[2] = 1;
                }
            }
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Step 0xA of the crow's table D_0074EC50: the crow rises straight up. Runs once a frame while the step lasts; the
   player sees it fly up out of the way.
   Pieces (act[2]):
     0  it is no longer put on the floor; its rise is 2.5 game units a frame
     1  when it is 1500 game units above pushB.unk6, go on to action 5, step 3. Else rise and tilt back (up to a
        quarter turn, 0x400 a frame) while 1700 + pushB.unk6 is not 0 (nearly always), or level out when it is; it also
        levels its sideways tilt
   In: t, the crow. Out: nothing.
   Name: worked out from what it does.
   Code note: match: (kept this way to rebuild the original exactly) the height test is written as a bare sum, which
   gives the original's compare order.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_FloatUp(Thing *t) {
    s16 n;

    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        t->noFloor = 1; /* it is not put on the floor */
        t->unkCC = 0.0f;
        t->unkD4 = 0.0f;
        t->unkD0 = 2.5f;
        break;
    case 1:
        t->skipRootMotion = 1; /* its animation does not move it this frame */
        if (!(t->pos[1] < (f32)0x5DC + t->pushB.unk6)) {
            t->act[0] = 5;
            t->act[1] = 3;
            t->act[2] = 0;
            t->act[3] = 0;
            return;
        }
        Actor_ApplyRootMotion(t);
        /* Rise and tilt back, else level out. */
        /* while the height sum is not zero, rise and tilt back */
        if ((f32)0x6A4 + t->pushB.unk6) {
            t->pos[1] += t->unkD0;
            n = t->rot[0] - 0x400;
            t->rot[0] = n;
            if (n < -0xFFF) {
                t->rot[0] = -0x1000;
            }
        } else {
            n = t->rot[0] + 0x400;
            t->rot[0] = n;
            if (n >= 0) {
                t->rot[0] = 0;
            }
        }
        n = t->rot[2];
        if (n > 0) {
            n -= 0x400;
            t->rot[2] = n;
            if (n <= 0) {
                t->rot[2] = 0;
            }
        } else {
            n += 0x400;
            t->rot[2] = n;
            if (n >= 0) {
                t->rot[2] = 0;
            }
        }
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* A monster's piece that plays its animation 0x15 over and over. Piece 5 (set from outside) starts the animation again.
   Nothing names this function in the C yet.
   In: t, the monster. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_LoopMotion15(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Enemy_SetMotion(t, 0x15, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        break;
    case 5:
        t->act[2] = 1;
        Enemy_SetMotion(t, 0x15, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    }
}

/* Steps 0 and 1 of the table D_0074ECD0: a monster stays hidden until its group is let out (gEnemySets released), then
   shows, plays animation 7 from its frame 20 and spins: params[5] x 256 turn units a frame (0x10000 a full turn).
   Nothing can hit it, walls do not stop it, the players' and partners' aim skips it, and it is not put on the floor.
   In: t, the monster. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_AppearAndSpin(Thing *t) {
    t->moveFlags = 5;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    t->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    t->noFloor = 1; /* it is not put on the floor */
    switch (t->act[2]) {
    case 0:
        t->visible = 0; /* not drawn */
        if (gEnemySets[t->set].released != 0) {
            t->act[2]++; /* on to the next piece */
            t->visible = 1; /* drawn */
            Enemy_SetMotion(t, 7, 20.0f);
            Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        }
        break;
    case 1:
        Actor_AdvanceMotionTracks((DrawObjFull *)t, 1.0f); /* move the animation on by one frame */
        t->rot[1] += (s16)((s8)t->params[5] << 8);
        break;
    }
}

/* Picks a monster's next idle step of action 1 when one idle ends (the crow's lookouts and others). Its row of three
   idle steps (D_0074ECE0, by unkB9F) gives the choice: it takes one of the other two at random (when its step is not in
   the row, it counts as the third). From step 7 or above it goes to step 9. It keeps the old action, sets the step's
   timer and tells the other machines.
   In: t, the monster. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_PickNextIdleStep(Thing *t) {
    s8 i;

    t->prevAct[0] = t->act[0];
    t->prevAct[1] = t->act[1];
    t->act[2] = 0;
    t->act[3] = 0;
    if (t->act[1] < 7) {
        switch ((u8)t->unkB9F & 3) {
        case 0:
        case 1:
        case 2:
        case 3:
            for (i = 0; i < 3; i++) {
                if (t->act[1] == D_0074ECE0[(u8)t->unkB9F & 3][i]) {
                    break;
                }
            }
            if (i >= 3) {
                i = 2;
            }
            t->nextStep = D_0074ECE0[(u8)t->unkB9F & 3][(s8)((i + (random_number(1) & 1) + 1) % 3)];
            break;
        }
    } else {
        t->nextStep = 9;
    }
    t->act[0] = 1;
    t->act[1] = t->nextStep;
    Enemy_InitStepTimer(t);
    t->tellOthers = 1; /* (online) tell the other players' machines */
}

/* Does nothing that matters: it only looks at the monster's piece when it has a target in action 1. Enemy_InitStepTimer
   calls it; it is kept so the code rebuilds the original.
   In: t, the monster. Out: nothing.
   Name: worked out from what it does.
   Code note: match: (kept this way to rebuild the original exactly) the original reads the piece and does nothing with
   it.

   Games: File 2 only.
   Versions: Japanese. */
static void Enemy_NoOpCheck(Thing *t) {
    if (t->target != NULL) {
        if (t->act[0] == 1) {
            switch (t->act[2]) {
            case 0:
                return;
            }
        }
    }
}

/* Sets a monster's step timer when it starts a step: both waits back to 0, then in action 1, step 0 a random short wait
   (2 to 6 frames, Enemy_RandomWaitFrames) and in step 8 a random 2 to 10 seconds (in 60ths of a second, divided by
   gFrameStep). Enemy_EnterActionStep, Enemy_GoAfterTarget, Enemy_PickNextIdleStep and func_006F6F10 call it.
   In: t, the monster. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_InitStepTimer(Thing *t) {
    u8 phase;

    t->timer1 = 0;
    *(s16 *)t->unkC = 0;
    switch (t->act[0]) {
    case 1:
        phase = t->act[1];
        switch (phase) {
        case 0:
            t->timer1 = Enemy_RandomWaitFrames();
            break;
        case 8:
            t->timer1 = ((random_number(1) & 0xFFFF) % 9 + 2) * 0x3C / gFrameStep;
            break;
        }
        break;
    case 2:
        break;
    case 3:
        break;
    case 4:
        break;
    }
    Enemy_NoOpCheck(t);
}

/* Puts a monster that was hit into action 3 (hurt) with a step by the hit's kind k (0, 1 or 2): steps 0, 1, 2 on the
   floor, or 3, 4, 5 while it is off the floor (noFloor, as in flight). Nothing names this function in the C yet.
   In: t, the monster; k, the hit's kind. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_EnterDamageStep(Thing *t, u8 k) {
    t->act[0] = 3;
    t->act[2] = 0;
    t->act[3] = 0;
    switch (k) {
    case 0:
        if (t->noFloor != 0) {
            t->act[1] = 3;
        } else {
            t->act[1] = 0;
        }
        break;
    case 1:
        if (t->noFloor != 0) {
            t->act[1] = 4;
        } else {
            t->act[1] = 1;
        }
        break;
    case 2:
        if (t->noFloor != 0) {
            t->act[1] = 5;
        } else {
            t->act[1] = 2;
        }
        break;
    }
}

/* One of an NPC's per-frame jobs (func_00703560): sets its command mode (byte 0xFEB) to 2 and shows it (visible, byte
   1). What mode 2 is is not worked out yet.
   In: arg0, the NPC. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_007036D0(void *arg0) {
    *(s8 *)((u8 *)arg0 + 0xFEB) = 2;
    *(s8 *)((u8 *)arg0 + 1) = 1;
}

/* An NPC's per-frame job while it talks (func_00703560): while it lives it runs its conversation (func_007037C0) and
   its turn to speak (Npc_StepConversationTurn). When it is hurt its command mode becomes 3; when dead, 4, with no
   health, and the others are told. Either change is sent to the other machines.
   In: arg0, the NPC. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Npc_RunTalk(u8 *arg0) {
    s32 life;

    life = Npc_GetLifeStatus();
    if (life == 0) {
        func_007037C0(arg0);
        Npc_StepConversationTurn(arg0, arg0 + 0x10C0);
        return;
    }
    if (life == 1) {
        *(s8 *)((u8 *)arg0 + 0xFEB) = 3;
    } else {
        *(s8 *)((u8 *)arg0 + 0xFEB) = 4;
        *(s16 *)((u8 *)arg0 + 0x540) = 0;
        queue_actor_message_with_zero_payload(*(u8 *)((u8 *)arg0 + 0xFD1));
    }
    Npc_SendActionToOthers(arg0, 0);
}

/* Phase 2 of an NPC's conversation (func_007037C0): it sets status bit 0x4000 (what it does is not known yet) and
   clears bit 0 of the NPC's flags at 0x546; when the NPC is not busy (byte 0xFE8 is 0), func_00703840 (not named yet)
   runs and the NPC's record keeps its place (Npc_SaveRecordPlace).
   In: arg0, the NPC. Out: nothing.

   Games: File 2 only.
   Versions: Japanese. */
void func_007039B0(void *arg0) {
    *(s32 *)((u8 *)arg0 + 0xBB8) = (s32)(*(s32 *)((u8 *)arg0 + 0xBB8) | 0x4000);
    *(u16 *)((u8 *)arg0 + 0x546) = (u16)(*(u16 *)((u8 *)arg0 + 0x546) & 0xFFFE);
    if (*(s8 *)((u8 *)arg0 + 0xFE8) == 0) {
        func_00703840();
        Npc_SaveRecordPlace();
    }
}

/* Step 2 of the table D_007507F0 (a File 2 monster not worked out yet): it starts its first animation
   (Enemy44_PickMotion) and plays it until its wait (timer1, frames, set before the step) runs out; then
   Enemy44_ChooseStep picks what it does next. Runs once a frame while the step lasts.
   In: t, the monster. Out: nothing.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_PlayThenFinish(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++; /* on to the next piece */
        Enemy44_PickMotion(t, 0, 0);
        break;
    case 1:
        if (--t->timer1 < 0) {
            Enemy44_ChooseStep(t);
        }
        Enemy44_AdvanceMotions(t, 1.0f);
        break;
    }
}

/* Starts animation "motion" for an enemy from frame "start", unless it already plays that one. In action 1 (moving
   about) the old animation blends into the new one over five frames (step 11 uses the blend the other way round);
   actions 0 and 5 switch at once. Many File 2 enemies use it; it is the same code as Crow_SetMotion. In: t, the enemy;
   motion; start. Out: nothing. Called by Crow_IdleLookout, Crow_IdleLookout3, Crow_IdleLookout4, Crow_ThreePartMotion,
   Enemy_AppearAndSpin and others.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Enemy_SetMotion(Thing *t, s32 motion, f32 start) {
    f32 blend = 0.0f;

    if (t->motion != motion) {
        if (t->act[0] == 0) {
            blend = 0.0f;
        } else if (t->act[0] == 1) {
            if (t->act[1] == 11) {
                blend = -5.0f * gFrameStep;
            } else {
                blend = 5.0f * gFrameStep;
            }
        } else if (t->act[0] == 5) {
            blend = 0.0f;
        }
        Enemy_StartMotionLayers(t, motion, start, blend);
    }
}
