/* BOTH GAMES | include > player_movement.h */
#ifndef PLAYER_MOVEMENT_H
#define PLAYER_MOVEMENT_H

#include "common.h"
#include "object.h"
#include "thing.h"
#include "walk_step_sets.h"
#include "ctrl_bits.h"

/* Player movement: the checks a character makes each frame to start its next action, and the per-step chains that run
   them (src/game/player/movement).

   An action is four bytes, act[0] to act[3]: the action (1 moving about, 2 aiming, ...), its step (what it is doing
   now), sub-step 1 (act[2]) and sub-step 2 (act[3]). Every check that starts something sets all four and then calls
   Char_SaveStart, which is why the macros below exist: about 120 places used to repeat the five lines. */

/* Starts action `kind` at step `step`, with both sub-steps 0. */
#define Char_StartAction(o, kind, step) \
    do {                                \
        (o)->act[0] = (kind);           \
        (o)->act[1] = (step);           \
        (o)->act[2] = 0;                \
        (o)->act[3] = 0;                \
        Char_SaveStart(o);              \
    } while (0)

/* Starts action `kind` at step `step` with sub-step 1 set. */
#define Char_StartActionSub(o, kind, step, sub) \
    do {                                        \
        (o)->act[0] = (kind);                   \
        (o)->act[1] = (step);                   \
        (o)->act[2] = (sub);                    \
        (o)->act[3] = 0;                        \
        Char_SaveStart(o);                      \
    } while (0)

/* Per weapon (0x44 bytes): what it allows, and how it sits in the hand. Only the members the movement checks read
   are named; the types job may fold this into the shared weapon type. */
typedef struct {
    u32 flags;          /* 0x00: 1 aiming, 4 its run */
    u8 unk4;
    u8 hold;            /* 0x05: how it is held (0xC: two-handed, its own way in motion 0x80) */
    u8 unk6[0xA];
    f32 ofs[2][3];      /* 0x10: in the hand (own, shared motions) */
    u16 rot[2][4];      /* 0x28: its turn in the hand (0x10000 a turn) */
    u8 unk38[0xC];
} WeaponInfo;
extern WeaponInfo gWeapons[];
extern u16 D_006DD9B0[][2];     /* per zone action: its step (alone, and from 0x61D9A0's b) */

/* Defined in other parts of the game. */

void Char_SendUpdate(DrawObjFull *o, u8 kind);
s32 is_locally_controlled_actor(DrawObjFull *o);
s32 is_session_submode_1_or_2(void);
void Char_StartMotion(DrawObjFull *o, s16 id, f32 a, f32 b);
/* match: the function takes the angle as u16; its callers here were built against this declaration. */
f32 Angle_Cos16(s16 a);
s32 Char_PickAimTarget(DrawObjFull *o);
s32 Char_CanLoadWeapon(DrawObjFull *o, s32 item);
s32 prepare_contact_alignment(DrawObjFull *o, s32 angle, f32 dist);
s32 Grid_ExitHalfHeight(Actor *o);
void Char_SetStopStatus(DrawObjFull *o);
void Npc_TakePartnerThroughDoor(DrawObjFull *o);
void clear_answer_and_send_item_message(DrawObjFull *o, u8 kind, u8 item);
s32 Player_SetHealthClass(DrawObjFull *o);
DrawObjFull * Char_GetLinked(DrawObjFull *o);
u16 Char_GetNetId(DrawObjFull *o);
void Actor_SetTrackRestartMarks(DrawObjFull *o);
s32 Char_PickPlayerToHelp(DrawObjFull *o);
void Char_StartJointAction(DrawObjFull *o, s32 a);
void TimedText_ShowMode2For60(s32 n);
s32 Grid_EntryHalfHeight(u8 thing, Actor *o);
s32 Char_ProbeAhead(DrawObjFull *o, s32 mask, s32 b, f32 dist);
void Char_TouchZones(DrawObjFull *o, u8 what, s32 kind);
s32 Char_StepAlwaysOne();
s32 transition_substates_0f_10_34_from_selector_gates_candidate(DrawObjFull *o);
void Char_RunAction(DrawObjFull *o);
void ItemSlot_PutAway(u8 i);
void Item_RemoveFromRoomForActor(DrawObjFull *o, s32, u8 item);

