/* FILE 2 ONLY | game > not sorted yet > enter_steps_and_enemy_frames_f2.c */
/* File 2's enter-step functions of the reaction and enemy tables (Reaction23_EnterStepDA, GammaHunter_EnterStep7,
   Dog_EnterStep8 and the like), the per-frame and step runners of some enemies, and small job and scenario tests. */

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

void func_005B1210(void *a, s32 b, s32 c, f32 d);
s32 func_0058EBD0(void);

/* Starts a motion on every track of the actor, blended over 10 frames, unless it is already playing; then it just
   moves the animation on.
   File 2 only. */
void Actor_PlayOrContinueMotion(DrawObjFull *o, s32 motion) {
    if (o->unk1F2 != motion) {
        start_motion_on_all_tracks_set_two(o, motion, 0.0f, 10.0f);
    } else {
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
    }
}

/* Finds where a character that moves from `ref` to `pos` ends up: at `pos`, unless objects are placed in the room
   and `ref` is 50 to 250 units above the floor mark; then a collision helper decides.
   File 2 only. */
void Pos_AdjustForFloorBand(f32 *pos, f32 *ref, f32 *out) {
    f32 dy;

    if (gRoomObjectsPlaced == 0) {
        *(Vec3 *)out = *(Vec3 *)pos;
    } else {
        dy = ref[1] - *(f32 *)0x397214;
        if (dy >= 50.0f && dy <= 250.0f) {
            func_0068C650(pos, ref, out);
        } else {
            *(Vec3 *)out = *(Vec3 *)pos;
        }
    }
}

/* Reaction 0x23: puts the character into step 0xDA of action 1, saves where it starts and sends its state to the
   other players.
   File 2 only. */
void Reaction23_EnterStepDA(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 0xDA;
    a->act[2] = 0;
    a->act[3] = 0;
    Char_SaveStart(a); /* remember where it stands as this begins */
    Char_SendUpdate(a, 3); /* (online) tell the other players' machines (update kind 3) */
}

/* Reaction 0x16: puts the character into step 0xDC of action 1, saves where it starts and sends its state to the
   other players.
   File 2 only. */
void Reaction16_EnterStepDC(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 0xDC;
    a->act[2] = 0;
    a->act[3] = 0;
    Char_SaveStart(a); /* remember where it stands as this begins */
    Char_SendUpdate(a, 3); /* (online) tell the other players' machines (update kind 3) */
}

/* Step 0xDF of action 1 never chooses a new action: it always returns 0.
   File 2 only. */
s32 Char_ChooseNoActionInStepDF(void) {
    return 0;
}

/* Ends an effect when its timer runs out or when it has been touched, and gives its pool record back.
   File 2 only. */
void func_00554250(ActorF2 *e) {
    if (e->touched != 0 || --e->timer0 <= 0) {
        e->contactFlags |= 1;
        Shot_HideAndFree(e);
    }
}

/* Puts the gamma hunter in step 7 of action 1.
   File 2 only. */
