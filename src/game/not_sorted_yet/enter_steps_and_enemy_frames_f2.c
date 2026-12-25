/* FILE 2 ONLY | game > not sorted yet > enter_steps_and_enemy_frames_f2.c */
/* File 2's enter-step functions of the reaction and enemy tables (Reaction23_EnterStepDA, GammaHunter_EnterStep7,
   Dog_EnterStep8 and the like), the per-frame and step runners of some enemies, and small job and scenario tests.
   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "enums/scenario.h"
#include "object.h"
#include "enemy.h"
#include "game.h"
#include "thing.h"
#include "effect.h"
#include "gamedecl.h"
#include "job.h"
#include "actor_f2.h"
#include "actorm.h"
#include "item.h"
#include "options.h"
#include "talkcond.h"
#include "motionm.h"
#include "ver.h"
#include "sce.h"
#include "itemm.h"
#include "gamem.h"
#include "actord.h"
#include "ctrl.h"
#include "script.h"
#include "vu0.h"
#include "actor_motion_step.h"
#include "actor_step.h"
#include "crow.h"
#include "game_effects_pool_decls.h"
#include "caterpillar_init_f1.h"
#include "gamma_hunter.h"
#include "regis_licker.h"
#include "game_not_sorted_yet_f2_decls.h"
#include "trigger_zones_decls.h"

void start_motion_on_all_tracks_set_two(DrawObjFull *o, s32 motion, f32 start, f32 blend);

s8 Actor_AdvanceMotionTracks(DrawObjFull *o, f32 speed);

typedef struct {
    s32 unk0;
    Thing *unk4;
    s32 unk8[0x20];
} Unk3896D0;

extern Unk3896D0 D_3896D0;

/* The members of a callback task that func_00595390 fills in. */
typedef struct {
    u8 pad0[4];
    u8 unk4;            /* 0x04 */
    u8 pad5[0x10 - 5];
    s16 unk10;          /* 0x10 */
    s16 unk12;          /* 0x12 */
    u8 pad14[0x70 - 0x14];
    f32 unk70;          /* 0x70 */
} TaskArgs;

extern u8 gCharacterModelSlots[];

void Shot_HideAndFree(ActorF2 *e);
void Char_SaveStart(ActorF2 *a);
void Char_SendUpdate(ActorF2 *a, s32 kind);

void Actor_SetTrackRestartMarks(Thing *t);

s32 Enemy_PickTarget(Thing *t, s32 a);

s32 Motion_PassesFrame(ActorD *a, u8 layer, f32 frame, f32 speed);

extern void (*D_0073E780[])(ActorF2 *);
void Enemy_SendChangedMessage(ActorF2 *t, s32 a);
extern void (*jtbl_24A19C)(Thing *t);
extern void (*jtbl_24A1A0)(Thing *t);
extern void (*jtbl_24A3E4[2])(Thing *);
extern void (*jtbl_24A3E8[2])(Thing *t);
extern void (*jtbl_0074E9E0[])(Thing *t);

void Enemy_ResetTimersForAction(ActorF2 *a);

void Effect_SpawnWithFloorMark(f32 *pos, s32 turn, s32 sound, f32 size);
s32 func_0058EBD0(void);

/* Starts a motion on every track of the actor, blended over 10 frames, unless it is already playing; then it just moves
   the animation on. Each frame of a wait step (Enemy_WaitLookingForTarget, advance_track_and_extract_motion).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Actor_PlayOrContinueMotion(DrawObjFull *o, s32 motion) {
    if (o->unk1F2 != motion) {
        start_motion_on_all_tracks_set_two(o, motion, 0.0f, 10.0f);
    } else {
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
    }
}

/* Answers in out where a character moving from ref to pos ends up: pos, unless the room's objects are placed and ref is
   50 to 250 game units above the floor mark (the float at 0x397214); then Grid_ClampToOccupant decides against the
   objects. Every frame while a character moves (Char_SettleAfterMove, Char_TouchZones).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Pos_AdjustForFloorBand(f32 *pos, f32 *ref, f32 *out) {
    f32 dy;

    if (gRoomObjectsPlaced == 0) {
        *(Vec3 *)out = *(Vec3 *)pos;
    } else {
        dy = ref[1] - *(f32 *)0x397214;
        if (dy >= 50.0f && dy <= 250.0f) {
            Grid_ClampToOccupant(pos, ref, out);
        } else {
            *(Vec3 *)out = *(Vec3 *)pos;
        }
    }
}

/* Reaction 0x23: puts the character into step 0xDA of action 1, saves where it starts and sends its state to the other
   players. The game runs it from the reaction table.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Reaction23_EnterStepDA(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 0xDA;
    a->act[2] = 0;
    a->act[3] = 0;
    Char_SaveStart(a); /* remember where it stands as this begins */
    Char_SendUpdate(a, 3); /* (online) tell the other players' machines (update kind 3) */
}

