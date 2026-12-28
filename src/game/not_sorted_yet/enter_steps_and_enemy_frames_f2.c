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
#include "enter_steps_and_enemy_frames_f2_decls.h"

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

void Effect_SpawnWithFloorMark(f32 *pos, s32 turn, f32 size, s32 sound);
s32 func_0058EBD0(void);

/* Starts animation `motion` on every animation layer of the character (each layer plays its own animation on the same
   body), blended in over 10 frames, unless it is already the one playing (the id at 0x1F2); then it only moves the
   animation on by a frame. Wait steps run it every frame (Enemy_WaitLookingForTarget and others), so the enemy loops
   its waiting animation.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Actor_PlayOrContinueMotion(DrawObjFull *o, s32 motion) {
    if (o->unk1F2 != motion) { /* another animation is playing: start this one */
        start_motion_on_all_tracks_set_two(o, motion, 0.0f, 10.0f);
    } else {
        Actor_AdvanceMotionTracks(o, 1.0f); /* move the animation on by one frame */
    }
}

/* Answers in `out` where a character moving from `ref` to `pos` ends up. That is `pos`, unless the room's objects are
   placed and `ref` is 50 to 250 game units above a floor height the game keeps at 0x397214 (not named yet); then
   Grid_ClampToOccupant works the place out against the room's objects (what it does is not known yet).
   Char_SettleAfterMove runs it every frame a character moves, so the character does not end up inside an object.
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

/* Reaction 0x23 (Char_StartReaction runs it when that reaction is queued): puts the character into action 1, step
   0xDA, where it walks to a spot and slides into place with an animation (Char_WalkToSpotThenSlideWithMotion), saves
   where it starts and sends its new action and step to the other players' machines (online). File 2's copy of
   Char_StartStepDASynced.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Reaction23_EnterStepDA(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 0xDA;
    a->act[2] = 0;
    a->act[3] = 0;
    Char_SaveStart(a); /* remember where it stands as this begins */
    Char_SendUpdate(a, 3); /* (online) send its new action and step to the other players' machines */
}

/* Reaction 0x16 (Char_StartReaction runs it when that reaction is queued; jobs that place a character at a spot queue
   it): puts the character into action 1, step 0xDC, where it walks to its spot at a door and plays an animation
   there (Char_WalkToDoorSpotThenPlayMotionF2), saves where it starts and sends its new action and step to the other
   players' machines (online). File 2's copy of Char_StartStepDCSynced.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Reaction16_EnterStepDC(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 0xDC;
    a->act[2] = 0;
    a->act[3] = 0;
    Char_SaveStart(a); /* remember where it stands as this begins */
    Char_SendUpdate(a, 3); /* (online) send its new action and step to the other players' machines */
}

/* The control check of action 1, step 0xDF (the walk to a spot and long hold): each frame of a step, its control check
   reads the player's buttons and may start another action; this one never does (it answers 0), so the player cannot
   break off the hold. It is the step's row of File 2's control-check table (D_0071ED30).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Char_ChooseNoActionInStepDF(void) {
    return 0;
}

/* Each frame of a shot of one kind (Shot_Update runs it): when the shot has touched something, or its time runs out
   (timer0, frames, 30 a second), it marks its first contact bit (bit 1: the shot is spent) and gives the shot back
   (Shot_HideAndFree). Which weapon's shot this is is not known yet.
   Games: File 2 only.
   Versions: Japanese. */
void func_00554250(ActorF2 *e) {
    if (e->touched != 0 || --e->timer0 <= 0) {
        e->contactFlags |= 1;
        Shot_HideAndFree(e);
    }
}

