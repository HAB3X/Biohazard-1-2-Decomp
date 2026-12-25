/* FILE 2 ONLY | game > player > player_37_f2.c */
/* File 2's pieces of monsters and NPCs, not yet sorted: simple motion steps, fly-chases, idle lookouts and the choice
   of the next idle step, File 2 zombie steps, start positions for a room's monsters, the poison effect under a
   character, a Wild Things enemy-set route step, and NPC talk.

   A character or monster runs one action at a time (act[0]), a step of it (act[1]) and pieces of the step (act[2]).
   Ticks: a sixtieth of a second; the game runs at 30 frames a second, two ticks a frame. Distances and places are in
   game units.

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

/* Starts motion 1, then sends the actor to action 1, step 9 when the animation ends. Runs from table D_0071C400[0x2].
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
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            Actor_SetAction(t, 1, 9);
        }
        break;
    }
}

/* Starts motion 0 and counts down the actor's wait, then runs its next step. Runs from table D_0071C400[0x3].
   Name: worked out from what it does.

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
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Starts motion 0xC, then sends the actor to action 1, step 6 when the animation ends. Runs from table
   D_0071C400[0x8].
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
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            Actor_SetAction(t, 1, 6);
        }
        break;
    }
}

/* Starts motion 0x15 and clears the actor's counter, then runs its next step when the animation ends.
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
        if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
            Enemy32_ChooseNextAction(t);
        }
        break;
    }
}

/* In piece 0 sets the byte at 0xCE5 to 30 and the timer at 0x12 to half a second (15 or 30 frames, by the 30-frames
   option); always returns 0. Runs from table D_0071ED30[0x7f].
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

/* Render work that, while its owner is flagged 2, in this room and above the height at 0x184 (tested when unk188 is
   1), creates effect 7 at the owner's floor every 30 to 37 ticks and plays sound 0x16; it ends when the owner is gone.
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

/* Walks after the target in motion 8: turns toward the goal (or the target, when gNavNodeCount is 0) by at most unkBDA
   a frame, and answers the target when the wait ends or it is near enough. Runs from table D_0071F680[0x6].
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
        Actor_AdvanceMotionTracks(t, gEnemySpeeds[t->speedRow].speed); /* move the animation on by one frame */
        break;
    case 0xA:
    case 0xB:
        Scissortail_PlayMotion6(t);
        break;
    }
}

/* Walks after the target in motion 9: turns toward the goal (or the target, when gNavNodeCount is 0) by at most unkBDC
   a frame, and answers the target when the wait ends or it is near enough. Runs from table D_0071F680[0x7].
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
        Actor_AdvanceMotionTracks(t, gEnemySpeedsColumn1[t->speedRow].speed); /* move the animation on by one frame */
        break;
    case 0xA:
    case 0xB:
        Scissortail_PlayMotion6(t);
        break;
    }
}

/* Runs the handler for the actor's current step after setting the actor's flags and, on the first tick, its full
   colour. Runs from table D_0071F660[0x5].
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

/* Loads the table of start positions and places every active actor that has not started yet at the position and
   heading its slot names.
   Name: worked out from what it does.
   Code note (match): the (u32) cast keeps the loop test on the unsigned count, as the original has it.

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

/* Takes one thing out of the room's thing list, queues it in D_00386BA0 (up to 10) and clears its 0x1180 bytes,
   keeping its kind. Returns 0 when the queue is full. Called by func_00652820.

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

/* Finds the active entry of the first list (gNpcList) whose character byte is who. If its id (0x1E2) is the current
   one in gOptionsRoom, finds the active entry of the second list with that id, copies the pose across, hides the first
   one and restarts it in action 7. Returns 0 when it did that, 1 otherwise. Called by Scr_NpcAction.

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

/* Starts the actor's chosen motion (re-picking it unless the actor came from the matching state) and clears its
   counters. Runs from table gZombieIdlePieces[0x0].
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

/* Moves to the next phase and starts motion 0x13.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Zombie_StartMotion13(Thing *t) {
    t->act[2]++; /* on to the next piece */
    Zombie_SetMotionBlend(t, 0x13, 0);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* Plays motion 0x13 and waits for the target to be near, then counts down a wait and moves the actor to action 4. Runs
   from table gZombieMoveSteps[0x22].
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
        Actor_AdvanceMotionTracks(t, 0.0f); /* speed 0: hold the animation on its frame */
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
        Actor_AdvanceMotionTracks(t, 0.0f); /* speed 0: hold the animation on its frame */
        if (--t->timer1 <= 0) {
            Enemy_EnterAction(t, 4, 3);
        }
        break;
    }
}

/* Plays motion 0x12 and waits for the target to be near, then counts down a wait and moves the actor to action 4. Runs
   from table gZombieMoveSteps[0x23].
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
        Actor_AdvanceMotionTracks(t, 0.0f); /* speed 0: hold the animation on its frame */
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
        Actor_AdvanceMotionTracks(t, 0.0f); /* speed 0: hold the animation on its frame */
        if (--t->timer1 <= 0) {
            Enemy_EnterAction(t, 4, 1);
        }
        break;
    }
}