/* Defined in src/game/player/movement. Where a File 1 and a File 2 version exist they carry the same name. */
s32 Char_CheckWalk(DrawObjFull *o, u8 set);
s32 Char_CheckRun(DrawObjFull *o, u8 set);
s32 Char_CheckNothingBeforeRun(DrawObjFull *o, s32 a);
s32 Char_CheckBackAway(DrawObjFull *o, u8 set);
s32 Char_CheckAim(DrawObjFull *o);
s32 Char_CheckQuickTurn(DrawObjFull *o);
s32 Char_CheckReload(DrawObjFull *o);
s32 Char_CheckConfirmWhileBusy(DrawObjFull *o);
s32 Char_CheckStickFlick(DrawObjFull *o);
s32 Char_CheckNothingAfterCondition(DrawObjFull *o);
s32 check_action_button_for_local_player(DrawObjFull *o);
s32 Char_CheckNothingAfterStickFlick(DrawObjFull *o);
s32 Char_CheckNothingAfterZonesA(DrawObjFull *o);
s32 Char_CheckNothingAfterZonesB(DrawObjFull *o);
s32 Char_CheckMarkRunAim(DrawObjFull *o);
s32 Char_CheckObstacle(DrawObjFull *o);
s32 Char_DoZoneAction(DrawObjFull *o, u8 b);
s32 Char_CheckZonesAndIdle(DrawObjFull *o);
s32 Char_CheckTurn(DrawObjFull *o, u8 set);
s32 Char_CheckStandActions(DrawObjFull *o);
s32 Char_CheckConditionChange(DrawObjFull *o);
s32 Char_HandleJointRequest(DrawObjFull *o);
s32 Char_ChooseActionTurningOnSpot(DrawObjFull *o);
s32 Char_ChooseActionWalking(DrawObjFull *o);
s32 Char_ChooseActionTurningWalking(DrawObjFull *o);
s32 Char_ChooseActionRunning(DrawObjFull *o);
s32 Char_ChooseActionTurningRunning(DrawObjFull *o);
s32 Char_CheckWalkTurn(DrawObjFull *o);
s32 Char_CheckResumeWalk(DrawObjFull *o);
s32 Char_CheckResumeRun(DrawObjFull *o);
s32 Char_CheckStopTurn(DrawObjFull *o);
s32 Char_CheckTurnPressed(DrawObjFull *o, u8 set);
s32 Char_CheckTurnReleased(DrawObjFull *o);
s32 Char_CheckZonesInStep16(DrawObjFull *o);
s32 Char_ChooseActionQuickTurning(DrawObjFull *o);
s32 Char_CheckActionButton(DrawObjFull *o);
s32 resume_turn_step_from_held_button(DrawObjFull *o, u8 dir);
s32 Char_ChooseActionBackingAway(DrawObjFull *o);
s32 Char_ChooseActionTurningBackingAway(DrawObjFull *o);
s32 Char_ChooseActionStep0C(DrawObjFull *o);
s32 Char_ChooseActionSteps0D0E(DrawObjFull *o);
s32 Char_CheckNothingInStep19(DrawObjFull *o);
s32 Char_CheckStep1AConfirm(DrawObjFull *o);
s32 Char_CheckStep1DConfirm(DrawObjFull *o);
s32 Char_CheckZonesInStep39(DrawObjFull *o);
s32 turn_actor_yaw_to_stick_heading(DrawObjFull *o);
s32 Char_CheckStep2CInterrupt(DrawObjFull *o);
s32 Char_ChooseActionStopping(DrawObjFull *o);
s32 Char_ChooseActionSteps0F1034(DrawObjFull *o);
s32 Char_CheckStepEndButton(DrawObjFull *o);
s32 Char_ChooseActionReadyTurningOnSpot(DrawObjFull *o);
s32 Char_ChooseActionReadyWalking(DrawObjFull *o);
s32 Char_ChooseActionReadyTurningWalking(DrawObjFull *o);
s32 Char_ChooseActionReadyRunning(DrawObjFull *o);
s32 Char_ChooseActionReadyTurningRunning(DrawObjFull *o);
s32 Char_ChooseActionReadyBackingAway(DrawObjFull *o);
s32 Char_ChooseActionReadyTurnBackAway(DrawObjFull *o);
s32 Char_CheckObstacleInStep3A(DrawObjFull *o);
void Char_ClearJointRequest(DrawObjFull *o, DrawObjFull *who);
s32 Char_TouchZonesAndAct(DrawObjFull *o);
s32 Char_ResumeBackAway(DrawObjFull *o);
s32 Char_ResumeStep0C(DrawObjFull *o);
s32 wait_for_item_action_confirmation(DrawObjFull *o);
s32 Char_CheckStep0CEnd(DrawObjFull *o);
s32 Char_WaitForServerAnswer(DrawObjFull *o);
s32 Char_CheckBackAwayRelease(DrawObjFull *o);
s32 Char_ChooseActionBackingAway_f2(DrawObjFull *o);
s32 Char_CheckZonesInStep16(DrawObjFull *o);
s32 Char_CheckZonesInStep39_f2(DrawObjFull *o);
s32 Char_ChooseActionReadyBackingAway_f2(DrawObjFull *o);
s32 Char_ChooseActionReadyTurnBackAway_f2(DrawObjFull *o);

#endif