/* Online, when another machine sends where a Gamma Hunter (enemy type 23) is: Enemy_StartSlideToSavedPose runs this
   from the slide-start table (gEnemySlideStarts: per enemy type, the function that starts its glide to the place the
   other machine sent). It puts the Gamma Hunter into action 1, step 7, its glide to the sent spot
   (GammaHunter_GlideToSavedSpot); the player sees it glide there.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void GammaHunter_EnterStep7(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 7;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* Online, when another machine sends where an enemy of type 16 (not named yet) is: Enemy_StartSlideToSavedPose runs
   this from the slide-start table (gEnemySlideStarts, row 16). It puts the enemy into action 1, step 7; that step's
   code is not in C yet (for the other enemies of this table it is their glide to the sent place).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy16_EnterStep7(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 7;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* Answers 1 while the game holds our player still: our player's status bit 0x4000000 is on, or func_0058EBD0 answers 1
   (what sets them is not known yet); else 0. The code-entry menus and the yes/no jobs ask it every frame and wait
   while it is 1, so their menu does not open over something else.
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

/* Answers 1 when the game holds the player: gGame's byte 0x1E is set, or our player's status bit 0x8000000 is on (what
   sets either is not known yet); else 0. File 2's pose jobs (PoseJob_Run, func_00714160), the job wait
   (Job_WaitIfPlayerBusy) and Player_IsBusyOrFlagged ask it; while it is 1 a pose job finishes its pose.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_0058EBD0(void) {
    if (gGame.unk1E[0] != 0 || (gPlayers[gGame.playerNo].status & 0x08000000)) {
        return 1;
    }
    return 0;
}

/* Moves one enemy set's hidden step (its byte 0x2A) up by one (`dir` 1) or down by one (0). The set is that of the
   enemy a game record (D_3896D0, its second word) points at. Nothing happens when the step is unused (0xFF) or when
   gGame's byte 0xC7 is 0. Nothing in either game's C code calls it, and what fills the record is not known yet.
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

/* Step 2 of an interaction job (D_007188F0, File 2's interaction-job steps): on its first frame it gives the character
   the spot to stand at and the heading of the job's entry (args[0]) from three tables (D_007518E0 the spots,
   D_007518EC the headings, D_00751960 the reactions), then queues that entry's reaction, which walks the character
   there and plays its move. The player sees their character step up to the spot.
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

/* Step 3 of an interaction job (D_007188F0), when it completes: File 2's copy of Job_End, with File 2's tables. When
   the job did not hold the character (byte 7 is 0) it first gives the character reaction 0 (moving about). With a
   count: when another player is caught (Job_IsOtherPlayerBusy), the character is sent to the stand spot of entry
   args[0] / 2 (reaction 0x15); otherwise a human player sees text line args[4] for 60 frames (2 seconds at 30 a
   second). Then the job's player flag (args[1]) is cleared and the job ends. Without a count, it lets go of its
   claim (Claim_RequestOrRelease), sets its wait to 0x12C (300 frames, 10 seconds), and goes to step 4 (wait for the
   claim).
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
        PlayerFlag_Put(r->args[1], 0, r->player); /* the job's player flag off */
        Job_Clear(r);
    } else {
        if ((s8)r->unk7[1] != 0) {
            Claim_RequestOrRelease(r->args[2], 0, 0);
            r->unk7[1] = 0;
            r->unkC = 0x12C; /* wait 300 frames (10 seconds) for the claim */
        }
        r->step = 4;
    }
}