/* Reaction 0x16: puts the character into step 0xDC of action 1, saves where it starts and sends its state to the other
   players. The game runs it from the reaction table.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Reaction16_EnterStepDC(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 0xDC;
    a->act[2] = 0;
    a->act[3] = 0;
    Char_SaveStart(a); /* remember where it stands as this begins */
    Char_SendUpdate(a, 3); /* (online) tell the other players' machines (update kind 3) */
}

/* The control check for step 0xDF of action 1: never starts another action (answers 0). The game runs it from an action
   table.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Char_ChooseNoActionInStepDF(void) {
    return 0;
}

/* Each frame of a shot (Shot_Update): when it touched something, or its time (timer0, frames, 30 a second) runs out,
   marks contact flag 1 and gives the shot back (Shot_HideAndFree).
   Games: File 2 only.
   Versions: Japanese. */
void func_00554250(ActorF2 *e) {
    if (e->touched != 0 || --e->timer0 <= 0) {
        e->contactFlags |= 1;
        Shot_HideAndFree(e);
    }
}

/* Puts the Gamma Hunter in action 1, step 7. The game runs it from gEnemySlideStarts (one entry per enemy type).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void GammaHunter_EnterStep7(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 7;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* Puts an enemy of type 16 in action 1, step 7. The game runs it from gEnemySlideStarts (one entry per enemy type).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy16_EnterStep7(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 7;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* Answers 1 while our player is held still: its status has bit 0x4000000 or func_0058EBD0 answers 1. The code-entry
   menus and the effect jobs use it to wait.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Player_IsBusyOrFlagged(void) {
    DrawObjFull *player = &gPlayers[gGame.playerNo];

    if ((player->status & 0x04000000) || func_0058EBD0() != 0) {
        return 1;
    }
    return 0;
}

/* Answers 1 when the game byte gGame.unk1E[0] is set or our player is frozen (status bit 0x8000000). File 2's pose jobs
   use it as their control lock.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_0058EBD0(void) {
    if (gGame.unk1E[0] != 0 || (gPlayers[gGame.playerNo].status & 0x08000000)) {
        return 1;
    }
    return 0;
}

/* Moves a counter of the enemy set of the enemy the zone touch records up (1) or down (0) by one, unless the counter is
   unused (0xFF) or a game byte is off. Nothing in our C calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void EnemySet_StepCounter(u8 dir) {
    Unk3896D0 *slots = &D_3896D0;
    u8 *counter;

    if (gGame.unkC7[0] != 0) {
        counter = &D_0071A05A[slots->unk4->set * 0x60];
        if (*counter != 0xFF) {
            switch (dir) {
            case 0:
                (*counter)--;
                break;
            case 1:
                (*counter)++;
                break;
            }
        }
    }
}

/* A job that, once, gives the character the place to stand and the heading of its entry in the table, and then sends
   the character's reaction for that entry. The table rows are D_007518E0 (place), D_007518EC (heading) and D_00751960
   (reaction). The game runs it from a job table.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Job_PlaceCharacterAtStandPoint(Job *j, DrawObjFull *who) {
    if ((s8)j->unk5 == 0) {
        j->unk5 = 1;
        *(Vec3 *)who->standPos = *(Vec3 *)D_007518E0[j->args[0]];
        who->standHeading = D_007518EC[j->args[0]][0];
        Actor_QueueReaction(who, D_00751960[j->args[0]][0]);
    }
}

/* Completes an interaction job. With a count, the character is sent to the stand place of entry args[0] / 2 when
   another player is busy (Job_IsOtherPlayerBusy), otherwise a real player sees text args[4]; the job then ends. Without
   a count it releases its claim slot and goes to step 4. Job_End's steps with File 2's table and text. Text args[4]
   shows for 2 seconds (60 frames).
   Games: File 2 only.
   Versions: Japanese. */