/* Moves to the next phase and starts motion 0x13.
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Zombie_StartMotion13B(Thing *t) {
    t->act[2]++; /* on to the next piece */
    Zombie_SetMotionBlend(t, 0x13, 0);
    Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
}

/* When the animation reaches its end, moves to the next phase and starts motion 0x29 with a count of 4. Runs from
   table D_00726A60[0x4].
   Name: worked out from what it does.

   Games: File 2 only.
   Versions: Japanese. */
void Zombie_ThenMotion29(Thing *t) {
    if (Actor_AdvanceMotionTracks(t, 1.0f) > 0) {
        t->act[2]++; /* on to the next piece */
        t->timer1 = 4;
        Zombie_SetMotionBlend(t, 0x29, 0);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    }
}

/* Starts the given motion (with a blend unless the actor is in action 0) or ticks it when it is already playing.
   Called by Npc_InitActor, func_006F20D0.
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
    Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
}

/* Wild Things' enemy-set operation: runs a route record of kind x 0 or 1; y 0 starts it, y 1 moves it on (as
   Route_StepKind0Record, with a second kind). Other kinds return 0. y is read as a byte (the callers pass an int).
   Called by EnemySet_RunScenarioOp.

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
            r = func_006B2460(a, b);
            break;
        case 1:
            r = EnemySet_WalkFixedRoute(a, b);
            break;
        }
    }
    return r;
}

/* Idles with motion 0 for a random number of loops, then picks the next idle step (Enemy_PickNextIdleStep). Once it
   has a target, or its countdown unk12 runs, it goes after it (Enemy_GoAfterTarget): at once for the countdown, after
   a short wait for the target. Runs from table D_0074EC50[0x0].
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
        if (Actor_AdvanceMotionTracks(t, 1.0f) == 2) {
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
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Idles with motion 1 once, then picks the next idle step (Enemy_PickNextIdleStep). Once it has a target, or its
   countdown unk12 runs, it goes after it (Enemy_GoAfterTarget): at once for the countdown, after a short wait for the
   target. Runs from table D_0074EC50[0x1].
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
        if (Actor_AdvanceMotionTracks(t, 1.0f) == 2) {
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
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Idles with motion 6 for a random number of loops, then picks the next idle step (Enemy_PickNextIdleStep). Once it
   has a target, or its countdown unk12 runs, it goes after it (Enemy_GoAfterTarget): at once for the countdown, after
   a short wait for the target. Runs from table D_0074EC50[0x6].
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
        if (Actor_AdvanceMotionTracks(t, 1.0f) == 2) {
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
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Slides the actor up to a height limit while its rotation eases back, then moves to action 5, step 3. Runs from table
   D_0074EC50[0xa].
   Name: worked out from what it does.
   Code note (match): the height test is a bare sum tested against zero; that gives the original's compare order.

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
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    }
}

/* Plays motion 0x15 on the actor and restarts it when told to.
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
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        break;
    case 5:
        t->act[2] = 1;
        Enemy_SetMotion(t, 0x15, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
        break;
    }
}

/* Keeps the actor hidden until its record is active, then shows it, starts motion 7 and turns it each frame. Runs from
   table D_0074ECD0[0x0], D_0074ECD0[0x1].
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
        Actor_AdvanceMotionTracks(t, 1.0f); /* move the animation on by one frame */
        t->rot[1] += (s16)((s8)t->params[5] << 8);
        break;
    }
}

/* Saves the actor's action and picks the next step of action 1: one of the other two in its D_0074ECE0 row (by
   unkB9F), or 9 when the step was 7 or more. Called by Crow_IdleLookout, Crow_IdleLookout3, Crow_IdleLookout4,
   Enemy_GoAfterTarget, Enemy_IdleLookout and others.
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

/* Reads the enemy's step when it has a target and is in action 1; nothing uses it. Called by Enemy_InitStepTimer.
   Name: worked out from what it does.
   Code note (match): a switch on the piece whose one case returns; only the read of the piece is left in the
   original.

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

/* The same timer set-up for the other actor kind. Called by Enemy_EnterActionStep, Enemy_GoAfterTarget,
   Enemy_PickNextIdleStep, func_006F6F10.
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

/* Puts the actor in action 3 and picks its step from the given kind and whether it has a flag set.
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

/* Sets the actor's mode to 2 and its first state byte to 1. Called by func_00703560.

   Games: File 2 only.
   Versions: Japanese. */
void func_007036D0(void *arg0) {
    *(s8 *)((u8 *)arg0 + 0xFEB) = 2;
    *(s8 *)((u8 *)arg0 + 1) = 1;
}

/* Runs the NPC's command sequence while it lives; when it is hurt or dead, sets its state and sends the change. Called
   by func_00703560.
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

/* Sets flag 0x4000 on the actor and clears bit 0 of its control value, then runs the next step when the actor is idle.
   Called by func_007037C0.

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

/* Starts motion 0 and counts down the actor's wait, then runs its next step. Runs from table D_007507F0[0x2].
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