/* Answers 1 when the job's entry number (args[0]) is odd and another active player is caught and struggling (action
   1, step 0xC5 or the harder catch 0xC8); else 0. func_00590010 asks it as an interaction job ends.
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

/* Runs the extra step that some scenarios add when a character reaches a spot: in Desperate Times it hands the
   character to the scenario's event record (route_matching_actor_event_record), and in the three Elimination
   scenarios it ends the character's job in slot 7 (Char_EndSlot7Job). The walk-to-spot steps run it when the
   character gets there.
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

/* File 2's Camera_AskForKind5View: starts the camera height-curve task (Task_ShakeCameraByKeys) with its four values
   (`b` which curve, `a` the wait in frames, `c` how long it runs in frames, `d` the scale), so the view bobs or
   shakes. It sets byte 0x27 of the room camera's special-view record (at 0x3B31F7, not named yet) to 1 first, and back
   to 0 when no task could be made. Animation-frame camera shakes and the scripted camera steps call it
   (Actor_ShakeCameraAtFrame, Actor_StepCameraSequence and others).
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

/* Starts the tentacle tip's base animation: row 0xB from frame 50 when it is down (action 4), otherwise row 0 from
   its start (which rows of its animation table those are on screen is not known yet). TentacleTip_Init calls it when
   a tentacle tip is made.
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
   player; answers 1 when either search found someone to go for, else 0.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
u8 TentacleTip_PickTarget(Thing *t) {
    u8 a = Enemy_PickTarget(t, 0xFA);
    u8 b = TentacleTip_PickNearestPlayer(t);

    return a || b;
}

/* Online, when another machine sends where a tentacle tip (enemy type 55) is: Enemy_StartSlideToSavedPose runs this
   from the slide-start table (gEnemySlideStarts, row 55). It puts the tentacle tip into action 1, step 7, its glide to
   the sent place (TentacleTip_GlideToSentPose).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void TentacleTip_EnterStep7(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 7;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* Online, when another machine sends where an enemy of type 32 (not named yet) is: Enemy_StartSlideToSavedPose runs
   this from the slide-start table (gEnemySlideStarts, row 32). It puts the enemy into action 1, step 0x12; that
   step's code is not in C yet.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy32_EnterStep12(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 0x12;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* Online, when another machine sends where a dog (enemy type 2, and type 65, which uses the same row's function) is:
   Enemy_StartSlideToSavedPose runs this from the slide-start table (gEnemySlideStarts). It puts the dog into action
   1, step 8, its glide to the sent place (Dog_GlideToSentPose).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Dog_EnterStep8(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 8;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* Online, when another machine sends where an enemy of type 30 (not named yet) is: Enemy_StartSlideToSavedPose runs
   this from the slide-start table (gEnemySlideStarts, row 30). It puts the enemy into action 1, step 8, its glide to
   the sent place (Enemy30_GlideToSentPoseF2).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy30_EnterStep8(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 8;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* When the enemy's animation passes frame `frame` this frame (at animation speed `speed`), starts effect 0x41 at
   bone 5 of its model, with the setting D_24925C (not named yet). The Gamma Hunter's animation events use it
   (GammaHunter_PlayMotionEvents); which effect 0x41 is on screen is not known yet.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Actor_StartBoneEffectOnFrame(s32 frame, ActorD *a, f32 speed) {
    if (Motion_PassesFrame(a, 0, (f32)frame, speed)) {
        Effect_Spawn41AtBone(&a->actor, 5, D_24925C);
    }
}

/* Online, when another machine sends where a licker (enemy type 0) is: Enemy_StartSlideToSavedPose runs this from the
   slide-start table (gEnemySlideStarts, row 0). It puts the licker into action 1, step 0xF, its glide to the sent
   point (Licker_GlideToSavedPointStep).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Licker_EnterStepF(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 0xF;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* Reaction 0x24 (Char_StartReaction runs it when that reaction is queued): turns on bit 0x1000 of the character's
   command marks (its word at 0xBB8; what this bit asks for is not known yet). The character's action does not
   change.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Reaction24_SetCommandFlag(ActorF2 *a) {
    a->unkBB8 |= 0x1000;
}

/* Reaction 0x28: as reaction 0x24 (command mark 0x1000 on), and it also sets the character's byte 0xBE8 to 1 (what it
   does is not known yet).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Reaction28_SetCommandFlagAndMark(ActorF2 *a) {
    a->unkBB8 |= 0x1000;
    ((ActorAltF2 *)a)->unkBE8 = 1;
}

/* Online, when another machine sends where a giant spider (enemy type 7) is: Enemy_StartSlideToSavedPose runs this
   from the slide-start table (gEnemySlideStarts, row 7). It puts the spider into action 1, step 8, where it slides
   back to the sent place (GiantSpider_SlideBackStep).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void GiantSpider_EnterStep8(ActorF2 *a) {
    a->act[0] = 1;
    a->act[1] = 8;
    a->act[2] = 0;
    a->act[3] = 0;
}

/* The every-frame update of enemy type 57 (not named yet; File 2's enemy update table gives it this function): it
   cannot be hit or aimed at and is not put on the floor; it runs its current action (D_0073E780: 0 start hidden, 1
   and 2 run a step) and, online, sends the event its action chose to the other players' machines.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_RunFrameByActionWithMessage(ActorF2 *a) {
    a->moveFlags = 0x17; /* this frame: walls do not stop it, it keeps its floor, nothing hits it, and bit 0x10 */
    a->unkC54 = 0; /* no event to send yet (its action may set one) */
    a->enemyFlags |= 0x201; /* mark 1: players' aim skips it; mark 0x200: partners' aim skips it too */
    a->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    a->enemyFlags |= 2; /* mark 2 on (what it does is not known yet) */
    a->noFloor = 1; /* it is not put on the floor */
    D_0073E780[a->act[0]](a);
    Enemy_SendChangedMessage(a, (s8)a->unkC54);
}

/* Action 0 of enemy type 57 (row 0 of its action table D_0073E780): moves it to action 1, hides it, gives it 1 health,
   sets its timer to 1 frame and gives it the first shared hit shape (the invisible outline that shots test). The
   player does not see it.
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

/* Action 1 of enemy type 57 (row 1 of D_0073E780), every frame: runs the function for its current step from its step
   table (jtbl_24A19C). What the steps do is not in C yet.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_RunStepA(Thing *t) {
    (&jtbl_24A19C)[t->act[1]](t);
}

/* An enemy's waiting step, every frame, only on the machine that runs the enemy and only in piece 0: counts its wait
   down (timer0, frames, 30 a second). When it runs out it looks for a target (Enemy_PickFarthestSeenPlayer): with one
   found the enemy starts action 2 and, online, tells the other players (event 0x37); with none it waits another 180
   sixtieths of a second (6 seconds; dividing by gFrameStep turns it into frames). Nothing in the C code names it, so
   which enemy uses it is not known yet.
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

/* Action 2 of enemy type 57 (row 2 of D_0073E780), every frame: runs the function for its current step from its step
   table (jtbl_24A1A0). What the steps do is not in C yet.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_RunStepB(Thing *t) {
    (&jtbl_24A1A0)[t->act[1]](t);
}

/* Every frame: marks the enemy's set with dead-mark 0x10 for this frame (Enemy_UpdateAll clears it before each
   enemy's update; what reads it is not known yet) and runs the function for its current step (jtbl_24A3E4). Nothing
   in the C code names it; its code sits just before enemy type 46's update (Enemy_RunFrameFlagged).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_RunStepFlagged(Thing *t) {
    gEnemySets[t->set].dead |= 0x10;
    jtbl_24A3E4[t->act[1]](t);
}

/* Every frame: turns on the enemy's marks 1, 8 and 0x200 (players and partners do not aim at it; mark 8 not known
   yet), makes it unhittable for good, and runs the function for its current step (jtbl_24A3E8). Nothing in the C code
   names it; its code sits just before enemy type 46's update (Enemy_RunFrameFlagged).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_RunStepUnhittable(Thing *t) {
    t->enemyFlags |= 0x209;
    t->noHitTimer = NO_HIT_FOREVER; /* nothing can hit it */
    jtbl_24A3E8[t->act[1]](t);
}