void GammaHunter_EnterStep7(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 7;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* Puts enemy type 16 in step 7 of action 1.
   File 2 only. */
void Enemy16_EnterStep7(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 7;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* Tells whether our player is held still: it has status 0x4000000 or func_0058EBD0 says so. The effect
   jobs use it to wait. The names are guesses.
   File 2 only. */
s32 Player_IsBusyOrFlagged(void) {
    DrawObjFull *player = &gPlayers[gGame.playerNo];

    if ((player->status & 0x04000000) || func_0058EBD0() != 0) {
        return 1;
    }
    return 0;
}

/* Tells whether the game byte for it is set or our player is frozen (status 0x8000000).
   File 2 only. */
s32 func_0058EBD0(void) {
    if (gGame.unk1E[0] != 0 || (gPlayers[gGame.playerNo].status & 0x08000000)) {
        return 1;
    }
    return 0;
}

/* Moves a counter of the enemy set of the enemy the zone touch records up (1) or down (0) by one, unless the
   counter is unused (0xFF) or a game byte is off.
   File 2 only. */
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

/* A job that, once, gives the character the place to stand and the heading of its entry in the table, and then
   sends the character's reaction for that entry.
   File 2 only. */
void Job_PlaceCharacterAtStandPoint(Job *j, DrawObjFull *who) {
    if ((s8)j->unk5 == 0) {
        j->unk5 = 1;
        *(Vec3 *)who->standPos = *(Vec3 *)D_007518E0[j->args[0]];
        who->standHeading = D_007518EC[j->args[0]][0];
        Actor_QueueReaction(who, D_00751960[j->args[0]][0]);
    }
}

/* Completes an interaction job. With a count, the character is sent to the stand place of entry args[0] / 2 when
   another player is busy (Job_IsOtherPlayerBusy), otherwise a real player sees text args[4]; the job then ends.
   Without a count it releases its claim slot and goes to step 4. Job_End's steps with File 2's table and text.
   File 2 only. */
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

/* A job test: returns 1 when args[0] has bit 0 set and another player is in action 1, step 0xC5 or 0xC8; otherwise
   0.
   File 2 only. */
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

/* Runs the extra step that some scenarios have: the actor event record in Desperate Times, and a helper in the
   three elimination scenarios.
   File 2 only. */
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

/* Starts the callback task that runs a scripted move with the given numbers, and keeps a game flag raised while
   that task exists.
   File 2 only. */
void func_00595390(s16 a, u8 b, f32 d, s16 c) {
    TaskArgs *task;

    *(u8 *)0x3B31F7 = 1;
    task = create_callback_task(NULL, func_005AAB90);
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
   File 2 only. */
void TentacleTip_StartBaseMotion(Thing *t) {
    if (t->act[0] == 4) {
        Enemy_StartMotionF2(t, 0xB, 50.0f, 0.0f);
    } else {
        Enemy_StartMotionF2(t, 0, 0.0f, 0.0f);
        Actor_SetTrackRestartMarks(t); /* mark every animation layer to start over */
    }
}

/* Picks the tentacle tip's target within 250 units and checks its contact; returns 1 when either finds something.
   File 2 only. */
u8 TentacleTip_PickTarget(Thing *t) {
    u8 a = Enemy_PickTarget(t, 0xFA);
    u8 b = TentacleTip_PickNearestPlayer(t);

    return a || b;
}

/* Puts the tentacle tip in step 7 of action 1.
   File 2 only. */
void TentacleTip_EnterStep7(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 7;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* Puts enemy type 32 in step 0x12 of action 1.
   File 2 only. */
void Enemy32_EnterStep12(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 0x12;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* Puts the dog (and type 65, which shares the slot) in step 8 of action 1.
   File 2 only. */
void Dog_EnterStep8(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 8;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* Puts enemy type 30 in step 8 of action 1.
   File 2 only. */
void Enemy30_EnterStep8(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 8;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* Starts the effect at bone 5 when the actor's animation passes the given frame.
   File 2 only. */
void Actor_StartBoneEffectOnFrame(s32 frame, ActorD *a, f32 speed) {
    if (Motion_PassesFrame(a, 0, (f32)frame, speed)) {
        Effect_Spawn41AtBone(&a->actor, 5, D_24925C);
    }
}

/* Puts the licker in step 0xF of action 1.
   File 2 only. */
void Licker_EnterStepF(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 0xF;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* Reaction 0x24: sets a command flag of the actor.
   File 2 only. */
void Reaction24_SetCommandFlag(ActorF2 *a) {
    a->unkBB8 |= 0x1000;
}

/* Reaction 0x28: sets the command flag of the actor and a second mark byte.
   File 2 only. */
void Reaction28_SetCommandFlagAndMark(ActorF2 *a) {
    a->unkBB8 |= 0x1000;
    ((ActorAltF2 *)a)->unkBE8 = 1;
}

/* Puts the giant spider in step 8 of action 1.
   File 2 only. */
void GiantSpider_EnterStep8(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 8;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* Runs one frame of this enemy: sets its flags, runs the handler for its action and sends the action it chose to
   the other players.
   File 2 only. */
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

/* The enemy's first action: it starts hidden with one health, and its timer runs out after one update.
   File 2 only. */
void Enemy_StartHiddenWithOneHealth(ActorF2 *a) {
    a->act[0] = 1;
    a->visible = 0; /* not drawn */
    a->hp = 1;
    a->timer0 = 1;
    a->hitShape = gSharedHitShapes[0];
}

/* Runs the handler for the enemy's current step.
   File 2 only. */
void Enemy_RunStepA(Thing *t) {
    (&jtbl_24A19C)[t->act[1]](t);
}

/* While this machine owns the room and the step is 0, counts down a wait. When it ends, it picks a target: with one
   found it starts action 2, otherwise it waits another 180 frames (scaled by the frame rate).
   File 2 only. */
void Enemy_WaitForTarget(ActorF2 *a) {
    if (Enemy_IsRoomOwnedHere() & 0xFF) {
        switch (a->act[2]) {
        case 0:
            if (--a->timer0 <= 0) {
                a->targetIndex = func_006B3580(a);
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

/* Runs the handler for the enemy's current step in its second table.
   File 2 only. */
void Enemy_RunStepB(Thing *t) {
    (&jtbl_24A1A0)[t->act[1]](t);
}

/* Raises flag 0x10 of the enemy's set in gEnemySetsDead (the sets' dead flags) and runs the handler for its current
   step.
   File 2 only. */
void Enemy_RunStepFlagged(Thing *t) {
    gEnemySets[t->set].dead |= 0x10;
    jtbl_24A3E4[t->act[1]](t);
}

/* Makes the enemy unhittable and runs the handler for its current step.
   File 2 only. */
void Enemy_RunStepUnhittable(Thing *t) {
    t->enemyFlags |= 0x209;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    jtbl_24A3E8[t->act[1]](t);
}

/* Remembers the enemy's action and step, then picks a new step of action 1: 2 once the event flag is up, 0 within
   70 units of a fixed point and 1 otherwise.
   File 2 only. */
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
   File 2 only. */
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
   original's registers.
   File 2 only. */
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

/* Clears the enemy's two timers and, in action 1, sets a random wait at step 0 or 90 frames at step 1.
   File 2 only. */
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

/* Runs one frame of this enemy: sets its movement and enemy flags and runs the handler for its action.
   File 2 only. */
void Enemy_RunFrameFlagged(Thing *t) {
    t->moveFlags = 1;
    t->enemyFlags = 0x209;
    jtbl_0074E9E0[t->act[0]](t);
}

/* A task that starts the effect listed in a table, picked by the task's own byte, and then ends.
   File 2 only. */
void Task_StartTableEffect(ActorF2 *a) {
    s32 off = a->unk4 * 0x10;

    func_005B1210(D_0074FEE0 + off, *(s16 *)(D_0074FEEC + off), 0x27, 2.0f);
    Task_Free(a);
}

/* Hides the enemy.
   File 2 only. */
void Enemy_Hide(ActorF2 *a) {
    a->visible = 0; /* not drawn */
}

/* Applies the pending deltas of a variant E actor: builds its matrix from its three angles (the turn-angle builder
   unless its first state byte is 2), moves the position by the local delta turned by the matrix plus the world
   delta, clears both deltas and writes the new position into the matrix.
   Both games; File 2 always turns by the three angles.
   File 2 only. */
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
