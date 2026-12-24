/* BOTH GAMES | include > char_action_steps.h */
#ifndef CHAR_ACTION_STEPS_H
#define CHAR_ACTION_STEPS_H

/* Character handlers selected by the action and step bytes. */
#include "object.h"
#ifdef VERSION_F2
#include "actor_d_step.h"
#include "actor_f2.h"
#include "actorm.h"
#include "enemy_placement.h"
#endif

typedef void (*CharStep)(DrawObjFull *o);

void Char_ActAppear(DrawObjFull *o);
void Char_RunKindStep(DrawObjFull *o);

#ifdef VERSION_F1

/* Actions. */
void actor_action_two_secondary_resource_animation_candidate(DrawObjFull *o);
void Char_RunActionThree(DrawObjFull *o);
void Actor_RunDeadAction(DrawObjFull *o);
void Actor_RunActionFive(DrawObjFull *o);
void Char_StepAction6(DrawObjFull *o);
void Noop_Void(void);
void actor_dispatch_noop(void);

/* Action 5, paired motions. */
void Char_StepPairedGrab3(DrawObjFull *o);
void Char_HeldByZombie(DrawObjFull *o);
void update_paired_response_wait62_active63_and_release4_sequence_candidate(DrawObjFull *o);
void Char_HeldByNeptune(DrawObjFull *o);
void Char_HeldAtBone(DrawObjFull *o);
void Char_StepPairedGrab6(DrawObjFull *o);
void Char_StepPairedGrab7(DrawObjFull *o);
void Char_StepPairedGrab8(DrawObjFull *o);
void Char_HeldByDog(DrawObjFull *o);
void Char_StepPairedGrab11(DrawObjFull *o);
void Char_StepPairedGrab12(DrawObjFull *o);
void Char_HeldByLeechman(DrawObjFull *o);
void Char_StepPairedGrab17(DrawObjFull *o);
void Char_StepPairedGrab19(DrawObjFull *o);
void Char_StepPairedGrab18(DrawObjFull *o);
void Char_BittenByPattern(DrawObjFull *o);
void Char_StepPairedGrab23(DrawObjFull *o);
void Char_StepPairedGrab21(DrawObjFull *o);
void Char_HeldInJaws(DrawObjFull *o);
void Char_HeldInLeapingJaws(DrawObjFull *o);
void Char_StepPairedGrab26(DrawObjFull *o);
#else

/* Actions. */
void actor_action_two_secondary_resource_animation_candidate(DrawObjFull *o);
void func_0059CC00(DrawObjFull *o);
void func_0059D250(DrawObjFull *o);
void Actor_RunActionFiveF2(ActorD *a);
void Char_StepAction6(DrawObjFull *o);
void func_00652CA0(void);
void func_00640860(void);