void func_00590010(Job *r, Thing *t) {
    DrawObjFull *o = (DrawObjFull *)t;

    if ((s8)r->unk7[0] == 0) {
        Actor_QueueReaction(o, 0);
    }
    if (r->count != 0) {
        if (Job_IsOtherPlayerBusy(r, o) == 1) {
            *(Vec3 *)o->standPos = *(Vec3 *)D_00751970[(u32)r->args[0] / 2];
            o->standHeading = D_0075197C[(u32)r->args[0] / 2][0];
            Actor_QueueReaction(o, 0x15);
        } else if (o->isNpc == 0) {
            TimedText_ShowMode0WithPriority((u16)r->args[4], 0x3C, 4);
        }
        PlayerFlag_Put(r->args[1], 0, r->player);
        Job_Clear(r);
    } else {
        if ((s8)r->unk7[1] != 0) {
            Claim_RequestOrRelease(r->args[2], 0, 0);
            r->unk7[1] = 0;
            r->unkC = 0x12C;
        }
        r->step = 4;
    }
}

/* A job test: returns 1 when args[0] has bit 0 set and another player is in action 1, step 0xC5 or 0xC8; otherwise 0.
   Job_PlaceCharacterAtStandPoint and func_00590010 ask it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Job_IsOtherPlayerBusy(Job *j, DrawObjFull *self) {
    DrawObjFull *p;

    if (j->args[0] & 1) {
        for (p = gPlayers; (u8 *)p < gCharacterModelSlots; p++) {
            if (p != self && p->active != 0 && p->act[0] == 1 && (p->act[1] == 0xC5 || p->act[1] == 0xC8)) {
                return 1;
            }
        }
    }
    return 0;
}

/* Runs the extra step that some scenarios have: the actor event record in Desperate Times, and a helper in the three
   elimination scenarios. The walk-to-spot steps run it when the character gets there.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Scenario_RunSpecialStep(void *a) {
    switch (gOptions.scenario) {
    case SCENARIO_DESPERATE_TIMES:
        route_matching_actor_event_record(a);
        break;
    case SCENARIO_ELIMINATION_3:
    case SCENARIO_ELIMINATION_1:
    case SCENARIO_ELIMINATION_2:
        Char_EndSlot7Job(a);
        break;
    }
}

/* Starts the task Task_ShakeCameraByKeys with the four numbers (a camera move: the animation-frame camera shakes and
   the scripted camera steps call it), and sets the byte at 0x3B31F7 while the task exists. File 2's form of
   Camera_AskForKind5View.
   Games: File 2 only.
   Versions: Japanese. */
void func_00595390(s16 a, u8 b, f32 d, s16 c, s32 mode) {
    TaskArgs *task;

    *(u8 *)0x3B31F7 = 1;
    task = create_callback_task(NULL, Task_ShakeCameraByKeys);
    if (task != NULL) {
        task->unk4 = b;
        task->unk10 = a;
        task->unk12 = c;
        task->unk70 = d;
    } else {
        *(u8 *)0x3B31F7 = 0;
    }
}

/* Starts the tentacle tip's base motion: motion 0xB from frame 50 when it is down (action 4), otherwise motion 0.
   TentacleTip_Init calls it when a tentacle tip is made.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
void TentacleTip_StartBaseMotion(Thing *t) {
    if (t->act[0] == 4) {
        Enemy_StartMotionF2(t, 0xB, 50.0f, 0.0f);
    } else {
        Enemy_StartMotionF2(t, 0, 0.0f, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    }
}

/* Each frame of the tentacle tip's moving steps: looks for a target within 250 game units (0xFA) and for the nearest
   player; answers 1 when either finds something.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
u8 TentacleTip_PickTarget(Thing *t) {
    u8 a = Enemy_PickTarget(t, 0xFA);
    u8 b = TentacleTip_PickNearestPlayer(t);

    return a || b;
}

/* Puts the tentacle tip in action 1, step 7. The game runs it from gEnemySlideStarts (one entry per enemy type).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void TentacleTip_EnterStep7(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 7;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* Puts an enemy of type 32 in action 1, step 0x12. The game runs it from gEnemySlideStarts (one entry per enemy type).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy32_EnterStep12(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 0x12;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* Puts the dog (and type 65, which shares the slot) in action 1, step 8. The game runs it from gEnemySlideStarts (one
   entry per enemy type).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Dog_EnterStep8(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 8;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* Puts an enemy of type 30 in action 1, step 8. The game runs it from gEnemySlideStarts (one entry per enemy type).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy30_EnterStep8(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 8;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* Starts effect 0x41 at bone 5 of the actor when its animation passes frame frame this step. The Gamma Hunter's motion
   events use it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Actor_StartBoneEffectOnFrame(s32 frame, ActorD *a, f32 speed) {
    if (Motion_PassesFrame(a, 0, (f32)frame, speed)) {
        Effect_Spawn41AtBone(&a->actor, 5, D_24925C);
    }
}

/* Puts the licker in action 1, step 0xF. The game runs it from gEnemySlideStarts (one entry per enemy type).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Licker_EnterStepF(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 0xF;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* Reaction 0x24: sets bit 0x1000 of the actor's command flags (unkBB8). The game runs it from the reaction table.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Reaction24_SetCommandFlag(ActorF2 *a) {
    a->unkBB8 |= 0x1000;
}

/* Reaction 0x28: sets bit 0x1000 of the command flags and the mark byte at 0xBE8. The game runs it from the reaction
   table.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Reaction28_SetCommandFlagAndMark(ActorF2 *a) {
    a->unkBB8 |= 0x1000;
    ((ActorAltF2 *)a)->unkBE8 = 1;
}

/* Puts the giant spider in action 1, step 8. The game runs it from gEnemySlideStarts (one entry per enemy type).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void GiantSpider_EnterStep8(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 8;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* Runs one frame of this enemy: sets its flags, runs the handler for its action and sends the action it chose to the
   other players. Every frame of this enemy; it is never hit or aimed at (aim skipped, no-hit forever), and it is not
   put on the floor. Nothing in our C names it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_RunFrameByActionWithMessage(ActorF2 *a) {
    a->moveFlags = 0x17;
    a->unkC54 = 0;
    a->enemyFlags |= 0x201; /* players' aim skips it (1); partners too (0x200) */
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->enemyFlags |= 2;
    a->noFloor = 1; /* it is not put on the floor */
    D_0073E780[a->act[0]](a);
    Enemy_SendChangedMessage(a, (s8)a->unkC54);
}