/* When an enemy comes back after a fall (Enemy_ReappearAction): remembers its old action and step, then picks a step
   of action 1: step 2 once event flag 0x55 is set (bank 6, bit 0x200000 of its third word; what the flag stands for
   is not known yet), step 0 within 70 game units of a fixed point (D_0074E948), else step 1. It resets the action's
   timers and, online, tells the other players (event 1).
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
    a->unkC54 = 1; /* (online) send event 1, its new action */
}

/* Saves the enemy's action and step, starts the given ones with their timers (Enemy_ResetTimersForAction) and,
   online, tells the other players (event 1). Enemy_FallToFloorAction uses it when an enemy lands.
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
    a->unkC54 = 1; /* (online) send event 1, its new action */
}

/* Reads the enemy's target and its piece number and does nothing with them. Enemy_ResetTimersForAction calls it.
   Code note: match: (kept this way to rebuild the original exactly) the original reads these two values here and
   uses neither; the game plays the same.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static void Enemy_ReadTargetForMatch(ActorF2 *a) {
    if (a->target != NULL) {
        switch (a->act[2]) { /* match: a switch with one case (see the code note) */
        case 0:
            return;
        }
    }
}

/* Clears the enemy's two timers; in action 1 it then sets a random wait (Enemy_RandomWaitFrames, in frames) at step 0,
   or 90 frames (3 seconds at 30 a second) at step 1. Enemy_SwitchAction and Enemy_ChooseStepNearPoint call it for
   the enemies that fall and reappear.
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

/* The every-frame update of enemy type 46 (not named yet; File 2's enemy update table gives it this function): it
   moves with move bit 1 only (walls do not stop it), its marks are set to 1, 8 and 0x200 (players and partners do not
   aim at it), and it runs the function for its current action (jtbl_0074E9E0).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_RunFrameFlagged(Thing *t) {
    t->moveFlags = 1;
    t->enemyFlags = 0x209;
    jtbl_0074E9E0[t->act[0]](t);
}

/* A scenario task (one row of File 2's scenario task table, scenario_callbacks_f2.c): starts the effect of row unk4
   (the task's byte 4) of the effect table D_0074FEE0 (16-byte rows: a place, then the effect's number) with
   Effect_SpawnWithFloorMark, passing 0x27 and 2.0 (what those two do is not known yet), then ends. Which effect the
   player sees is not known yet.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Task_StartTableEffect(ActorF2 *a) {
    s32 off = a->unk4 * 0x10;

    Effect_SpawnWithFloorMark((f32 *)(D_0074FEE0 + off), *(s16 *)(D_0074FEEC + off), 2.0f, 0x27);
    Task_Free(a);
}

/* Action 4 of enemy type 62 (not named yet; row 4 of its action table D_00750340): hides the enemy (not drawn) every
   frame it is in this action.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Enemy_Hide(ActorF2 *a) {
    a->visible = 0; /* not drawn */
}

/* Every frame for a crow or an enemy of type 62 (Crow_Update, Enemy_RunFrameSavingPlace): builds its turn from its
   three angles, moves it by its own push (turned the way it faces) plus its push in room directions, clears both
   pushes and stores the new place. The other branch below is File 1's form (Mtx_RotAngles in action 2,
   Actor_BuildRotationFromTurns otherwise); this file builds only for File 2, so only the first branch is used.
   Name: worked out from what it does (an early guess; the code moves the actor by its pushes).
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

/* What each frame does, by action (Enemy_RunFrameFlagged). */
void (*jtbl_0074E9E0[5])(Thing *t) = {
    (void (*)(Thing *t))Npc_InitActor, (void (*)(Thing *t))func_006F20D0, (void (*)(Thing *t))Enemy_PlayLoopingMotion,
    (void (*)(Thing *t))Enemy_PlayLoopingMotion, (void (*)(Thing *t))Actor_Hide,
};