/* Action 1, character movement and scripted motions. */
void Char_StepStand(DrawObjFull *o);
void Char_StepTurn(DrawObjFull *o);
void Char_StepWalk(DrawObjFull *o);
void Char_StepRun(DrawObjFull *o);
void actor_action_one_states_09_0a_0b(DrawObjFull *o);
void Player_LiftEnterUp(ActorF2 *a);
void Player_LiftEnterDown(ActorF2 *a);
void hold_visual1e_secondary_descriptor(DrawObjFull *o);
void Char_WalkToSpotThenPlayThreeMotions(DrawObjFull *o);
void func_0060B880(DrawObjFull *o);
void func_0060BE10(DrawObjFull *o);
void Char_StepTurnRound(DrawObjFull *o);
void func_00641F50(DrawObjFull *o);
void Char_StepDoor(DrawObjFull *o);
void Player_UseDoor(DrawObjFull *o);
void Char_AlignAndHoldForPickUpConfirm(DrawObjFull *o);
void Player_DoorSlideOut(ActorF2 *a);
void func_006448A0(void);
void func_006448B0(DrawObjFull *o);
void actor_action_one_step1e_motion_three(DrawObjFull *o);
void actor_action_one_states21_22_motion(DrawObjFull *o);
void actor_action_one_state24_request_wait_and_motion_candidate(DrawObjFull *o);
void actor_action_one_step25_completion(DrawObjFull *o);
void Char_StepDoorMotion(DrawObjFull *o);
void func_0063F060(DrawObjFull *o);
void Player_DoorExit(ActorF2 *a);
void func_00646710(DrawObjFull *o);
void Player_LiftRecover(DrawObjFull *o);
void actor_action_one_state2e_motion_gate_and_bd0_handshake_candidate(DrawObjFull *o);
void Char_StepTakeInHand(DrawObjFull *o);
void Char_HideAtAction1Step30(DrawObjFull *o);
void actor_action_one_step31_motion2017(DrawObjFull *o);
void Char_StepDoorAlignF2(DrawObjFull *o);
void Player_LiftWait(ActorF2 *a);
void f2_func_006482D0(DrawObjFull *o);
void func_006487D0(DrawObjFull *o);
void func_00648D30(DrawObjFull *o);
void Char_StepReload(DrawObjFull *o);
void actor_action_one_step39_anchor(DrawObjFull *o);
void actor_action_one_state3a_contact_bounded_root_compensation_candidate(DrawObjFull *o);
void play_visual_42_then_return(ActorD *a);
void func_0060E6C0(DrawObjFull *o);
void Char_StepCombineItems(DrawObjFull *o);
void Char_WalkThroughDoorForActions42And65(DrawObjFull *o);
void actor_action_one_states43_66_offset_motion2021_recovery_candidate(DrawObjFull *o);
void Char_GoThroughDoor(DrawObjFull *o);
void Player_LiftArrive(ActorF2 *a);
void Char_PlayScriptedMotion(ActorF2 *a);
void actor_action_one_step4a_motion1010_hold(DrawObjFull *o);
void Player_TurnInPlace(DrawObjFull *o);
void func_0064BDD0(DrawObjFull *o);
void func_0064BF20(DrawObjFull *o);
void actor_action_one_states53_54_55(DrawObjFull *o);
void Player_DoorEnter(ActorF2 *a);
void Player_DoorEnterQuick(ActorF2 *a);
void Player_DropIntoWater(ActorF2 *a);
void actor_action_one_step59_motion101a(DrawObjFull *o);
void actor_action_one_step5a_halfturn(DrawObjFull *o);
void actor_action_one_state5f_anchor_motion_and_model_root_compensation_candidate(DrawObjFull *o);
void func_0060C370(DrawObjFull *o);
void Char_AlignWaitThenMoveF2(DrawObjFull *o);
void Char_PlayConditionMotion(ActorF2 *a);
void Char_GoToDoorAndTurnAround(DrawObjFull *o);
void actor_action_one_state67_align_wait_and_consume_root_distance_candidate(DrawObjFull *o);
void align_actor_then_play_descriptor2d3(DrawObjFull *o);
void func_00605590(DrawObjFull *o);
void func_00605820(ActorD *a);
void play_resource_release_descriptors2d7_26e(DrawObjFull *o);
void play_descriptor_2d6_with_task(DrawObjFull *o);
void snap_saved_target_and_loop_descriptor2d4(DrawObjFull *o);
void Char_GoToDoorAndStartModelF2(DrawObjFull *o);
void func_00606390(DrawObjFull *o);
void Char_SteerWhileTurningInPlace(ActorD *a);
void steer_states77_78_79(ActorD *a);
void steer_states7a_7b_7c(ActorD *a);
void play_descriptor_2dd_then_step_74(DrawObjFull *o);
void play_descriptor_2e1_then_return(DrawObjFull *o);
void Char_GoToSpotThenPlayMotionF2(DrawObjFull *o);
void play_descriptors39c_39e_clear_mask2(DrawObjFull *o);
void func_00607050(DrawObjFull *o);
void Char_EdgeSideways(DrawObjFull *o);
void func_0055DD90(DrawObjFull *o);
void Char_WalkToSpotThenPlayDoorEntry(DrawObjFull *o);
void Char_EndInteractionAndWaitF2(DrawObjFull *o);
void clear_interaction_flags_play_ab9_pair(DrawObjFull *o);
void loop_ab9_pair_descriptor_plus_three(DrawObjFull *o);
void play_ab9_pair_descriptor_plus_four(DrawObjFull *o);
void func_005FABC0(DrawObjFull *o);
void func_00607DE0(DrawObjFull *o);
void Char_EndInteractionAndHoldF2(DrawObjFull *o);
void play_visual33_exit_descriptors(DrawObjFull *o);
void func_00608D70(DrawObjFull *o);
void Char_ShoulderPartner(DrawObjFull *o);
void Char_StepReleasePair(DrawObjFull *o);
void func_006098B0(DrawObjFull *o);
void restore_pair_partner_class_then_play_descriptorbc_and_return_candidate(DrawObjFull *o);
void Char_HoldAtGrid(DrawObjFull *o);
void Char_PlayAtPushBoxF2(DrawObjFull *o);
void Char_PushBoxWithSoundF2(DrawObjFull *o);
void Char_SendPushRequestAndStandF2(DrawObjFull *o);
void func_0060ABC0(DrawObjFull *o);
void func_0060EAF0(DrawObjFull *o);
void Char_EndPushF2(DrawObjFull *o);
void play_visual36_descriptors125_126(DrawObjFull *o);
void play_visual37_descriptorf6(DrawObjFull *o);
void play_visual3f_motion2034_and_emit_sound(DrawObjFull *o);
void func_0060ED50(DrawObjFull *o);
void func_0060EF00(DrawObjFull *o);
void Char_SlideIntoSpotThenEndAction(DrawObjFull *o);
void f2_func_0055C520(DrawObjFull *o);
void play_hidden_flag_action30(DrawObjFull *o);
void func_0055C870(DrawObjFull *o);
void Char_AlignAction30ToGoal(ActorAlign *a);
void align_action30_offset_goal_wait_with_timeout_then_play_two_stage_exit_motion(DrawObjFull *o);
void delay_action3d_motion(DrawObjFull *o);
void func_0055D440(DrawObjFull *o);
void play_ba0_flagged_action30(DrawObjFull *o);
void f2_func_0055D6D0(DrawObjFull *o);
void func_0055D830(DrawObjFull *o);
void play_ba0_ba4_flagged_action30(DrawObjFull *o);
void func_0055DA90(DrawObjFull *o);
void play_paired_related_actor_motion(DrawObjFull *o);
void initialize_action3b_then_play(DrawObjFull *o);
void initialize_numeric_action27_contact(DrawObjFull *o);
void Char_AlignToSavedGoalF2(DrawObjFull *o);
void Char_StepSideRoll(DrawObjFull *o);
void play_d2_d3_recovery_motion(DrawObjFull *o);
void play_d4_d5_two_motions(DrawObjFull *o);
void f2_func_00558E50(DrawObjFull *o);
void Char_StepScriptedMotionD7(DrawObjFull *o);
void Char_StepScriptedMotionD8(DrawObjFull *o);
void Char_StepScriptedMotionD9(DrawObjFull *o);
void Char_WalkToSpotThenSlideWithMotion(DrawObjFull *o);
void Char_PlayShortMotionThenStandF2(DrawObjFull *o);
void Char_WalkToDoorSpotThenPlayMotionF2(DrawObjFull *o);
void play_descriptor2e3_turn_half_circle(DrawObjFull *o);
void func_0054E290(DrawObjFull *o);
void delay_resource_release(DrawObjFull *o);
void func_006DEF70(DrawObjFull *o);

/* Action 5, paired motions. */
void func_00617530(ActorD *a);
void Char_HeldByZombie(DrawObjFull *o);
void func_00618BA0(ActorD *a);
void Char_ReturnToStanding(DrawObjFull *t);
void Char_HeldAtBone(DrawObjFull *o);
void func_0061E030(ActorD *a);
void func_0061A2F0(ActorD *a);
void func_00619C50(ActorD *a);
void Char_HeldByDog(DrawObjFull *o);
void Char_HeldByLeechman(DrawObjFull *o);
void Char_HeldAndDragged(DrawObjFull *o);
void func_0061B760(ActorD *a);
void func_0061BC80(ActorD *a);
void func_0061F8B0(ActorD *a);
void func_0061C440(ActorD *a);
void Char_HeldInJaws(DrawObjFull *o);
void Char_HeldInLeapingJaws(DrawObjFull *o);
void Char_HeldAndTakenAway(DrawObjFull *o);
#endif

#endif