/* The enemy's first action: it starts hidden with one health, and its timer runs out after one update. The game runs it
   from an action table.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_StartHiddenWithOneHealth(ActorF2 *a) {
    a->act[0] = 1;
    a->visible = 0; /* not drawn */
    a->hp = 1;
    a->timer0 = 1;
    a->hitShape = gSharedHitShapes[0];
}

/* Each frame: runs the enemy's step from the table at jtbl_24A19C. The game runs it from an action table.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_RunStepA(Thing *t) {
    (&jtbl_24A19C)[t->act[1]](t);
}

/* While this console runs the room and the step is 0, counts down a wait (frames, 30 a second). When it ends it looks
   for a target (Enemy_PickFarthestSeenPlayer): one found starts action 2 (and tells the other players, message 0x37);
   otherwise it waits another 6 seconds (180 frames, divided by the frame step). Nothing in our C names it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_WaitForTarget(ActorF2 *a) {
    if (Enemy_IsRoomOwnedHere() & 0xFF) {
        switch (a->act[2]) {
        case 0:
            if (--a->timer0 <= 0) {
                a->targetIndex = Enemy_PickFarthestSeenPlayer(a);
                if (a->targetIndex != 0xFF) {
                    a->act[0] = 2;
                    a->act[1] = 0;
                    a->act[2] = 0;
                    a->act[3] = 0;
                    a->timer3 = 1;
                    a->unkC54 = 0x37;
                    return;
                }
                a->timer0 = 0xB4 / gFrameStep;
            }
            break;
        }
    }
}

/* Each frame: runs the enemy's step from the table at jtbl_24A1A0. The game runs it from an action table.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_RunStepB(Thing *t) {
    (&jtbl_24A1A0)[t->act[1]](t);
}

/* Each frame: sets dead flag 0x10 of the enemy's set and runs its step from jtbl_24A3E4. Nothing in our C names it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_RunStepFlagged(Thing *t) {
    gEnemySets[t->set].dead |= 0x10;
    jtbl_24A3E4[t->act[1]](t);
}

/* Each frame: makes the enemy unhittable (flags 0x209, no-hit forever) and runs its step from jtbl_24A3E8. Nothing in
   our C names it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_RunStepUnhittable(Thing *t) {
    t->enemyFlags |= 0x209;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    jtbl_24A3E8[t->act[1]](t);
}

/* When an enemy comes back after a fall (Enemy_ReappearAction): remembers its action and step, then picks a step of
   action 1: 2 once event flag bank 6 bit 0x200000 is set, 0 within 70 game units of the point D_0074E948, 1 otherwise.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_ChooseStepNearPoint(ActorF2 *a) {
    a->unkBFC = a->act[0];
    a->unkBFD = a->act[1];
    if (gWorldState.flagBanks[6][2] & 0x200000) {
        a->act[1] = 2;
    } else if (Enemy_IsPointWithinRange(D_0074E948, a->pos, 70.0f) != 0) {
        a->act[1] = 0;
    } else {
        a->act[1] = 1;
    }
    a->act[0] = 1;
    a->act[2] = 0;
    a->act[3] = 0;
    Enemy_ResetTimersForAction(a);
    a->unkC54 = 1;
}

/* Saves the enemy's action and step, starts the given ones with their timers and tells the other players.
   Enemy_FallToFloorAction uses it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_SwitchAction(ActorF2 *a, u8 act, u8 step) {
    a->unkBFC = a->act[0];
    a->unkBFD = a->act[1];
    a->act[0] = act;
    a->act[1] = step;
    a->act[2] = 0;
    a->act[3] = 0;
    Enemy_ResetTimersForAction(a);
    a->unkC54 = 1;
}

/* Reads the enemy's target and a byte and does nothing else. The read stays only so that the compiler keeps the
   original's registers. Enemy_ResetTimersForAction calls it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static void Enemy_ReadTargetForMatch(ActorF2 *a) {
    if (a->target != NULL) {
        /* Written this way so it rebuilds the original exactly; the game plays the same. match: a switch on the step
           whose one case returns: only the step's load is left */
        switch (a->act[2]) {
        case 0:
            return;
        }
    }
}

/* Clears the enemy's two timers; in action 1 it then sets a random wait (Enemy_RandomWaitFrames) at step 0, or 3
   seconds (90 frames) at step 1.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_ResetTimersForAction(ActorF2 *a) {
    a->timer1 = 0;
    a->timer0 = 0;
    switch (a->act[0]) {
    case 1:
        switch (a->act[1]) {
        case 0:
            a->timer1 = Enemy_RandomWaitFrames(1, a->act[0]);
            break;
        case 1:
            a->timer1 = 0x5A;
            break;
        }
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        break;
    }
    Enemy_ReadTargetForMatch(a);
}

/* Every frame of this enemy: moves with flag 1 only, cannot be hit or aimed at (0x209), and runs its action from
   jtbl_0074E9E0. Nothing in our C names it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_RunFrameFlagged(Thing *t) {
    t->moveFlags = 1;
    t->enemyFlags = 0x209;
    jtbl_0074E9E0[t->act[0]](t);
}

/* A scenario task (scenario_callbacks_f2.c): starts the effect of row unk4 of the table D_0074FEE0 (16-byte rows), with
   its own number, 0x27 and 2.0, then ends.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Task_StartTableEffect(ActorF2 *a) {
    s32 off = a->unk4 * 0x10;

    Effect_SpawnWithFloorMark((f32 *)(D_0074FEE0 + off), *(s16 *)(D_0074FEEC + off), 0x27, 2.0f);
    Task_Free(a);
}

/* Hides the enemy (not drawn). The game runs it from an action table.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_Hide(ActorF2 *a) {
    a->visible = 0; /* not drawn */
}

/* Every frame for a crow or a falling enemy (Crow_Update, Enemy_RunFrameSavingPlace): builds its matrix from its three
   angles, moves it by its local push (turned by the matrix) plus its world push, clears both pushes and writes the new
   place into the matrix. The #else part is File 1's form (Mtx_RotAngles in action 2, Actor_BuildRotationFromTurns
   otherwise); this file builds only for File 2.
   Games: File 2 only.
   Versions: Japanese. */
void apply_variant_e_deltas(DrawObjFull *o) {
    f32 moved[3];
    Mat44 *m = (Mat44 *)o->unk50;

    flmatInit(m->m[0]);
#ifdef VERSION_F2   /* File 2 always turns by the three angles */
    flmatRotZXY33(m->m[0], flConvertStoR((u16)o->unk90), flConvertStoR((u16)o->rot[1]), flConvertStoR((u16)o->unk94));
#else
    if (o->act[0] == 2) {
        Mtx_RotAngles(o->unk90, o->rot[1], o->unk94, m);
    } else {
        Actor_BuildRotationFromTurns(o->unk90, o->rot[1], o->unk94, m);
    }
#endif
    flvecApplyMat33(moved, o->pushLocal, m->m[0]);
    o->pos[0] += moved[0] + o->pushWorld[0];
    o->pos[1] += moved[1] + o->pushWorld[1];
    o->pos[2] += moved[2] + o->pushWorld[2];
    o->pushLocal[0] = o->pushLocal[1] = o->pushLocal[2] = 0;
    o->pushWorld[0] = o->pushWorld[1] = o->pushWorld[2] = 0.0f;
    m->m[3][0] = o->pos[0];
    m->m[3][1] = o->pos[1];
    m->m[3][2] = o->pos[2];
}
