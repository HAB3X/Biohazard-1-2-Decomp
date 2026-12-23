/* FILE 2 ONLY | menus > in game > game_ptr_tables_f2.c */
/* GAME.BIN: initialized non-enemy dispatch, script opcode, and data pointer tables. */
#include "common.h"
#include "src/menus/in_game/game_ptr_tables_f2.h"
#include "enums/script_op.h"

void (*D_00715BA0[4])() = {
    Eff_StepSpinShrinkFade, Effect_UpdateSpinParticle, Effect_FreePartsAndSlotBF2, NULL,
};

void (*D_00715C60[4])() = {
    func_00548800, Enemy_WaitLookingForTarget, func_00548B10, NULL,
};

void (*D_007173F0[4])() = {
    func_00550EC0, Enemy_StepOrDieByHealth, Enemy_TickWaitAsRoomOwner,
            Enemy_RaiseEventFlagWhenTimeUp,
};

void (*D_006D5680[4])() = {
    init_model_bound_effect, Effect_UpdateModelWork,
    JointEffect_UpdateParts,
    release_room_gated_effect_resources,
};

void (*D_00717830[16])() = {
    set_room_offset_from_camera, func_00559740, func_005598F0, func_00559A70, f2_func_00559BF0,
    f2_func_00559DB0, func_00559F30, func_0055A110, func_0055A470, func_0055AA30,
    func_0055AD20, func_0055AF60, func_0055B000, NULL, NULL, NULL,
};

void (*D_00717900[8])() = {
    func_0055B2F0, func_0055B390, func_0055B680, func_0055B390, EnemySet_HideAndMarkDead,
    NULL, NULL, NULL,
};

u32 D_007179C0[8] = {
    0x00000010U, 0x03100310U, 0x0055FC60U, (u32)func_0055FCE0, (u32)func_0055FD20, 0x00000000U, 0x00000000U,
    0x00000000U,
};

u32 D_00717C20[20] = {
    (u32)func_00561A30, (u32)func_00561C30, (u32)func_00561D50, (u32)func_00561E90, (u32)func_005620F0,
    0x00000000U, 0x00561EE0U, (u32)Enemy_StepHitReact1, (u32)func_00562040, 0x00000000U, 0x00562110U,
    (u32)func_00562250, (u32)func_005622F0, 0x00000000U, 0x0EA61770U, 0xE8900006U, 0x0006F15AU, 0x00000000U,
    0x00000000U, 0x00000000U,
};

void (*D_006D5C30[4])() = {
    func_00567520, func_006900C0, func_00567520, func_00567520,
};

u32 D_006D61E0[4] = {
    (u32)D_00718210, (u32)D_00755AF0, (u32)D_00718250, (u32)D_00718290,
};

void (*D_007186C0[8])() = {
    func_0058B7E0, func_0058B9D0, func_0058C570, func_0058CFA0, func_0058D130,
    NULL, NULL, NULL,
};

void (*D_007186E0[8])() = {
    func_0058BA50, func_0058BB30, func_0058BCD0, func_0058BD70, func_0058BF60,
    Enemy_StepSubmerge, func_0058C310, func_0058C3C0,
};

u32 D_00718700[6] = {
    0x0058C590U, (u32)func_0058C710, (u32)func_0058C850, (u32)func_0058C9F0, (u32)func_0058CCC0,
    0x00000000U,
};

void (*D_006D66F0[44])() = {
    NULL, NULL, NULL, NULL, NULL, NULL,
    RoomJob_RunByKind, NULL, NULL, NULL, Job_DispatchB,
    NULL, NULL, NULL, NULL, ScenarioTask_RunTypeHandlerA, NULL, NULL,
    NULL, NULL, Job_DispatchC, Job_DispatchA, Job_DispatchA,
    Job_DispatchA, NULL, NULL, Job_RunHandler, ScenarioTask_RunTypeHandlerB, NULL,
    ScenarioTask_RunTypeHandlerB, ScenarioTask_RunTypeHandlerB, NULL, NULL, NULL,
            NULL, NULL,
    NULL, NULL, NULL, NULL, dispatch_guest_callback_category, NULL,
    NULL, NULL,
};

void (*D_006D67A0[4])() = {
    Job_EndAtOnceA, Job_EndAtOnceB, Job_ClearViaTableEntryF2, func_0058E240,
};

void (*D_00718810[4])() = {
    func_0058E6A0, Job_StepPromptWait,
            admit_flag68_timer_callback, func_0058F690,
};

void (*D_00718820[4])() = {
    Item_RunTextTask, func_0058FA30, func_0058FD90, func_00590440,
};

void (*D_006D67D0[12])() = {
    Job_EndAtOnceC, Job_EndAtOnceC, Job_EndAtOnceC, Job_EndAtOnceC, Job_EndAtOnceC,
    Job_SetPlayerFlag, Job_EndAtOnceC, Job_EndAtOnceC, Job_EndAtOnceC,
    Job_EndAtOnceC, func_0058FD90, Job_EndAtOnceC,
};

void (*D_007188F0[8])() = {
    InteractionJob_BeginAtStep1, InteractionJob_ClaimItemSlot, Job_PlaceCharacterAtStandPoint,
     func_00590010,
    InteractionJob_WaitForClaim, InteractionJob_ResumeOrCancel, NULL, NULL,
};

u32 D_00718980[4] = {
    (u32)D_00718910, (u32)D_00718910, (u32)D_00718910, (u32)D_00718910,
};

u32 D_00718A40[4] = {
    (u32)D_007189D0, (u32)D_007189D0, (u32)D_007189D0, (u32)D_007189D0,
};

u32 f2_D_00718B00[4] = {
    (u32)D_00718A90, (u32)D_00718A90, (u32)D_00718A90, (u32)D_00718A90,
};

u32 D_00718BC0[4] = {
    (u32)D_00718B50, (u32)D_00718B50, (u32)D_00718B50, (u32)D_00718B50,
};

u32 D_00718C80[4] = {
    (u32)D_00718C10, (u32)D_00718C10, (u32)D_00718C10, (u32)D_00718C10,
};

u32 D_00718D40[4] = {
    (u32)D_00718CD0, (u32)D_00718CD0, (u32)D_00718CD0, (u32)D_00718CD0,
};

void (*D_006D6D00[16])() = {
    func_005979B0, func_00598990, func_00599220,
    Zone_SetFlagOnEntry,
    collision_proxy_consume_query_or_destroy_inventory_content_and_publish_flag_candidate,
    func_0059A800, Zone_StartReactionOnTouch,
    func_0059B180, Zone_SetRoomBitOnEntry,
    Zone_PlayCenterSound, CollisionProxy_DoNothingForType10,
    Zone_SetOrClearRoomBit, CollisionProxy_ClearTouch,
    Zone_StepShutterHitF2, NULL, NULL,
};

void (*D_006D6D40[8])() = {
    func_00567390, Count_PushContact,
    Zone_MarkTouchingCharacter, Char_TurnToGridExitSide, DoorZone_TouchPrompt,
    Zone_MarkUsedAndFlagPlayer, CollisionProxy_StartJobOnTouch,
    NULL,
};

u32 D_007190A0[8] = {
    0x00000090U, 0x000A000AU, 0x00000090U, 0x00090009U, 0x00000090U, 0x003C003CU, 0x00000090U, 0x003B003BU,
};

u32 D_00719FB0[4] = {
    (u32)D_00719F30, (u32)D_00719F70, (u32)D_00719F30, (u32)D_00719F30,
};

u32 f2_D_0071A060[4] = {
    (u32)D_00719FC0, (u32)f2_D_0071A010, (u32)D_00719FC0, (u32)D_00719FC0,
};

u32 D_0071A090[4] = {
    (u32)D_0071A070, (u32)D_0071A080, (u32)D_0071A070, (u32)D_0071A070,
};

u32 D_0071A1E0[8] = {
    0x005B8520U, (u32)Crow_HurtAndTakeOffStepF2, (u32)Crow_HurtAndTakeOffStepF2, (u32)Crow_RecoilAndFlyOff,
                  (u32)Crow_DiveAndLand,
    (u32)Crow_DiveAndLand, (u32)func_005B8B20, (u32)func_005B8C80,
};

u32 D_0071A200[4] = {
    0x005B9310U, 0x005B9310U, (u32)Crow_WaitReleaseTakeOff, (u32)Crow_HideStepF2,
};

u32 D_0071A340[4] = {
    0x00000000U, 0x00000000U, 0x41700000U, 0x00000000U,
};

u32 D_0071A790[24] = {
    0x00000000U, 0x00000000U, 0x42100000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x41A00000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x41900000U, 0x00000000U,
    0x00000000U, 0x40400000U, 0x00000000U, 0x00000000U, 0xC0E00000U, 0x00000000U, 0x00000000U, 0x40800000U,
};

u32 D_0071A980[8] = {
    0x00000000U, 0x41200000U, 0xC1A00000U, 0x42480000U, 0x00000008U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_0071ABB0[12] = {
    (u32)D_0071AA90, (u32)D_0071AAB0, (u32)D_0071AAD0, (u32)D_0071AAF0, (u32)D_0071AB10, (u32)D_0071AB30,
    (u32)D_0071AB50, (u32)D_0071AB70, (u32)D_0071AB90, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006D8B30[8] = {
    (u32)func_005C6CD0,
    (u32)Char_StartItemStep2F,
    (u32)func_005C6DD0, (u32)func_005C7120, (u32)func_005C79B0, (u32)ItemAction_ShowText,
    (u32)sequence_selected_resource_disassociation_request_reply_and_action_two_five_candidate,
    (u32)func_005C8220,
};

void (*D_0071C3E0[8])() = {
    func_005D4860, func_005D4E30, func_005D6D30, func_005D79A0, func_005D7BF0,
    Boss_UpdateTable1, NULL, NULL,
};

void (*D_0071C400[20])() = {
    Enemy_StepIdle, Enemy_StepFollowRoute, Enemy_StartMotion1, Enemy_WaitThenFinish, func_005D5340,
    func_005D5510, func_005D5590, Enemy_StepTurnToFace, Enemy_StartMotionC, func_005D5920,
    func_005D5DC0, f2_func_005D6060, func_005D6240, func_005D6320, func_005D6450,
    func_005D6720, func_005D67B0, func_005D6840, func_005D6BB0, NULL,
};

void (*D_0071C450[8])() = {
    func_005D6DD0, func_005D6F60, func_005D7060, func_005D7170, Actor_RunDash,
    func_005D7540, Actor_RunStrike, func_005D7900,
};

void (*D_0071C470[8])() = {
    hold_actor_hidden_until_scene_ready, func_005D7F70, func_005D80E0, func_005D8370,
    func_005D8620, func_005D89C0, func_005D8BC0, NULL,
};

u32 D_0071C490[4] = {
    0x4627F800U, 0x00000000U, 0x45548000U, 0x00000000U,
};

u32 D_0071C4B0[48] = {
    0x44638000U, 0x00000000U, 0x44C94000U, 0x4591A000U, 0x00000000U, 0x44D20000U, 0x00000000U, 0x41A00000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x42C80000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00320000U, 0xFFFFFF01U, 0x00000000U, 0x42700000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x42700000U, 0x00000000U, 0x42480000U, 0x00000001U, 0x00000000U, 0x00000000U, 0x00000000U,
    0xBF800000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x42700000U, 0x00000000U, 0x42480000U,
};

u32 D_006DC3C0[4] = {
    0x00000010U, 0x00F600F6U, 0x00000010U, 0x00F400F4U,
};

u32 D_006DC420[4] = {
    0x00000020U, 0x012C012CU, 0x00000020U, 0x012D012DU,
};

u32 D_0071E390[16] = {
    0x00640000U, 0xFFFFFF00U, 0x42480000U, 0x42A00000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, (u32)D_0071E310,
    (u32)D_0071E350,
};

u32 D_0071E3D0[40] = {
    (u32)D_0071E390, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x42C80000U, 0x0000000EU, 0x00000000U, 0xC2700000U, 0x00000000U, 0x43160000U, 0x00000004U, 0x00000000U,
    0xC2700000U, 0x00000000U, 0x43160000U, 0x00000015U, 0x00000000U, 0x00000000U, 0x00000000U, 0xBF800000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x42C80000U, 0x0000000EU, 0x00000000U, 0x00000000U,
    0x00000000U, 0xBF800000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x43480000U,
};

u32 D_0071ED30[296] = {
    (u32)Char_CheckStandActions, (u32)Char_ChooseActionTurningOnSpot,
    (u32)Char_ChooseActionTurningOnSpot, (u32)Char_ChooseActionWalking,
    (u32)Char_ChooseActionTurningWalking,
    (u32)Char_ChooseActionTurningWalking, (u32)Char_ChooseActionRunning,
    (u32)Char_ChooseActionTurningRunning,
    (u32)Char_ChooseActionTurningRunning, (u32)func_00620E30,
    (u32)Char_ChooseActionTurningBackingAway, (u32)Char_ChooseActionTurningBackingAway,
    (u32)func_00620110, (u32)func_00620110, (u32)func_00620110,
    (u32)Char_ChooseActionSteps0F1034,
    (u32)Char_ChooseActionSteps0F1034, (u32)route_actor_by_stick, (u32)func_006A3F90,
    (u32)Char_WakeOnButton, (u32)Char_WakeOnButton, (u32)func_006210D0, (u32)func_006212A0, (u32)func_00620110,
    (u32)func_00620110, (u32)func_00620110, (u32)Char_CheckStep1AConfirm,
    (u32)func_00620110, (u32)func_00620110, (u32)Char_CheckStep1DConfirm,
    (u32)func_00620110, (u32)func_00620110, (u32)func_00620110, (u32)check_player_zones_and_idle,
            (u32)check_player_zones_and_idle,
    (u32)func_00620110, (u32)func_006227C0, (u32)check_player_zones_and_idle, (u32)func_00620110, (u32)func_00620110,
    (u32)func_00620110, (u32)func_00620110, (u32)func_00620110, (u32)func_00620110, (u32)Char_CheckStep2CInterrupt_f2,
    (u32)func_00620110, (u32)func_00620110, (u32)check_player_zones_and_idle, (u32)func_00620110,
            (u32)check_player_zones_and_idle,
    (u32)func_00620110, (u32)func_00620110, (u32)Char_ChooseActionSteps0F1034,
    (u32)func_00620110, (u32)func_00621630, (u32)func_00620110, (u32)check_player_zones_and_idle, (u32)func_006213F0,
    (u32)Char_CheckObstacleInStep3A, (u32)func_00620110,
    (u32)func_00604CA0, (u32)func_00620110, (u32)Char_CheckStepEndButton,
    (u32)Char_CheckStepEndButton, (u32)Char_CheckStepEndButton, (u32)func_00620110,
    (u32)func_00620110, (u32)func_00620110, (u32)func_00620110, (u32)func_00620110, (u32)func_00620110,
    (u32)Char_WakeOnButton, (u32)func_00620110, (u32)func_00620110, (u32)func_006217B0,
     (u32)Char_ChooseActionReadyTurningOnSpot,
    (u32)Char_ChooseActionReadyTurningOnSpot, (u32)Char_ChooseActionReadyWalking,
            (u32)Char_ChooseActionReadyTurningWalking, (u32)Char_ChooseActionReadyTurningWalking,
            (u32)Char_ChooseActionReadyRunning,
    (u32)Char_ChooseActionReadyTurningRunning, (u32)Char_ChooseActionReadyTurningRunning, (u32)func_006222E0,
     (u32)func_00622430, (u32)func_00622430,
    (u32)func_00620110, (u32)func_00620110, (u32)func_00620110, (u32)func_00620110, (u32)func_00622570,
    (u32)func_00620110, (u32)func_00620110, (u32)func_00620110, (u32)func_00620110, (u32)func_00620110,
    (u32)func_00604B00, (u32)func_00604B80, (u32)Char_WakeOnButton, (u32)func_00620110, (u32)func_00620110,
    (u32)func_00620110, (u32)func_00620110, (u32)func_00620110, (u32)func_00620110, (u32)func_00620110,
    (u32)func_00620110, (u32)func_00601D60, (u32)func_00601D70, (u32)func_00601D80, (u32)func_00601E60,
    (u32)func_00601E70, (u32)func_00601E80, (u32)func_00601EA0, (u32)func_00601EA0, (u32)func_00601EA0,
    (u32)Player_CheckIdleActions, (u32)preempt_actor_control_chain,
    (u32)preempt_actor_control_chain,
    (u32)Player_CheckUpReleasedStep74,
    (u32)preempt_actor_control_chain_or_select, (u32)preempt_actor_control_chain_or_select,
    (u32)Player_CheckDownReleasedStep74,
    (u32)Player_CheckDownStep74Or7A,
    (u32)Player_CheckDownStep74Or7A, (u32)func_00602590,
    (u32)func_006025A0, (u32)init_actor_frame_counts, (u32)func_00602600, (u32)func_00602610,
    (u32)func_00602810, (u32)func_00602860, (u32)func_0055BEF0, (u32)func_00620110, (u32)func_00620110,
    (u32)func_00620110, (u32)func_006028B0, (u32)func_006028C0, (u32)func_00602910, (u32)func_00602920,
    (u32)func_00602970, (u32)func_00602980, (u32)func_00602990, (u32)func_00602990,
    (u32)handle_zone_action_phase, (u32)handle_zone_action_phase, (u32)func_00602AC0, (u32)func_00602AC0,
    (u32)func_00602AC0, (u32)func_00602AC0, (u32)func_00620110, (u32)func_00620110, (u32)func_00602AD0,
    (u32)func_00602AD0, (u32)func_00602AD0, (u32)func_00602AD0, (u32)func_00602AD0, (u32)func_00602AD0,
    (u32)func_00602AD0, (u32)func_00602AD0, (u32)func_00602AD0, (u32)func_00602AD0, (u32)func_00620110,
    (u32)func_006039C0, (u32)func_006039C0, (u32)func_006039C0, (u32)func_006039C0, (u32)func_006039C0,
    (u32)func_006039C0, (u32)func_006039C0, (u32)func_006039C0, (u32)func_006039C0, (u32)func_006039C0,
    (u32)check_player_zones_and_idle, (u32)func_00603C10, (u32)func_00603ED0, (u32)func_00604230, (u32)func_00604240,
    (u32)func_00604250, (u32)func_00620110, (u32)func_00604720, (u32)func_00602AD0, (u32)Player_RollCritChance,
    (u32)func_00604AC0, (u32)func_00604B40, (u32)func_00620110, (u32)check_virus_gauge_full,
    (u32)func_00620110, (u32)func_00620110, (u32)func_00620110,
    (u32)choose_step_3_or_4_by_chance_or_frames,
    (u32)func_0055BA30, (u32)func_0055BA40, (u32)func_0055BA50, (u32)func_0055BA60, (u32)Char_WaitForPartner,
    (u32)func_0055BB50, (u32)Char_StepStruggle, (u32)func_0055BCA0, (u32)func_0055BCB0, (u32)func_0055BCC0,
    (u32)func_0055BED0, (u32)func_0055BEE0, (u32)func_00620110, (u32)func_00620110,
    (u32)Player_ReadControlsWhileWaiting, (u32)func_00620110,
    (u32)func_00620110, (u32)func_005582B0, (u32)func_00558300, (u32)func_00620110, (u32)func_00620110,
    (u32)func_00620110, (u32)func_00620110, (u32)func_00620110, (u32)Player_GrabbedMash,
    (u32)Player_GrabbedBreakFree, (u32)Char_ChooseNoActionInStepD9, (u32)Char_ChooseNoActionInStepDA,
            (u32)func_00620110,
    (u32)func_00620110, (u32)func_00602AD0, (u32)func_006025B0, (u32)Char_ChooseNoActionInStepDF, (u32)func_00601E90,
    (u32)func_006DEF60, 0x00000000U, 0x00000000U, 0x00140001U, 0xFF1CFF11U, 0x00000000U, 0xC1200000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0xC1200000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00140001U, 0xFF1CFF10U, 0x00000000U, 0xC1200000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0xC1200000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0xC1200000U, 0x41200000U, 0x41F00000U,
    0x00000005U, 0x00000000U, 0xC1200000U, 0x00000000U, 0x41F00000U, 0x00000013U, 0x00000000U, 0x00000000U,
    0x00000000U, 0xBF800000U, 0x00000000U, 0x00000000U, 0x00000000U, 0xC1200000U, 0x41200000U, 0x42200000U,
    0x00000005U, 0x00000000U, 0xC1200000U, 0x00000000U, 0x42200000U, 0x00000013U, 0x00000000U, 0x00000000U,
    0x00000000U, 0xBF800000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x428C0000U,
};

u32 D_0071F6F0[14] = {
    (u32)run_reaction_motion_steps, (u32)func_0062D0A0, (u32)func_0062D180, (u32)func_0062D320,
    (u32)Scissortail_StepFadeOut, 0x00000000U, (u32)func_0062D590, (u32)func_0062D730, (u32)func_0062D980,
    0x00000000U, 0x0EA61770U, 0xE8900006U, 0x0006F15AU, 0x00000000U,
};

u32 D_0071F920[4] = {
    (u32)D_0071F900, (u32)D_0071F900, (u32)D_0071F910, 0x00000000U,
};

void (*D_006DEC90[16])() = {
    func_00640860, Char_RunActionOneChecks, func_00554C20, func_00567840, func_00640860,
    func_00567D90, func_00640860, func_00640860, func_00640860, func_00640860,
    func_00640860, func_00640860, func_00640860, NULL, NULL, NULL,
};

u32 D_0071FFB0[20] = {
    0x0064D600U, (u32)Char_StepAim, (u32)Char_StepFire, (u32)func_0064E5B0, (u32)Char_StepUseItem,
    (u32)Char_StepAimTurnNeg, (u32)Char_StepAimTurnPos, (u32)Char_StepShotEnd, (u32)Char_StepAimMotion,
    (u32)Char_StepAimBlend, (u32)Char_StepAimAtTarget, (u32)func_006502D0, (u32)Char_StepBurstFire,
    (u32)func_00650B80, (u32)func_0064E5B0, (u32)Player_DuckOrCrouchReact, (u32)Player_DuckOrCrouchReact,
    (u32)actor_action_two_step11, (u32)func_006502D0, (u32)func_006516C0,
};

u32 f2_D_00720000[36] = {
    (u32)func_006516C0, (u32)func_00652080, 0x006408A0U, 0x006408A0U, 0x006408A0U, 0x006408A0U, 0x006408A0U,
    0x006408A0U, 0x006408A0U, 0x006408A0U, (u32)Char_PlayBlowAndFollowUp,
    (u32)Char_PlayMotionAndHoldGunLevel, (u32)Char_StepTilt, (u32)func_0060D7E0,
    (u32)Char_PlayMotionAndUseUpItem, (u32)Char_LevelGunAndPlayShort, (u32)f2_func_0060DD80,
    (u32)Char_LevelGunAndPlay, 0x006408A0U, 0x006408A0U, (u32)Char_PlayBlowAndFollowUp,
    (u32)Char_PlayMotionAndHoldGunLevel, (u32)Char_StepTilt, (u32)func_0060D7E0,
    (u32)Char_PlayMotionAndUseUpItem, (u32)Char_LevelGunAndPlayShort, (u32)func_0060E340,
    (u32)Char_LevelGunAndPlay, 0x006408A0U, 0x006408A0U, (u32)func_00651A50, 0x006408A0U, 0x006408A0U,
    0x006408A0U, 0x006408A0U, 0x00000000U,
};

void (*D_00720090[4])() = {
    Enemy_InitFollower, func_006538F0, func_00653900, func_00653E60,
};

void (*D_00720110[8])() = {
    func_006544C0, Enemy_Update, Enemy_UpdateClassA, Enemy_UpdateClassB, Enemy_UpdateClassC,
    Enemy_RunAction, NULL, NULL,
};

void (*f2_D_00720130[16])() = {
    func_00654A80, Enemy_FollowRoute, func_00654D70, func_00654FD0, func_00655070,
    Enemy_ChaseGoal, Enemy_ChaseGoal, func_006555E0, func_00655A30, Enemy_EatNearestItem,
    func_00655F50, Boss_PlayMoveClamped, Boss_PlayMoveClamped, Enemy_ChargeToLimit, Enemy_SlideToSavedPos10,
    NULL,
};

void (*D_00720170[8])() = {
    func_00656530, f2_func_006567C0, func_00654FD0, func_00656BF0,
    f2_func_00656CA0, func_00656E00, Enemy_WakeUp, NULL,
};

void (*D_00720190[8])() = {
    func_00657120, func_006571B0, func_00657410, func_006574B0, f2_func_00657550,
    func_006571B0, func_006575E0, NULL,
};

void (*D_007201B0[8])() = {
    func_006577B0, f2_func_006578A0, Enemy_DeathCollapse, Enemy_RunFadeOutAction, Boss_DeathUnderbelly,
    NULL, NULL, NULL,
};

u32 D_007201D0[12] = {
    (u32)Enemy_HiddenWaitForRespawn, (u32)Enemy_Revive, (u32)Enemy_Reappear, (u32)Enemy_StepHidden, (u32)func_00658700,
    0x00000000U, 0x05DC07D0U, 0xF8300006U, 0x0006FA24U, 0x00000000U, 0x44F3C000U, 0x45098000U,
};

u32 D_00720210[28] = {
    0x43480000U, 0x43480000U, 0x43C80000U, 0x44160000U, 0x442F0000U, 0x44898000U, 0x00000000U, 0x00000000U,
    0xC0A00000U, 0x00000000U, (u32)Enemy_PickIdleStep, (u32)func_00658B50, (u32)func_00658BA0, 0x00000000U,
    (u32)Enemy_PickActionByTarget, (u32)func_00658DD0, (u32)Boss_ChooseNextAction, 0x00000000U, (u32)func_006595B0,
    (u32)func_006597A0, (u32)func_00659990, 0x00000000U, 0x3F99999AU, 0x40000000U, 0x3F800000U, 0x00000000U,
    0x00000000U, 0x00000000U,
};

u32 D_00720940[4] = {
    (u32)D_00720840, (u32)D_00720880, (u32)D_007208C0, (u32)D_00720900,
};

u32 D_007209F0[4] = {
    (u32)D_00720950, (u32)D_00720980, (u32)f2_D_007209B0, 0x00000000U,
};

u32 D_00720A40[4] = {
    (u32)D_00720A00, (u32)D_00720A10, (u32)D_00720A20, (u32)D_00720A30,
};

u32 D_00720CC0[12] = {
    0x00000000U, 0x00000000U, 0x41F00000U, 0x41F00000U, 0x00000015U, 0x00000000U, 0x00000000U, 0x00000000U,
    0xBF800000U, 0x00000000U, (u32)D_00720C20, (u32)D_00720C70,
};

u32 D_00720CF0[4] = {
    (u32)D_00720CC0, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_007211B0[4] = {
    (u32)D_00721030, (u32)D_00721070, (u32)D_007210B0, (u32)D_007210F0,
};

u32 D_007211C0[4] = {
    (u32)D_00721130, (u32)D_00721170, 0x00000000U, 0x00000000U,
};

u32 D_00721230[4] = {
    (u32)D_007211D0, (u32)D_007211F0, (u32)D_00721210, 0x00000000U,
};

u32 D_006E2480[4] = {
    (u32)D_007240C0, 0x007240C0U, 0x007240C0U, 0x007240C0U,
};

u32 D_00725430[16] = {
    0x0004000AU, 0x00080006U, 0x00040012U, 0x00040004U, 0x000A0008U, 0x00060004U, 0x00120004U, 0x00040004U,
    0x00080006U, 0x0004000AU, 0x00040004U, 0x00040012U, 0x00060004U, 0x000A0008U, 0x00040004U, 0x00120004U,
};

u32 D_007254F0[16] = {
    0x00010004U, 0x00050006U, 0x00070000U, 0x0001000FU, 0x00000007U, 0x00040005U, 0x00060001U, 0x000F0001U,
    0x000F0006U, 0x00070004U, 0x00050001U, 0x00000001U, 0x00010005U, 0x00060007U, 0x0004000FU, 0x00010000U,
};

u32 D_006E3850[4] = {
    (u32)D_00725430, (u32)D_00725470, (u32)D_007254B0, (u32)D_007254F0,
};

#define NOP (u32)Scr_NopF2
#define SKIP_OTHERS 0x1      /* NetOp.notOthers */
#define SKIP_GUESTS 0x100    /* NetOp.notGuests */
#define SKIP_SELF 0x10000    /* NetOp.notMine */
#define SKIP_ALL (SKIP_OTHERS | SKIP_GUESTS | SKIP_SELF)
#define ROW(op, fn, skip) [2 * (op)] = (fn), (skip)

/* The room script's handler for each opcode (enums/script_op.h; docs/SCRIPT_OPCODES.md has every opcode,
   its arguments and its handler). The interpreter, Script_RunThread, calls handler[insn & 0xFFFFFF] with the
   instruction's argument words. Unused rows do nothing. */
u32 gScriptOpHandlers[432] = {
    [SCR_OP_NOP] = NOP,
    [SCR_OP_LOOP_START] = (u32)Scr_LoopStart,
    [SCR_OP_LOOP_BACK] = (u32)Scr_LoopBackF2,
    [SCR_OP_SKIP] = (u32)Scr_Skip,
    [SCR_OP_SLEEP] = (u32)Scr_Sleep,
    [SCR_OP_IF_COIN_TOSS] = (u32)Scr_IfCoinToss,
    [6] = NOP,   /* 6: unused */
    [SCR_OP_NEXT_ROUTINE] = (u32)Script_NextRoutine,
    [SCR_OP_IF_EVENT_FLAG] = (u32)Scr_IfEventFlag,
    [9] = NOP,   /* 9: unused */
    [SCR_OP_LOOP_BACK_AND_YIELD] = (u32)Scr_LoopBackAndYieldF2,
    [SCR_OP_PUT_FLAG] = (u32)Scr_FlagOp,
    [SCR_OP_SET_FLAG] = (u32)Scr_SetFlag,
    [SCR_OP_NEXT_ROUTINE_AND_YIELD] = (u32)Scr_NextRoutineAndYield,
    [14] = NOP, NOP,   /* 14-15: unused */
    [SCR_OP_CAMERA_ON] = (u32)Scr_CameraOn,
    [SCR_OP_CAMERA_OFF] = (u32)Scr_CameraOff,
    [SCR_OP_ALL_CAMERAS_ON] = (u32)Scr_AllCamerasOn,
    [SCR_OP_FORCE_ROOM_CAMERA] = (u32)Scr_ForceCamera,
    [20] = (u32)Scr_IfCameraKind4,
    [SCR_OP_RELEASE_CAMERA] = (u32)Scr_ReleaseCamera,
    [22] = (u32)func_0066C950,
    [SCR_OP_IF_CAMERA] = (u32)Scr_IfCamera,
    [24] = (u32)func_0066CA50,
    [25] = NOP, NOP, NOP, NOP, NOP, NOP, NOP,   /* 25-31: unused */
    [SCR_OP_SELECT_LIGHT_SET] = (u32)Scr_SelectLightSetF2,
    [33] = NOP, NOP,   /* 33-34: unused */
    [SCR_OP_LIGHT_ON] = (u32)Scr_LightOnF2,
    [SCR_OP_LIGHT_OFF] = (u32)Scr_LightOffF2,
    [SCR_OP_ALL_LIGHTS_ON] = (u32)Scr_AllLightsOn,
    [38] = NOP, NOP, NOP, NOP, NOP, NOP, NOP, NOP,   /* 38-45: unused */
    [46] = NOP, NOP,   /* 46-47: unused */
    [SCR_OP_RESTORE_ITEM] = (u32)Scr_RestoreItemF2,
    [SCR_OP_TAKE_ITEM] = (u32)Scr_TakeItemF2,
    [SCR_OP_SHOW_ITEM] = (u32)Scr_ShowItemF2,
    [51] = (u32)Scr_PlaceItemAgainF2,
    [SCR_OP_IF_ITEM_TAKEN] = (u32)Scr_IfItemTaken,
    [SCR_OP_TAKE_ITEM_FROM_HOLDER] = (u32)Script_TakeItem,
    [SCR_OP_IF_ITEM_COUNT] = (u32)Scr_IfItemCount,
    [SCR_OP_SET_ITEM_GLINT] = (u32)Script_SetItemGlint,
    [SCR_OP_GIVE_ITEM_TO_PLAYER] = (u32)Scr_GiveItemToPlayer,
    [SCR_OP_GIVE_ITEM_TO_CHARACTER] = (u32)Scr_GiveItemToCharacter,
    [SCR_OP_GIVE_ITEM_TO_NPC] = (u32)Scr_GiveItemToNpc,
    [SCR_OP_SELECT_ITEM_BY_ID] = (u32)Scr_SelectItemById,
    [SCR_OP_SELECT_ITEM_BY_TYPE] = (u32)Scr_SelectItemByType,
    [SCR_OP_NPC_HOLD_ITEM] = (u32)Scr_NpcHoldItem,
    [62] = (u32)func_0066D4F0,
    [63] = (u32)func_0066D590,
    [SCR_OP_FLAG_WORD_SET] = (u32)Scr_FlagWordSet,
    [SCR_OP_FLAG_WORD_CLEAR] = (u32)Scr_FlagWordClear,
    [SCR_OP_FLAG_WORD_SET_TOLD] = (u32)Scr_FlagWordSetTold,
    [SCR_OP_FLAG_WORD_CLEAR_TOLD] = (u32)Scr_FlagWordClearTold,
    [68] = (u32)Script_SetFlag,
    [SCR_OP_SET_OPTION] = (u32)Scr_SetOption,
    [SCR_OP_CLAIM_REQUEST_OR_RELEASE] = (u32)Script_ClaimRequestOrRelease,
    [71] = (u32)script_op_condition_predicate_nonzero,
    [72] = (u32)script_op_condition_predicate_equals_one,
    [SCR_OP_IF_RANDOM_FLAG] = (u32)Scr_IfRandomFlag,
    [SCR_OP_SET_ZONE_FLAGS] = (u32)Scr_SetZoneFlags,
    [75] = (u32)script_op_set_type_one_packed_parameter,
    [SCR_OP_SHOW_MAP_LEVEL] = (u32)Scr_ShowMapLevel,
    [77] = (u32)Script_IfGlobalMaskBit,
    [78] = (u32)Script_SetRoomBit,
    [79] = NOP,   /* 79: unused */
    [80] = (u32)Script_SetDoorValue,
    [81] = (u32)Script_SetZone1Value,
    [82] = (u32)Script_EnableZonesGroupA,
    [83] = (u32)Script_DisableZonesGroupA,
    [84] = (u32)Script_SetDoorValueAndByte,
    [SCR_OP_SET_EXAMINE] = (u32)Scr_SetExamine,
    [SCR_OP_RESET_EXAMINE] = (u32)Scr_ResetExamine,
    [87] = (u32)script_op_restart_kind5_zone,
    [88] = (u32)script_op_enable_type_three_four_odd,
    [89] = (u32)script_op_disable_type_three_four_odd,
    [SCR_OP_SET_ROOM_VARIANT] = (u32)Scr_SetRoomVariant,
    [SCR_OP_ENABLE_KIND1_ZONES] = (u32)Script_EnableZone1,
    [SCR_OP_DISABLE_KIND1_ZONES] = (u32)Script_DisableZone1,
    [SCR_OP_ENABLE_DOOR_ZONES] = (u32)func_0065CE50,
    [SCR_OP_DISABLE_DOOR_ZONES] = (u32)func_0065CED0,
    [SCR_OP_SET_DOOR_LOCK] = (u32)Scr_SetDoorLock,
    [SCR_OP_END_SCENARIO] = (u32)Script_SendOutLocalPlayer,
    [SCR_OP_KILL_PLAYER] = (u32)Script_KillPlayer,
    [SCR_OP_MESSAGE] = (u32)Scr_MessageF2,
    [99] = (u32)script_op_select_paired_control_action,
    [100] = (u32)Script_SetAllPlayersForm,
    [101] = (u32)script_op_store_global_byte_4b9d17,
    [102] = NOP,   /* 102: unused */
    [103] = (u32)func_0066E730,
    [104] = (u32)Script_SetPlayerRow,
    [SCR_OP_BOOK_START_POINT] = (u32)Scr_BookStartPoint,
    [SCR_OP_CLEAR_START_POINTS] = (u32)func_0066E940,
    [107] = (u32)script_op_raise_global_request_4bae30,
    [SCR_OP_BOOK_START_POINT_AND_REACT] = (u32)Scr_BookStartPointAndReact,
    [109] = NOP, NOP, NOP,   /* 109-111: unused */
    [SCR_OP_PLAY_MUSIC] = (u32)Scr_PlayMusic,
    [SCR_OP_STOP_STREAM] = (u32)script_op_call_1ae190_zero,
    [114] = (u32)Script_EnableZone9,
    [SCR_OP_PLAY_SOUND] = (u32)Scr_PlaySound,
    [SCR_OP_START_POSITIONAL_SOUND] = (u32)Script_PlaySoundAtPosition,
    [SCR_OP_FADE_OUT_STREAM] = (u32)Scr_FadeOutStream,
    [SCR_OP_FADE_IN_STREAM] = (u32)Scr_FadeInStream,
    [119] = NOP, NOP, NOP, NOP, NOP, NOP, NOP,   /* 119-125: unused */
    [126] = (u32)script_op_set_record32_flag1,
    [127] = (u32)script_op_clear_record32_flag1,
    [SCR_OP_PLACE_NPC_MODEL] = (u32)Script_PlaceNpc,
    [SCR_OP_UNPLACE_NPC_MODEL] = (u32)script_op_object_release_and_notify,
    [130] = (u32)Scr_NpcAction,
    [131] = (u32)func_0066F2A0,
    [SCR_OP_REMAP_ABSENT_CHARACTERS] = (u32)Scr_RemapAbsentChars,
    [SCR_OP_ADD_ROOM_NPC] = (u32)Scr_AddRoomPair,
    [SCR_OP_REMOVE_NPC_MODEL_ALL_SCENARIOS] = (u32)script_op_remove_object_pairs_all_rows,
    [SCR_OP_REMOVE_NPC_MODEL] = (u32)script_op_remove_object_pairs_row,
    [SCR_OP_PLACE_NPC] = (u32)Scr_PlaceNpc,
    [137] = (u32)Scr_SetNpcPosition,
    [138] = (u32)Scr_NpcFindA,
    [139] = (u32)Scr_NpcFindB,
    [140] = (u32)Scr_NpcFindC,
    [141] = (u32)func_0066EF40,
    [142] = (u32)Script_RemoveNpc,
    [143] = NOP,   /* 143: unused */
    [144] = (u32)Script_StartColorFade,
    [145] = (u32)script_op_store_global_word_49f784,
    [146] = NOP,   /* 146: unused */
    [SCR_OP_NEW_MODEL_CALLBACK_TASK] = (u32)Scr_NewModelCallbackTask,
    [148] = (u32)script_op_create_linked_task_type_five,
    [SCR_OP_TRIGGER_ROOM_MODEL_TURN] = (u32)Scr_TriggerRoomModelTurn,
    [150] = NOP, NOP, NOP, NOP, NOP, NOP, NOP, NOP,   /* 150-157: unused */
    [158] = NOP, NOP,   /* 158-159: unused */
    [160] = (u32)Script_SetGlobalMaskBit,
    [161] = (u32)Script_ClearGlobalMaskBit,
    [162] = (u32)script_op_set_global_mask_all,
    [163] = (u32)script_op_clear_global_mask_all,
    [SCR_OP_SET_EXTENDED_FLAG_BIT] = (u32)Scr_SetEnemyGroupGone,
    [SCR_OP_CLEAR_EXTENDED_FLAG_BIT] = (u32)script_op_clear_extended_flag_bit,
    [SCR_OP_START_EFFECT] = (u32)Scr_StartEffect,
    [SCR_OP_END_EFFECTS] = (u32)Scr_EndEffects,
    [168] = (u32)script_op_set_scaled_parameters,
    [169] = (u32)func_0066FC30,
    [170] = NOP, NOP, NOP, NOP, NOP, NOP,   /* 170-175: unused */
    [SCR_OP_SHOW_ROOM_PART] = (u32)func_0066FC50,
    [SCR_OP_HIDE_ROOM_PART] = (u32)func_0066FC90,
    [178] = (u32)func_0066FCD0,
    [179] = (u32)func_0066FD10,
    [180] = (u32)script_op_adjust_actor_matrix,
    [181] = (u32)Scr_SetZoneSwitchValue,
    [182] = NOP,   /* 182: unused */
    [183] = (u32)script_op_condition_strided_halfword,
    [SCR_OP_IF_FLAG_WORD] = (u32)func_0066FFF0,
    [185] = NOP, NOP, NOP, NOP, NOP, NOP, NOP,   /* 185-191: unused */
    [SCR_OP_ENABLE_GRID_PART] = (u32)Scr_EnableGridPart,
    [SCR_OP_DISABLE_GRID_PART] = (u32)Scr_DisableGridPart,
    [SCR_OP_IF_ROOM_PART] = (u32)Scr_IfRoomPart,
    [195] = (u32)Script_IfGridPresent,
    [SCR_OP_MOVE_GRID_PART] = (u32)script_op_set_grid_object_pos,
    [SCR_OP_SET_ROOM_OBJECT_FLAG_10] = (u32)Script_SetGridFlag10,
    [SCR_OP_CLEAR_ROOM_OBJECT_FLAG_10] = (u32)Script_ClearGridFlag10,
    [SCR_OP_SET_ROOM_OBJECT_FLAG_20] = (u32)Script_SetGridFlag20,
    [SCR_OP_SET_ROOM_OBJECT_FLAG_40] = (u32)Script_SetGridFlag40,
    [SCR_OP_CLEAR_ROOM_OBJECT_FLAG_40] = (u32)Script_ClearGridFlag40,
    [202] = NOP, NOP, NOP, NOP, NOP, NOP,   /* 202-207: unused */
    [SCR_OP_START_EVENT] = (u32)Scr_StartEvent,
    [SCR_OP_SETUP_EVENT] = (u32)Scr_SetupEvent,
    [210] = NOP, NOP, NOP, NOP, NOP, NOP, NOP, NOP,   /* 210-217: unused */
    [218] = NOP, NOP, NOP, NOP, NOP, NOP, NOP, NOP,   /* 218-225: unused */
    [226] = NOP,   /* 226: unused */
    [227] = (u32)Script_IfFlagMain,
    [SCR_OP_ELSE] = (u32)Scr_Else,
    [SCR_OP_END_IF] = (u32)Scr_EndIfF2,
    [SCR_OP_IF_GLOBAL_FLAG] = (u32)Scr_IfFlagB,
    [SCR_OP_SET_FLAG_BY_ZONE] = (u32)Scr_SetFlagByZone,
    [SCR_OP_SET_PLAYER_COUNTER] = (u32)script_op_store_session_counter,
    [233] = (u32)script_op_condition_use_counter,
    [SCR_OP_IF_CHARACTER_IN_GAME] = (u32)Scr_IfKindInGame,
    [SCR_OP_FLAG_IF_CHARACTER_IN] = (u32)Scr_FlagIfCharacterIn,
    [SCR_OP_IF_EVENT_FLAG_ONLY] = (u32)Scr_IfFlagAB,
    [SCR_OP_IF_FLAG_PAIR] = (u32)Scr_IfFlagPair,
    [SCR_OP_IF_DIFFICULTY] = (u32)Scr_IfDifficulty,
    [239] = (u32)script_op_condition_byte_index_flag_bank,
    [SCR_OP_CLEAR_RENDER_MASK_BIT] = (u32)func_00671410,
    [SCR_OP_SET_RENDER_MASK_BIT] = (u32)f2_func_00671430,
    [SCR_OP_SET_ROOM_COUNTER] = (u32)func_00671450,
    [243] = (u32)Script_SetDoorValueBySub,
    [SCR_OP_SET_FLAG_ROW_BIT] = (u32)script_op_set_strided_halfword_bank,
    [SCR_OP_CLEAR_FLAG_ROW_BIT] = (u32)Script_ClearRowBit,
    [246] = (u32)Script_EnableZoneD,
    [247] = (u32)func_00671690,
    [SCR_OP_SET_DOOR_ZONE] = (u32)Scr_SetDoorZone,
    [249] = NOP, NOP, NOP, NOP, NOP, NOP, NOP,   /* 249-255: unused */
    [SCR_OP_MAKE_CHARACTER_REACT] = (u32)Scr_MakeCharacterReact,
    [SCR_OP_ENABLE_ZONES] = (u32)Script_EnableZoneByIds,
    [258] = (u32)Script_SetSharedControlByte,
    [259] = (u32)func_00671810,
    [SCR_OP_ARM_ZONES_OF_KIND] = (u32)script_op_enable_typed_linked_records,
    [SCR_OP_DISARM_ZONES_OF_KIND] = (u32)script_op_disable_typed_linked_records,
    [SCR_OP_SET_DOOR_STAND_POINT] = (u32)Scr_SetDoorStandPoint,
    [263] = (u32)Script_SetZone4Value,
    [SCR_OP_CLOSE_MENUS] = (u32)Scr_CloseMenus,
    [265] = (u32)func_00671D60,
    [266] = (u32)script_op_set_global_byte_4bae89_bit1,
    [267] = (u32)Script_SetPlayerFlag80000,
    [268] = NOP, NOP, NOP, NOP,   /* 268-271: unused */
    [SCR_OP_SET_VAR] = (u32)Scr_SetVar,
    [SCR_OP_ADD_COUNTER] = (u32)script_op_add_counter_four,
    [SCR_OP_SUBTRACT_COUNTER] = (u32)script_op_subtract_counter_four,
    [SCR_OP_IF_COUNTER] = (u32)script_op_if_counter_unsigned_compare,
    [SCR_OP_CLEAR_VARS] = (u32)Scr_ClearVars,
    [277] = (u32)Script_ClearPlayerTally,
    [278] = (u32)Script_SumPlayerTally,
    [SCR_OP_CLEAR_FACTS] = (u32)Scr_ClearFacts,
    [SCR_OP_SET_LAST_PICKED_ITEM] = (u32)Scr_SetLastPickedItem,
    [281] = NOP, NOP, NOP, NOP, NOP, NOP, NOP,   /* 281-287: unused */
    [SCR_OP_TIMER_ON] = (u32)Scr_TimerOn,
    [SCR_OP_TIMER_OFF] = (u32)Scr_TimerOff,
    [290] = (u32)script_op_change_global_byte,
    [SCR_OP_IF_TIMER_RUNNING] = (u32)Scr_IfTimerRunning,
    [292] = NOP, NOP, NOP, NOP, NOP, NOP, NOP, NOP,   /* 292-299: unused */
    [300] = NOP, NOP, NOP, NOP,   /* 300-303: unused */
    [304] = (u32)Scr_ArmZoneSlot,
    [305] = (u32)Script_StartRandomContactZone,
    [SCR_OP_SHOW_TEXT] = (u32)Script_ShowTimedText,
    [SCR_OP_DRAW_TICK_TIMER] = (u32)ScriptOp_DrawTickTimer,
    [308] = (u32)Scr_RestartKind5ZoneFull,
    [309] = (u32)Scr_ArmZoneRandom,
    [310] = (u32)Scr_ArmZoneA,
    [311] = NOP, NOP, NOP, NOP, NOP, NOP, NOP, NOP,   /* 311-318: unused */
    [319] = NOP,   /* 319: unused */
    [320] = (u32)script_op_store_banked_halfword_4ba420,
    [321] = NOP, NOP, NOP, NOP, NOP, NOP, NOP, NOP,   /* 321-328: unused */
    [329] = NOP, NOP, NOP, NOP, NOP, NOP, NOP,   /* 329-335: unused */
    [SCR_OP_IF_PLAYER_IN_ROOM] = (u32)Scr_IfPlayerInRoom,
    [SCR_OP_IF_ALL_PLAYERS_IN_ROOM] = (u32)Scr_IfAllPlayersInRoom,
    [SCR_OP_IF_NOBODY_OUT] = (u32)Scr_IfAllPlayersIn,
    [SCR_OP_IF_PLAYER_COUNT] = (u32)Scr_IfPlayerCount,
    [340] = NOP,   /* 340: unused */
    [SCR_OP_IF_OUR_CHARACTER] = (u32)Scr_IfOurKind,
    [SCR_OP_IF_PLAYER_TEST] = (u32)Scr_IfPlayerTestF2,
    [SCR_OP_SET_FLAG_WHEN_IN_ZONE] = (u32)Scr_SetFlagWhenInZone,
    [SCR_OP_IF_TRUE] = (u32)Script_EnterAlwaysTrueIf,
    [345] = (u32)Script_IfPlayerStatus20,
    [SCR_OP_IF_NPC_ANSWER] = (u32)Scr_IfNpcAnswer,
    [347] = NOP, NOP, NOP, NOP, NOP,   /* 347-351: unused */
    [SCR_OP_MOVE_ENEMY] = (u32)Scr_MoveEnemy,
    [353] = NOP, NOP,   /* 353-354: unused */
    [355] = (u32)script_op_arm_type35_records,
    [SCR_OP_SET_ENEMY_GROUP_GONE] = (u32)Script_SetBit,
    [SCR_OP_BRING_BACK_ENEMY_GROUP] = (u32)Scr_ReleaseEnemyGroup,
    [358] = (u32)func_00673B40,
    [SCR_OP_SET_FLAG_WHEN_ENEMIES_IN_ZONE] = (u32)Scr_SetFlagWhenEnemiesInZone,
    [360] = (u32)script_op_update_record_transform,
    [361] = NOP,   /* 361: unused */
    [362] = (u32)func_00673B70,
    [363] = NOP, NOP, NOP, NOP, NOP,   /* 363-367: unused */
    [SCR_OP_SET_ITEM_COUNT] = (u32)Script_SetItemCount,
    [369] = (u32)Script_SetItemNoGlint,
    [SCR_OP_FLAG_IF_HOLDING_ITEM] = (u32)Scr_FlagIfHoldingItem,
    [371] = (u32)func_00673FC0,
    [372] = (u32)Script_PutBackItem,
    [373] = NOP, NOP,   /* 373-374: unused */
    [375] = (u32)func_00674190,
    [SCR_OP_IF_ITEM_IN_ROOM] = (u32)Scr_IfItemInRoom,
    [SCR_OP_TAKE_ITEM_FROM_PLAYER] = (u32)Script_RemoveItemFromPlayer,
    [378] = NOP, NOP, NOP, NOP, NOP, NOP,   /* 378-383: unused */
    [SCR_OP_IF_PLAY_MODE] = (u32)Scr_IfOffline,
    [385] = NOP, NOP, NOP, NOP, NOP, NOP, NOP, NOP,   /* 385-392: unused */
    [393] = NOP, NOP, NOP, NOP, NOP, NOP, NOP,   /* 393-399: unused */
    [400] = (u32)func_00674360,
    [401] = (u32)func_00674380,
    [402] = NOP, NOP, NOP, NOP, NOP, NOP, NOP, NOP,   /* 402-409: unused */
    [410] = NOP, NOP, NOP, NOP, NOP, NOP, NOP, NOP,   /* 410-417: unused */
    [418] = NOP, NOP, NOP, NOP, NOP, NOP, NOP, NOP,   /* 418-425: unused */
    [426] = NOP, NOP, NOP, NOP, NOP, NOP,   /* 426-431: unused */
};

void (*D_00726E30[4])() = {
    func_00689F20, func_00689F20, func_00689F20, func_00689F20,
};

u32 D_00728B00[12] = {
    (u32)D_00728780, (u32)D_007287D0, (u32)D_00728820, (u32)D_00728870, (u32)D_007288C0, (u32)D_00728910,
    (u32)D_00728960, (u32)D_007289B0, (u32)D_00728A00, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00728E20[12] = {
    (u32)D_00728B30, (u32)D_00728B80, (u32)D_00728BD0, (u32)D_00728C20, (u32)D_00728C70, (u32)D_00728CC0,
    (u32)D_00728D10, (u32)D_00728D60, (u32)D_00728DB0, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_007293E0[12] = {
    0x41600000U, 0x41D00000U, 0x41400000U, 0x41C00000U, 0x41F00000U, 0x42200000U, 0x00249E40U,
    (u32)D_007293E0, 0x00249E48U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006E7C30[8] = {
    (u32)D_0071A9D0, (u32)D_00718990, (u32)D_00718A50, (u32)D_00718B10, (u32)D_00718BD0, (u32)D_0071ABE0,
    (u32)D_00718C90, (u32)D_00718D50,
};

u32 D_006E7C50[8] = {
    (u32)D_0071A9A0, (u32)D_0071A9A0, (u32)D_0071A9A0, (u32)D_0071A9A0, (u32)D_0071A9A0, (u32)D_0071ABB0,
    (u32)D_0071ABB0, (u32)D_0071ABB0,
};

u32 D_006E7C70[8] = {
    (u32)D_0071A870, (u32)D_00718980, (u32)D_00718A40, (u32)f2_D_00718B00, (u32)D_00718BC0, (u32)D_0071AA80,
    (u32)D_00718C80, (u32)D_00718D40,
};

u32 D_0072FE90[28] = {
    (u32)D_0072FDD0, (u32)D_0072FDD0, (u32)D_0072FDE0, (u32)D_0072FDE0, 0x00000000U, 0x00000000U,
    (u32)D_0072FE60, (u32)D_0072FE50, (u32)D_0072FDF0, (u32)D_0072FE40, (u32)D_0072FE00, (u32)D_0072FE20,
    (u32)D_0072FDD0, (u32)D_0072FDD0, (u32)D_0072FE90, 0x00249F40U, 0x00249F48U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000021U, 0x3DE10300U, 0x00000022U, 0x3EDAD8C3U,
    0x00000023U,
};

u32 D_007308B0[16] = {
    (u32)D_00730750, 0x0000000AU, (u32)D_00730780, 0x0000000AU, (u32)D_007307B0, 0x0000000AU,
    (u32)D_007307E0, 0x00000008U, (u32)D_00730800, 0x0000000AU, (u32)D_00730830, 0x0000000AU,
    (u32)D_00730860, 0x0000000AU, (u32)D_00730890, 0x00000008U,
};

u32 D_00730A10[16] = {
    (u32)D_007308F0, 0x00000006U, (u32)D_00730910, 0x00000008U, (u32)D_00730930, 0x00000008U,
    (u32)D_00730950, 0x00000008U, (u32)D_00730970, 0x00000008U, (u32)D_00730990, 0x0000000AU,
    (u32)D_007309C0, 0x0000000AU, (u32)D_007309F0, 0x00000006U,
};

u32 D_006EFA60[16] = {
    0x00000000U, (u32)D_007308B0, 0x00000000U, 0x00000000U, (u32)D_00730A10, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U,
};

u32 D_007327A0[12] = {
    (u32)D_00732720, 0x00000004U, (u32)D_00732740, 0x00000004U, (u32)D_00732760, 0x00000004U, 0x00000000U,
    0x00000000U, (u32)D_00732780, 0x00000004U, 0x00000000U, 0x00000000U,
};

u32 D_0073C500[8] = {
    (u32)D_0073C4B0, (u32)D_0073C4C0, (u32)D_0073C4D0, (u32)D_0073C4E0, (u32)D_0073C4F0, 0x00000000U,
    0x00000000U, 0x00000000U,
};

u32 D_0073E250[4] = {
    (u32)D_0073E220, (u32)D_0073E230, (u32)D_0073E240, 0x00000000U,
};

u32 D_0073E340[24] = {
    0x06050A05U, 0x08050705U, 0x000000FFU, 0x00000000U, 0x0024A090U, 0x0024A098U, (u32)D_0073E340,
    0x0024A0A0U, 0x0024A0A8U, 0x00000000U, 0x04050403U, 0x06080603U, 0x000000FFU, 0x00000000U, 0x19181718U,
    0x1B1C1B18U, 0x00FF1B1EU, 0x00000000U, 0x19181718U, 0x1B1E1B18U, 0x000000FFU, 0x00000000U, 0x00000000U,
    0x00000000U,
};

u32 D_0073E430[12] = {
    (u32)D_0073E3E0, (u32)D_0073E3F8, 0x0024A0E8U, (u32)D_0073E408, (u32)D_0073E418, 0x0024A0F0U,
    0x3A363836U, 0x37363A39U, 0x000000FFU, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_0073E460[4] = {
    0x00000000U, 0x0024A0E0U, (u32)D_0073E430, 0x0024A100U,
};

u32 D_0073E4B0[16] = {
    (u32)D_0073E470, 0x0024A108U, 0x0024A110U, (u32)D_0073E480, (u32)D_0073E490, 0x00000000U, 0x1F201E20U,
    0x271E1D1EU, 0x00FF1F1EU, 0x00000000U, (u32)D_0073E4C8, 0x0024A118U, 0x0024A120U, 0x00000000U,
    0x00000000U, 0x00000000U,
};

u32 D_0073E4F0[12] = {
    0x00000000U, (u32)D_0073E4B0, (u32)D_0073E4D8, 0x0024A130U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x0C070907U, 0x0A070B07U, 0x000000FFU, 0x00000000U,
};

u32 D_0073E590[16] = {
    (u32)D_0073E570, (u32)D_0073E580, 0x0024A170U, 0x0024A178U, 0x0024A180U, 0x00000000U, 0x00000000U,
    0x00000000U, (u32)D_0073E590, 0x00000000U, 0x00000000U, 0x0024A188U, 0x0024A198U, 0x00000000U,
    0x00000000U, 0x00000000U,
};

u32 D_006FD570[44] = {
    (u32)D_00766B20, 0x0024A0B0U, (u32)D_00766B20, (u32)D_00766B20, (u32)D_00766B20, (u32)D_00766B20,
    (u32)D_0073E4F0, (u32)D_00766B20, (u32)D_00766B20, (u32)D_00766B20, (u32)D_0073E520, (u32)D_00766B20,
    (u32)D_00766B20, (u32)D_00766B20, (u32)D_00766B20, (u32)D_0073E550, (u32)D_00766B20, (u32)D_00766B20,
    (u32)D_00766B20, (u32)D_00766B20, (u32)D_00766B20, (u32)D_00766B20, (u32)D_00766B20, (u32)D_00766B20,
    (u32)D_00766B20, (u32)D_00766B20, (u32)D_0073E5A8, (u32)D_00766B20, (u32)D_00766B20, (u32)D_00766B20,
    (u32)D_00766B20, (u32)D_00766B20, (u32)D_00766B20, (u32)D_00766B20, (u32)D_00766B20, (u32)D_0073E3A0,
    (u32)D_00766B20, (u32)D_00766B20, (u32)D_00766B20, (u32)D_00766B20, (u32)D_0073E5B8, (u32)D_0073E460,
    (u32)D_00766B20, (u32)D_00766B20,
};

void (*D_0073E780[4])() = {
    Enemy_StartHiddenWithOneHealth, Enemy_RunStepA, Enemy_RunStepB, NULL,
};

void (*D_0073F160[4])() = {
    func_006B4D50, func_006B4F70, func_006B5120, f2_func_006B5330,
};

void (*D_0073F170[8])() = {
    Enemy_HideAndZeroHealth, Enemy_HideAndZeroHealth,
    set_actor_visible_a, set_actor_visible_b, Enemy_HideAndZeroHealth, NULL,
    NULL, NULL,
};

void (*D_0073F190[8])() = {
    func_006B5390, func_006B5390, func_006B4FE0, func_006B50A0, func_006B5390,
    NULL, NULL, NULL,
};

u32 D_0073F1B0[8] = {
    (u32)func_006B5390, (u32)func_006B5390, 0x006B5150U, 0x006B5150U, (u32)func_006B5390, 0x00000000U,
    0x00000000U, 0x00000000U,
};

u32 D_0073F1D0[24] = {
    (u32)func_006B5390, (u32)func_006B5390, 0x006B5360U, 0x006B5360U, (u32)func_006B5390, 0x00000000U,
    0x00000000U, 0x00000000U, 0x001E0000U, 0xFFFFFF00U, 0x00000000U, 0x41F00000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U,
};

u32 D_0073F290[16] = {
    0x00000000U, 0x42960000U, 0x00000000U, 0x42480000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0xBF800000U, 0x00000000U, (u32)D_0073F230, (u32)D_0073F260, (u32)D_0073F290, 0x00000000U, 0x00000000U,
    0x00000000U,
};

u32 D_00740980[36] = {
    0x01440200U, 0x00580058U, 0x00000000U, 0x00100010U, 0xFFFFFF00U, 0x80FFFFFFU, 0x00000700U, 0x00000000U,
    0x00000000U, 0x01460202U, 0x00540054U, 0x00000000U, 0x00400040U, 0xFFFFFF00U, 0x19B0A199U, 0x00000802U,
    0x00030000U, 0x00000000U, 0x0150020CU, 0x000A000AU, 0x00000000U, 0x00200020U, 0xFFFFFF00U, 0x80FFFFFFU,
    0x00000203U, 0x01030000U, 0x00000000U, 0x01440200U, 0x00580058U, 0x00000000U, 0x00100010U, 0xFFFFFF00U,
    0x80FFFFFFU, 0x00000700U, 0x00000000U, 0x00000000U,
};

u32 D_006FFEB0[8] = {
    (u32)func_005C6CD0,
    (u32)Char_StartItemStep2F,
    (u32)func_005C6DD0, (u32)func_005C7120, (u32)func_005C79B0, (u32)ItemAction_ShowText,
    (u32)sequence_selected_resource_disassociation_request_reply_and_action_two_five_candidate, 0x00000000U,
};

u32 D_0074CC00[4] = {
    (u32)D_0074CBD0, (u32)D_0074CBE0, (u32)D_0074CBF0, 0x00000000U,
};

/* The same table for the per-player run (single play: Script_RunForAllPlayers runs thread 1 once as each player): each
   row is a handler and the NetOp skip flags, which say for which run the instruction is skipped (SKIP_OTHERS:
   running as another player; SKIP_GUESTS: players 2 and up; SKIP_SELF: running as ourselves). */
u32 gScriptOpHandlersPerPlayer[864] = {
    ROW(SCR_OP_NOP, NOP, 0),
    ROW(SCR_OP_LOOP_START, (u32)Scr_LoopStart, 0),
    ROW(SCR_OP_LOOP_BACK, (u32)Scr_LoopBackF2, 0),
    ROW(SCR_OP_SKIP, (u32)Scr_Skip, 0),
    ROW(SCR_OP_SLEEP, (u32)Scr_Sleep, 0),
    ROW(SCR_OP_IF_COIN_TOSS, (u32)Scr_IfCoinToss, 0),
    ROW(6, NOP, 0),
    ROW(SCR_OP_NEXT_ROUTINE, (u32)Script_NextRoutine, 0),
    ROW(SCR_OP_IF_EVENT_FLAG, (u32)Scr_IfEventFlag, 0),
    ROW(9, NOP, 0),
    ROW(SCR_OP_LOOP_BACK_AND_YIELD, (u32)Scr_LoopBackAndYieldF2, 0),
    ROW(SCR_OP_PUT_FLAG, (u32)script_op_route_global, SKIP_OTHERS | SKIP_SELF),
    ROW(SCR_OP_SET_FLAG, (u32)script_op_route_second_context, SKIP_OTHERS | SKIP_SELF),
    ROW(SCR_OP_NEXT_ROUTINE_AND_YIELD, (u32)Scr_NextRoutineAndYield, 0),
    ROW(14, NOP, 0),
    ROW(15, NOP, 0),
    ROW(SCR_OP_CAMERA_ON, (u32)Scr_CameraOn, SKIP_ALL),
    ROW(SCR_OP_CAMERA_OFF, (u32)Scr_CameraOff, SKIP_ALL),
    ROW(SCR_OP_ALL_CAMERAS_ON, (u32)Scr_AllCamerasOn, SKIP_ALL),
    ROW(SCR_OP_FORCE_ROOM_CAMERA, (u32)Scr_ForceCamera, SKIP_ALL),
    ROW(20, (u32)Scr_IfCameraKind4, SKIP_ALL),
    ROW(SCR_OP_RELEASE_CAMERA, (u32)Scr_ReleaseCamera, SKIP_ALL),
    ROW(22, (u32)func_0066C950, SKIP_ALL),
    ROW(SCR_OP_IF_CAMERA, (u32)Scr_IfCamera, SKIP_OTHERS | SKIP_SELF),
    ROW(24, (u32)func_0066CA50, SKIP_ALL),
    ROW(25, NOP, 0),
    ROW(26, NOP, 0),
    ROW(27, NOP, 0),
    ROW(28, NOP, 0),
    ROW(29, NOP, 0),
    ROW(30, NOP, 0),
    ROW(31, NOP, 0),
    ROW(SCR_OP_SELECT_LIGHT_SET, (u32)Scr_SelectLightSetF2, SKIP_ALL),
    ROW(33, NOP, 0),
    ROW(34, NOP, 0),
    ROW(SCR_OP_LIGHT_ON, (u32)Scr_LightOnF2, SKIP_ALL),
    ROW(SCR_OP_LIGHT_OFF, (u32)Scr_LightOffF2, SKIP_ALL),
    ROW(SCR_OP_ALL_LIGHTS_ON, (u32)Scr_AllLightsOn, SKIP_ALL),
    ROW(38, NOP, 0),
    ROW(39, NOP, 0),
    ROW(40, NOP, 0),
    ROW(41, NOP, 0),
    ROW(42, NOP, 0),
    ROW(43, NOP, 0),
    ROW(44, NOP, 0),
    ROW(45, NOP, 0),
    ROW(46, NOP, 0),
    ROW(47, NOP, 0),
    ROW(SCR_OP_RESTORE_ITEM, (u32)Scr_RestoreItemF2, SKIP_ALL),
    ROW(SCR_OP_TAKE_ITEM, (u32)Scr_TakeItemF2, SKIP_ALL),
    ROW(SCR_OP_SHOW_ITEM, (u32)Scr_ShowItemF2, SKIP_ALL),
    ROW(51, (u32)Scr_PlaceItemAgainF2, SKIP_ALL),
    ROW(SCR_OP_IF_ITEM_TAKEN, (u32)Scr_IfItemTaken, SKIP_ALL),
    ROW(SCR_OP_TAKE_ITEM_FROM_HOLDER, (u32)Script_TakeItem, SKIP_ALL),
    ROW(SCR_OP_IF_ITEM_COUNT, (u32)Scr_IfItemCount, SKIP_ALL),
    ROW(SCR_OP_SET_ITEM_GLINT, (u32)Script_SetItemGlint, SKIP_ALL),
    ROW(SCR_OP_GIVE_ITEM_TO_PLAYER, (u32)Scr_GiveItemToPlayer, SKIP_ALL),
    ROW(SCR_OP_GIVE_ITEM_TO_CHARACTER, (u32)Scr_GiveItemToCharacter, SKIP_ALL),
    ROW(SCR_OP_GIVE_ITEM_TO_NPC, (u32)Scr_GiveItemToNpc, SKIP_ALL),
    ROW(SCR_OP_SELECT_ITEM_BY_ID, (u32)Scr_SelectItemById, SKIP_ALL),
    ROW(SCR_OP_SELECT_ITEM_BY_TYPE, (u32)Scr_SelectItemByType, SKIP_ALL),
    ROW(SCR_OP_NPC_HOLD_ITEM, (u32)Scr_NpcHoldItem, SKIP_ALL),
    ROW(62, (u32)func_0066D4F0, SKIP_ALL),
    ROW(63, (u32)func_0066D590, SKIP_ALL),
    ROW(SCR_OP_FLAG_WORD_SET, (u32)Scr_FlagWordSet, SKIP_GUESTS),
    ROW(SCR_OP_FLAG_WORD_CLEAR, (u32)Scr_FlagWordClear, SKIP_GUESTS),
    ROW(SCR_OP_FLAG_WORD_SET_TOLD, (u32)Scr_FlagWordSetTold, SKIP_GUESTS),
    ROW(SCR_OP_FLAG_WORD_CLEAR_TOLD, (u32)Scr_FlagWordClearTold, SKIP_GUESTS),
    ROW(68, (u32)Script_SetFlag, SKIP_GUESTS),
    ROW(SCR_OP_SET_OPTION, (u32)Scr_SetOption, SKIP_ALL),
    ROW(SCR_OP_CLAIM_REQUEST_OR_RELEASE, (u32)Script_ClaimRequestOrRelease, SKIP_ALL),
    ROW(71, (u32)script_op_condition_predicate_nonzero, SKIP_ALL),
    ROW(72, (u32)script_op_condition_predicate_equals_one, SKIP_ALL),
    ROW(SCR_OP_IF_RANDOM_FLAG, (u32)Scr_IfRandomFlag, SKIP_ALL),
    ROW(SCR_OP_SET_ZONE_FLAGS, (u32)Scr_SetZoneFlags, SKIP_ALL),
    ROW(75, (u32)script_op_set_type_one_packed_parameter, SKIP_ALL),
    ROW(SCR_OP_SHOW_MAP_LEVEL, (u32)Scr_ShowMapLevel, SKIP_GUESTS),
    ROW(77, (u32)Script_IfGlobalMaskBit, SKIP_GUESTS),
    ROW(78, (u32)Script_SetRoomBit, SKIP_GUESTS),
    ROW(79, NOP, 0),
    ROW(80, (u32)ScriptOp_SetZoneValue, SKIP_GUESTS),
    ROW(81, (u32)Script_SetZone1Value, SKIP_ALL),
    ROW(82, (u32)func_006CDC00, SKIP_GUESTS),
    ROW(83, (u32)func_006CDD80, SKIP_GUESTS),
    ROW(84, (u32)script_op_set_zone_value, SKIP_GUESTS),
    ROW(SCR_OP_SET_EXAMINE, (u32)Scr_SetExamine, SKIP_ALL),
    ROW(SCR_OP_RESET_EXAMINE, (u32)Scr_ResetExamine, SKIP_ALL),
    ROW(87, (u32)script_op_restart_kind5_zone, SKIP_ALL),
    ROW(88, (u32)func_006CDFF0, SKIP_GUESTS),
    ROW(89, (u32)script_op_disarm_switch_zones_b, SKIP_GUESTS),
    ROW(SCR_OP_SET_ROOM_VARIANT, (u32)Script_SetRoomVariantAndRefresh, SKIP_GUESTS),
    ROW(SCR_OP_ENABLE_KIND1_ZONES, (u32)script_op_arm_zones_1, SKIP_GUESTS),
    ROW(SCR_OP_DISABLE_KIND1_ZONES, (u32)script_op_disarm_zones_1, SKIP_GUESTS),
    ROW(SCR_OP_ENABLE_DOOR_ZONES, (u32)script_op_arm_zones_0_2, SKIP_GUESTS),
    ROW(SCR_OP_DISABLE_DOOR_ZONES, (u32)script_op_disarm_zones_0_2, SKIP_GUESTS),
    ROW(SCR_OP_SET_DOOR_LOCK, (u32)Scr_SetDoorLock, SKIP_ALL),
    ROW(SCR_OP_END_SCENARIO, (u32)Script_SendOutLocalPlayer, SKIP_GUESTS),
    ROW(SCR_OP_KILL_PLAYER, (u32)Script_KillPlayer, SKIP_GUESTS),
    ROW(SCR_OP_MESSAGE, (u32)Scr_MessageF2, SKIP_GUESTS),
    ROW(99, (u32)script_op_select_paired_control_action, SKIP_GUESTS),
    ROW(100, (u32)Script_SetAllPlayersForm, SKIP_GUESTS),
    ROW(101, (u32)script_op_store_global_byte_4b9d17, SKIP_GUESTS),
    ROW(102, NOP, 0),
    ROW(103, (u32)func_0066E730, SKIP_GUESTS),
    ROW(104, (u32)Script_SetPlayerRow, SKIP_GUESTS),
    ROW(SCR_OP_BOOK_START_POINT, (u32)Scr_BookStartPoint, SKIP_GUESTS),
    ROW(SCR_OP_CLEAR_START_POINTS, (u32)func_0066E940, SKIP_GUESTS),
    ROW(107, (u32)script_op_raise_global_request_4bae30, SKIP_GUESTS),
    ROW(SCR_OP_BOOK_START_POINT_AND_REACT, (u32)Scr_BookStartPointAndReact, SKIP_ALL),
    ROW(109, NOP, 0),
    ROW(110, NOP, 0),
    ROW(111, NOP, 0),
    ROW(SCR_OP_PLAY_MUSIC, (u32)Scr_PlayMusic, SKIP_ALL),
    ROW(SCR_OP_STOP_STREAM, (u32)script_op_call_1ae190_zero, SKIP_ALL),
    ROW(114, (u32)Script_EnableZone9, SKIP_ALL),
    ROW(SCR_OP_PLAY_SOUND, (u32)Scr_PlaySound, SKIP_ALL),
    ROW(SCR_OP_START_POSITIONAL_SOUND, (u32)Script_PlaySoundAtPosition, SKIP_ALL),
    ROW(SCR_OP_FADE_OUT_STREAM, (u32)Scr_FadeOutStream, SKIP_GUESTS),
    ROW(SCR_OP_FADE_IN_STREAM, (u32)Scr_FadeInStream, SKIP_GUESTS),
    ROW(119, NOP, 0),
    ROW(120, NOP, 0),
    ROW(121, NOP, 0),
    ROW(122, NOP, 0),
    ROW(123, NOP, 0),
    ROW(124, NOP, 0),
    ROW(125, NOP, 0),
    ROW(126, (u32)script_op_set_record32_flag1, SKIP_ALL),
    ROW(127, (u32)script_op_clear_record32_flag1, SKIP_ALL),
    ROW(SCR_OP_PLACE_NPC_MODEL, (u32)Script_PlaceNpc, SKIP_ALL),
    ROW(SCR_OP_UNPLACE_NPC_MODEL, (u32)script_op_object_release_and_notify, SKIP_ALL),
    ROW(130, (u32)Scr_NpcAction, SKIP_ALL),
    ROW(131, (u32)func_0066F2A0, SKIP_ALL),
    ROW(SCR_OP_REMAP_ABSENT_CHARACTERS, (u32)Scr_RemapAbsentChars, SKIP_ALL),
    ROW(SCR_OP_ADD_ROOM_NPC, (u32)Scr_AddRoomPair, SKIP_ALL),
    ROW(SCR_OP_REMOVE_NPC_MODEL_ALL_SCENARIOS, (u32)script_op_remove_object_pairs_all_rows, SKIP_ALL),
    ROW(SCR_OP_REMOVE_NPC_MODEL, (u32)script_op_remove_object_pairs_row, SKIP_ALL),
    ROW(SCR_OP_PLACE_NPC, (u32)Scr_PlaceNpc, SKIP_ALL),
    ROW(137, (u32)Scr_SetNpcPosition, SKIP_ALL),
    ROW(138, (u32)Scr_NpcFindA, SKIP_ALL),
    ROW(139, (u32)Scr_NpcFindB, SKIP_ALL),
    ROW(140, (u32)Scr_NpcFindC, SKIP_ALL),
    ROW(141, (u32)func_0066EF40, SKIP_ALL),
    ROW(142, (u32)Script_RemoveNpc, SKIP_ALL),
    ROW(143, NOP, 0),
    ROW(144, (u32)Script_StartColorFade, SKIP_ALL),
    ROW(145, (u32)script_op_store_global_word_49f784, SKIP_ALL),
    ROW(146, NOP, 0),
    ROW(SCR_OP_NEW_MODEL_CALLBACK_TASK, (u32)Scr_NewModelCallbackTask, SKIP_ALL),
    ROW(148, (u32)script_op_create_linked_task_type_five, SKIP_ALL),
    ROW(SCR_OP_TRIGGER_ROOM_MODEL_TURN, (u32)script_op_start_actor_callback, SKIP_OTHERS | SKIP_SELF),
    ROW(150, NOP, 0),
    ROW(151, NOP, 0),
    ROW(152, NOP, 0),
    ROW(153, NOP, 0),
    ROW(154, NOP, 0),
    ROW(155, NOP, 0),
    ROW(156, NOP, 0),
    ROW(157, NOP, 0),
    ROW(158, NOP, 0),
    ROW(159, NOP, 0),
    ROW(160, (u32)Script_SetGlobalMaskBit, SKIP_ALL),
    ROW(161, (u32)Script_ClearGlobalMaskBit, SKIP_ALL),
    ROW(162, (u32)script_op_set_global_mask_all, SKIP_ALL),
    ROW(163, (u32)script_op_clear_global_mask_all, SKIP_ALL),
    ROW(SCR_OP_SET_EXTENDED_FLAG_BIT, (u32)Scr_SetEnemyGroupGone, SKIP_ALL),
    ROW(SCR_OP_CLEAR_EXTENDED_FLAG_BIT, (u32)script_op_clear_extended_flag_bit, SKIP_ALL),
    ROW(SCR_OP_START_EFFECT, (u32)Scr_StartEffect, SKIP_ALL),
    ROW(SCR_OP_END_EFFECTS, (u32)Scr_EndEffects, SKIP_ALL),
    ROW(168, (u32)script_op_set_scaled_parameters, SKIP_ALL),
    ROW(169, (u32)func_0066FC30, SKIP_ALL),
    ROW(170, NOP, 0),
    ROW(171, NOP, 0),
    ROW(172, NOP, 0),
    ROW(173, NOP, 0),
    ROW(174, NOP, 0),
    ROW(175, NOP, 0),
    ROW(SCR_OP_SHOW_ROOM_PART, (u32)func_0066FC50, SKIP_ALL),
    ROW(SCR_OP_HIDE_ROOM_PART, (u32)func_0066FC90, SKIP_ALL),
    ROW(178, (u32)func_0066FCD0, SKIP_ALL),
    ROW(179, (u32)func_0066FD10, SKIP_ALL),
    ROW(180, (u32)script_op_adjust_actor_matrix, SKIP_ALL),
    ROW(181, (u32)Scr_SetZoneSwitchValue, SKIP_ALL),
    ROW(182, NOP, 0),
    ROW(183, (u32)script_op_condition_strided_halfword, SKIP_ALL),
    ROW(SCR_OP_IF_FLAG_WORD, (u32)func_0066FFF0, SKIP_ALL),
    ROW(185, NOP, 0),
    ROW(186, NOP, 0),
    ROW(187, NOP, 0),
    ROW(188, NOP, 0),
    ROW(189, NOP, 0),
    ROW(190, NOP, 0),
    ROW(191, NOP, 0),
    ROW(SCR_OP_ENABLE_GRID_PART, (u32)Scr_EnableGridPart, SKIP_ALL),
    ROW(SCR_OP_DISABLE_GRID_PART, (u32)Scr_DisableGridPart, SKIP_ALL),
    ROW(SCR_OP_IF_ROOM_PART, (u32)Scr_IfRoomPart, SKIP_ALL),
    ROW(195, (u32)Script_IfGridPresent, SKIP_ALL),
    ROW(SCR_OP_MOVE_GRID_PART, (u32)script_op_set_grid_object_pos, SKIP_ALL),
    ROW(SCR_OP_SET_ROOM_OBJECT_FLAG_10, (u32)Script_SetGridFlag10, SKIP_ALL),
    ROW(SCR_OP_CLEAR_ROOM_OBJECT_FLAG_10, (u32)Script_ClearGridFlag10, SKIP_ALL),
    ROW(SCR_OP_SET_ROOM_OBJECT_FLAG_20, (u32)Script_SetGridFlag20, SKIP_ALL),
    ROW(SCR_OP_SET_ROOM_OBJECT_FLAG_40, (u32)Script_SetGridFlag40, SKIP_ALL),
    ROW(SCR_OP_CLEAR_ROOM_OBJECT_FLAG_40, (u32)Script_ClearGridFlag40, SKIP_ALL),
    ROW(202, NOP, 0),
    ROW(203, NOP, 0),
    ROW(204, NOP, 0),
    ROW(205, NOP, 0),
    ROW(206, NOP, 0),
    ROW(207, NOP, 0),
    ROW(SCR_OP_START_EVENT, (u32)Scr_StartEvent, SKIP_OTHERS | SKIP_SELF),
    ROW(SCR_OP_SETUP_EVENT, (u32)Scr_SetupEvent, SKIP_OTHERS | SKIP_SELF),
    ROW(210, NOP, 0),
    ROW(211, NOP, 0),
    ROW(212, NOP, 0),
    ROW(213, NOP, 0),
    ROW(214, NOP, 0),
    ROW(215, NOP, 0),
    ROW(216, NOP, 0),
    ROW(217, NOP, 0),
    ROW(218, NOP, 0),
    ROW(219, NOP, 0),
    ROW(220, NOP, 0),
    ROW(221, NOP, 0),
    ROW(222, NOP, 0),
    ROW(223, NOP, 0),
    ROW(224, NOP, 0),
    ROW(225, NOP, 0),
    ROW(226, NOP, 0),
    ROW(227, (u32)script_op_e3_condition_first_context, 0),
    ROW(SCR_OP_ELSE, (u32)Scr_Else, 0),
    ROW(SCR_OP_END_IF, (u32)Scr_EndIfF2, 0),
    ROW(SCR_OP_IF_GLOBAL_FLAG, (u32)Scr_IfFlagB, 0),
    ROW(SCR_OP_SET_FLAG_BY_ZONE, (u32)Scr_SetFlagByZone, SKIP_OTHERS | SKIP_SELF),
    ROW(SCR_OP_SET_PLAYER_COUNTER, (u32)script_op_store_session_counter, 0),
    ROW(233, (u32)script_op_condition_use_counter, 0),
    ROW(SCR_OP_IF_CHARACTER_IN_GAME, (u32)Scr_IfKindInGame, 0),
    ROW(SCR_OP_FLAG_IF_CHARACTER_IN, (u32)Scr_FlagIfCharacterIn, 0),
    ROW(SCR_OP_IF_EVENT_FLAG_ONLY, (u32)Scr_IfFlagAB, 0),
    ROW(SCR_OP_IF_FLAG_PAIR, (u32)script_op_ed_condition_first_flag, 0),
    ROW(SCR_OP_IF_DIFFICULTY, (u32)Scr_IfDifficulty, 0),
    ROW(239, (u32)script_op_ef_condition_second_context, 0),
    ROW(SCR_OP_CLEAR_RENDER_MASK_BIT, (u32)script_op_f0_clear_room_mask_byte, SKIP_GUESTS),
    ROW(SCR_OP_SET_RENDER_MASK_BIT, (u32)script_op_f1_set_room_mask_byte, SKIP_GUESTS),
    ROW(SCR_OP_SET_ROOM_COUNTER, (u32)func_00671450, SKIP_GUESTS),
    ROW(243, (u32)script_op_f3_set_scene_half_66, SKIP_GUESTS),
    ROW(SCR_OP_SET_FLAG_ROW_BIT, (u32)script_op_set_strided_halfword_bank, SKIP_GUESTS),
    ROW(SCR_OP_CLEAR_FLAG_ROW_BIT, (u32)Script_ClearRowBit, SKIP_GUESTS),
    ROW(246, (u32)script_op_f6_activate_category_d_scene, SKIP_GUESTS),
    ROW(247, (u32)func_00671690, SKIP_ALL),
    ROW(SCR_OP_SET_DOOR_ZONE, (u32)func_006D8C10, SKIP_GUESTS),
    ROW(249, NOP, 0),
    ROW(250, NOP, 0),
    ROW(251, NOP, 0),
    ROW(252, NOP, 0),
    ROW(253, NOP, 0),
    ROW(254, NOP, 0),
    ROW(255, NOP, 0),
    ROW(SCR_OP_MAKE_CHARACTER_REACT, (u32)Scr_MakeCharacterReact, SKIP_OTHERS | SKIP_SELF),
    ROW(SCR_OP_ENABLE_ZONES, (u32)Script_EnableZoneByIds, SKIP_ALL),
    ROW(258, (u32)Script_SetSharedControlByte, SKIP_ALL),
    ROW(259, (u32)func_00671810, SKIP_ALL),
    ROW(SCR_OP_ARM_ZONES_OF_KIND, (u32)ScrOnline_ArmZones, SKIP_GUESTS),
    ROW(SCR_OP_DISARM_ZONES_OF_KIND, (u32)ScrOnline_DisarmZones, SKIP_GUESTS),
    ROW(SCR_OP_SET_DOOR_STAND_POINT, (u32)Scr_SetDoorStandPoint, 0),
    ROW(263, (u32)Script_SetZone4Value, SKIP_ALL),
    ROW(SCR_OP_CLOSE_MENUS, (u32)Scr_CloseMenus, SKIP_ALL),
    ROW(265, (u32)func_00671D60, SKIP_OTHERS | SKIP_SELF),
    ROW(266, (u32)script_op_set_global_byte_4bae89_bit1, SKIP_ALL),
    ROW(267, (u32)Script_SetPlayerFlag80000, 0),
    ROW(268, NOP, 0),
    ROW(269, NOP, 0),
    ROW(270, NOP, 0),
    ROW(271, NOP, 0),
    ROW(SCR_OP_SET_VAR, (u32)Scr_SetVar, SKIP_GUESTS),
    ROW(SCR_OP_ADD_COUNTER, (u32)script_op_add_counter_four, SKIP_GUESTS),
    ROW(SCR_OP_SUBTRACT_COUNTER, (u32)script_op_subtract_counter_four, SKIP_GUESTS),
    ROW(SCR_OP_IF_COUNTER, (u32)script_op_if_counter_unsigned_compare, SKIP_GUESTS),
    ROW(SCR_OP_CLEAR_VARS, (u32)Scr_ClearVars, SKIP_GUESTS),
    ROW(277, (u32)Script_ClearPlayerTally, SKIP_GUESTS),
    ROW(278, (u32)Script_SumPlayerTally, SKIP_GUESTS),
    ROW(SCR_OP_CLEAR_FACTS, (u32)Scr_ClearFacts, SKIP_GUESTS),
    ROW(SCR_OP_SET_LAST_PICKED_ITEM, (u32)Scr_SetLastPickedItem, SKIP_GUESTS),
    ROW(281, NOP, 0),
    ROW(282, NOP, 0),
    ROW(283, NOP, 0),
    ROW(284, NOP, 0),
    ROW(285, NOP, 0),
    ROW(286, NOP, 0),
    ROW(287, NOP, 0),
    ROW(SCR_OP_TIMER_ON, (u32)Scr_TimerOn, SKIP_ALL),
    ROW(SCR_OP_TIMER_OFF, (u32)Scr_TimerOff, SKIP_ALL),
    ROW(290, (u32)script_op_change_global_byte, SKIP_ALL),
    ROW(SCR_OP_IF_TIMER_RUNNING, (u32)Scr_IfTimerRunning, SKIP_ALL),
    ROW(292, NOP, 0),
    ROW(293, NOP, 0),
    ROW(294, NOP, 0),
    ROW(295, NOP, 0),
    ROW(296, NOP, 0),
    ROW(297, NOP, 0),
    ROW(298, NOP, 0),
    ROW(299, NOP, 0),
    ROW(300, NOP, 0),
    ROW(301, NOP, 0),
    ROW(302, NOP, 0),
    ROW(303, NOP, 0),
    ROW(304, (u32)Scr_ArmZoneSlot, SKIP_ALL),
    ROW(305, (u32)Script_StartRandomContactZone, SKIP_ALL),
    ROW(SCR_OP_SHOW_TEXT, (u32)Script_ShowTimedText, SKIP_ALL),
    ROW(SCR_OP_DRAW_TICK_TIMER, (u32)ScriptOp_DrawTickTimer, SKIP_ALL),
    ROW(308, (u32)Scr_RestartKind5ZoneFull, SKIP_ALL),
    ROW(309, (u32)Scr_ArmZoneRandom, SKIP_ALL),
    ROW(310, (u32)Scr_ArmZoneA, SKIP_ALL),
    ROW(311, NOP, 0),
    ROW(312, NOP, 0),
    ROW(313, NOP, 0),
    ROW(314, NOP, 0),
    ROW(315, NOP, 0),
    ROW(316, NOP, 0),
    ROW(317, NOP, 0),
    ROW(318, NOP, 0),
    ROW(319, NOP, 0),
    ROW(320, (u32)script_op_store_banked_halfword_4ba420, SKIP_ALL),
    ROW(321, NOP, 0),
    ROW(322, NOP, 0),
    ROW(323, NOP, 0),
    ROW(324, NOP, 0),
    ROW(325, NOP, 0),
    ROW(326, NOP, 0),
    ROW(327, NOP, 0),
    ROW(328, NOP, 0),
    ROW(329, NOP, 0),
    ROW(330, NOP, 0),
    ROW(331, NOP, 0),
    ROW(332, NOP, 0),
    ROW(333, NOP, 0),
    ROW(334, NOP, 0),
    ROW(335, NOP, 0),
    ROW(SCR_OP_IF_PLAYER_IN_ROOM, (u32)Scr_IfPlayerInRoom, SKIP_GUESTS),
    ROW(SCR_OP_IF_ALL_PLAYERS_IN_ROOM, (u32)Scr_IfAllPlayersInRoom, SKIP_GUESTS),
    ROW(SCR_OP_IF_NOBODY_OUT, (u32)Scr_IfAllPlayersIn, SKIP_GUESTS),
    ROW(SCR_OP_IF_PLAYER_COUNT, (u32)Scr_IfPlayerCount, SKIP_GUESTS),
    ROW(340, NOP, 0),
    ROW(SCR_OP_IF_OUR_CHARACTER, (u32)Scr_IfOurKind, SKIP_GUESTS),
    ROW(SCR_OP_IF_PLAYER_TEST, (u32)Scr_IfPlayerTestF2, 0),
    ROW(SCR_OP_SET_FLAG_WHEN_IN_ZONE, (u32)Scr_SetFlagWhenInZone, SKIP_ALL),
    ROW(SCR_OP_IF_TRUE, (u32)Script_EnterAlwaysTrueIf, SKIP_GUESTS),
    ROW(345, (u32)Script_IfPlayerStatus20, SKIP_GUESTS),
    ROW(SCR_OP_IF_NPC_ANSWER, (u32)Scr_IfNpcAnswer, 0),
    ROW(347, NOP, 0),
    ROW(348, NOP, 0),
    ROW(349, NOP, 0),
    ROW(350, NOP, 0),
    ROW(351, NOP, 0),
    ROW(SCR_OP_MOVE_ENEMY, (u32)Scr_MoveEnemy, SKIP_ALL),
    ROW(353, NOP, 0),
    ROW(354, NOP, 0),
    ROW(355, (u32)script_op_arm_type35_records, SKIP_ALL),
    ROW(SCR_OP_SET_ENEMY_GROUP_GONE, (u32)Script_SetBit, SKIP_ALL),
    ROW(SCR_OP_BRING_BACK_ENEMY_GROUP, (u32)Scr_ReleaseEnemyGroup, SKIP_ALL),
    ROW(358, (u32)func_00673B40, SKIP_ALL),
    ROW(SCR_OP_SET_FLAG_WHEN_ENEMIES_IN_ZONE, (u32)Scr_SetFlagWhenEnemiesInZone, SKIP_ALL),
    ROW(360, (u32)script_op_update_record_transform, SKIP_ALL),
    ROW(361, NOP, SKIP_ALL),
    ROW(362, (u32)func_00673B70, SKIP_ALL),
    ROW(363, NOP, 0),
    ROW(364, NOP, 0),
    ROW(365, NOP, 0),
    ROW(366, NOP, 0),
    ROW(367, NOP, 0),
    ROW(SCR_OP_SET_ITEM_COUNT, (u32)Script_SetItemCount, SKIP_GUESTS | SKIP_SELF),
    ROW(369, (u32)Script_SetItemNoGlint, SKIP_GUESTS | SKIP_SELF),
    ROW(SCR_OP_FLAG_IF_HOLDING_ITEM, (u32)Scr_FlagIfHoldingItem, SKIP_ALL),
    ROW(371, (u32)func_00673FC0, SKIP_GUESTS | SKIP_SELF),
    ROW(372, (u32)Script_PutBackItem, SKIP_GUESTS | SKIP_SELF),
    ROW(373, (u32)script_op_give_slot_partner_item, SKIP_GUESTS | SKIP_SELF),
    ROW(374, (u32)script_op_give_partner_item, SKIP_GUESTS | SKIP_SELF),
    ROW(375, (u32)func_00674190, SKIP_GUESTS | SKIP_SELF),
    ROW(SCR_OP_IF_ITEM_IN_ROOM, (u32)Scr_IfItemInRoom, SKIP_GUESTS | SKIP_SELF),
    ROW(SCR_OP_TAKE_ITEM_FROM_PLAYER, (u32)Script_RemoveItemFromPlayer, 0),
    ROW(378, NOP, 0),
    ROW(379, NOP, 0),
    ROW(380, NOP, 0),
    ROW(381, NOP, 0),
    ROW(382, NOP, 0),
    ROW(383, NOP, 0),
    ROW(SCR_OP_IF_PLAY_MODE, (u32)Scr_IfOffline, SKIP_GUESTS),
    ROW(385, NOP, 0),
    ROW(386, NOP, 0),
    ROW(387, NOP, 0),
    ROW(388, NOP, 0),
    ROW(389, NOP, 0),
    ROW(390, NOP, 0),
    ROW(391, NOP, 0),
    ROW(392, NOP, 0),
    ROW(393, NOP, 0),
    ROW(394, NOP, 0),
    ROW(395, NOP, 0),
    ROW(396, NOP, 0),
    ROW(397, NOP, 0),
    ROW(398, NOP, 0),
    ROW(399, NOP, 0),
    ROW(400, (u32)func_00674360, SKIP_GUESTS),
    ROW(401, (u32)func_00674380, SKIP_GUESTS),
    ROW(402, NOP, 0),
    ROW(403, NOP, 0),
    ROW(404, NOP, 0),
    ROW(405, NOP, 0),
    ROW(406, NOP, 0),
    ROW(407, NOP, 0),
    ROW(408, NOP, 0),
    ROW(409, NOP, 0),
    ROW(410, NOP, 0),
    ROW(411, NOP, 0),
    ROW(412, NOP, 0),
    ROW(413, NOP, 0),
    ROW(414, NOP, 0),
    ROW(415, NOP, 0),
    ROW(416, (u32)script_op_1a0_select_single_resource, SKIP_ALL),
    ROW(417, (u32)func_006D91C0, SKIP_ALL),
    ROW(418, (u32)script_op_warp_partner_to_room, SKIP_ALL),
    ROW(419, (u32)script_op_set_partner_action, SKIP_ALL),
    ROW(420, (u32)script_op_1a4_set_active_single_actor, SKIP_ALL),
    ROW(421, (u32)Script_SetPlayerFlag1050, 0),
    ROW(422, (u32)script_op_1a6_set_single_actor, 0),
    ROW(423, (u32)func_006D9760, 0),
    ROW(424, (u32)func_006D97F0, 0),
    ROW(425, (u32)Scr_RemovePartner, SKIP_ALL),
    ROW(426, (u32)script_op_1aa_condition_single_actor, 0),
    ROW(427, (u32)script_op_1ab_deactivate_selected_single, SKIP_SELF),
    ROW(428, (u32)script_op_condition_flag_bank, 0),
    ROW(429, (u32)Script_SetPlayerStatusFlag, 0),
    ROW(430, NOP, 0),
    ROW(431, NOP, 0),
};

void (*D_0074DA60[8])() = {
    func_006DA2B0, func_006D0360, Enemy_RunActionWithTimer, func_006D3320, func_006DD9A0,
    func_006DB4C0, func_006DC4F0, Enemy_StepReturnToPost,
};

void (*D_00709230[4])() = {
    func_006DA660, Enemy_StepTurnAround, Enemy_StepTurnToPoint, func_006DB080,
};

void (*D_0074DA90[4])() = {
    func_006DB550, func_006DB550, func_006DB550, NULL,
};

void (*D_0074DAA0[4])() = {
    func_006DC560, func_006DC9D0, func_006DCF50, NULL,
};

void (*D_00709250[8])() = {
    func_006D1360, func_006D1360, func_006D1530, func_006DD160, func_006D1880,
    NULL, NULL, NULL,
};

void (*D_0074DAD0[4])() = {
    Enemy_StepHitReaction, Enemy_StepHitReaction, Enemy_StepHitReaction, Enemy_StepHitReaction,
};

void (*D_0074DE40[24])() = {
    func_006DF220, func_006DF670, func_006DF8C0, func_006DFFC0, func_006E0340,
    func_006E07A0, func_006E09D0, func_006E0C20, func_006E1080, func_006E1230,
    func_006E14B0, func_006E1880, func_006E3600, func_006E3900, func_006E3B50,
    func_006E4050, func_006E4290, func_006E4390, EffectJob_SpawnAtPosition, func_006E4500,
    func_006E46F0, func_006E4B50, func_006E4F50, Job_StartRoomModelLift,
};

u32 D_0074DFF0[12] = {
    0x000A0009U, 0x000A000BU, 0x000D000CU, 0x00080007U, 0x00090009U, 0x000C0009U, 0x00070005U, 0x00080007U,
    0x000A0008U, 0x00050003U, 0x00060005U, 0x00080006U,
};

u32 D_0074E570[4] = {
    (u32)D_0074E4D0, (u32)D_0074E500, (u32)D_0074E520, (u32)D_0074E550,
};

u32 D_0074EC50[24] = {
    (u32)Enemy_IdleLookout, (u32)Enemy_IdleLookout2, (u32)Crow_IdleLookout, (u32)Crow_IdleLookout3,
    (u32)Crow_IdleLookout4,
    (u32)Enemy_IdleRandomMotion, (u32)Enemy_IdleLookout3, (u32)func_006F3A70, (u32)func_006F3B10,
    (u32)Crow_DescendAndLand2,
    (u32)Enemy_FloatUp, (u32)Enemy_RunFallAction, (u32)func_006F45C0, (u32)Enemy_SlideToSavedPos20B, (u32)func_006F4D40,
    (u32)func_006F5500, (u32)func_006F55A0, 0x00000000U, 0x00000000U, 0x00000000U, 0xC2400000U, 0x00000000U,
    0x00000000U, 0x00000000U,
};

void (*D_0074ECB0[8])() = {
    func_006F5A60, Crow_ThreePartMotion, Crow_ThreePartMotion, Enemy_StepLunge, Crow_DiveAndLand2,
    Crow_DiveAndLand2, Enemy_ThreePartMotion, func_006F61C0,
};

void (*D_0074ECD0[4])() = {
    Enemy_AppearAndSpin, Enemy_AppearAndSpin, Crow_WaitReleaseTakeOff2, func_006F6B80,
};

void (*D_0074EE20[20])() = {
    func_006FA250, func_006FA960, func_006FABB0, func_006FADD0, func_006FB020,
    func_006FB080, func_006FB410, func_006FB7B0, func_006FB9F0, func_006FBAE0,
    func_006FBEC0, PoseJob_Run, func_006FC2D0, func_006FC910,
    func_006FCB30, func_006FCCF0, func_006FCEC0, func_006FCFF0, func_006FD0D0,
    Job_SpawnFourEffects,
};

void (*D_006D5E70[4])() = {
    func_006FC0C0, func_006FC0F0, Job_End, Job_WaitForActor,
};

u32 D_0074F040[12] = {
    0x01010004U, 0x00050100U, 0x01000B02U, 0xFF020009U, 0x00000000U, 0x00000000U, 0x0E01000FU, 0x000D0100U,
    0x0000FF02U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_0074F0B0[40] = {
    0x00000E10U, 0x0024A428U, (u32)D_0074EFC0, 0x00000E10U, 0x0024A42CU, (u32)D_0074EFD0, 0x00000E10U,
    0x0024A430U, (u32)D_0074EFE0, 0x00000E10U, 0x0024A434U, (u32)D_0074F000, 0x00000E10U, 0x0024A438U,
    (u32)D_0074F018, 0x00000A8CU, 0x0024A43CU, (u32)D_0074F028, 0x00000A8CU, 0x0024A440U, (u32)D_0074F040,
    0x00000A8CU, 0x0024A444U, (u32)D_0074F058, 0x00000A8CU, 0x0024A448U, (u32)D_0074F070, 0x00000A8CU,
    0x0024A44CU, (u32)D_0074F090, 0x0000FFFFU, 0x00000000U, 0x00000000U, 0x00000000U, 0x0901000AU,
    0x00100200U, 0x02000B01U, 0x000000FFU, 0x00000000U, 0x00000000U,
};

u32 D_0074F1D0[20] = {
    0x0D02000BU, 0x00090300U, 0x02001B02U, 0x01010007U, 0x00FF0300U, 0x00000000U, 0x14010004U, 0x00010100U,
    0x03000502U, 0x000000FFU, 0x0B01000CU, 0x000D0100U, 0x02000302U, 0x000000FFU, 0x06010007U, 0x00150100U,
    0x01001401U, 0x000000FFU, 0x00000000U, 0x00000000U,
};

u32 D_0074F220[44] = {
    0x00000E10U, 0x0024A450U, (u32)D_0074F138, 0x00000E10U, 0x0024A454U, (u32)D_0074F150, 0x00000E10U,
    0x0024A458U, (u32)D_0074F168, 0x00000E10U, 0x0024A45CU, (u32)D_0074F180, 0x00000E10U, 0x0024A460U,
    (u32)D_0074F198, 0x00000A8CU, 0x0024A464U, (u32)D_0074F1B0, 0x00000A8CU, 0x0024A468U, (u32)D_0074F1D0,
    0x00000A8CU, 0x0024A46CU, (u32)D_0074F1E8, 0x00000A8CU, 0x0024A470U, (u32)D_0074F1F8, 0x00000A8CU,
    0x0024A474U, (u32)D_0074F208, 0x0000FFFFU, 0x00000000U, 0x00000000U, 0x00000000U, 0x0D01000EU,
    0x00140200U, 0x01000401U, 0x000000FFU, 0x0B01000CU, 0x00070200U, 0x01000601U, 0x000000FFU, 0x00000000U,
    0x00000000U,
};

u32 D_0074F2F0[16] = {
    0x06020005U, 0x00040200U, 0x01000901U, 0x14010015U, 0x00FF0100U, 0x00000000U, 0x0901000AU, 0x000B0200U,
    0x0000FF01U, 0x00000000U, 0x0E01000FU, 0x00100100U, 0x02000B01U, 0x000000FFU, 0x00000000U, 0x00000000U,
};

u32 D_0074F330[12] = {
    0x01010004U, 0x00050200U, 0x02001403U, 0x0D02000BU, 0x00090300U, 0x0000FF02U, 0x0E01000FU, 0x000D0100U,
    0x0000FF02U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_0074F3A0[40] = {
    0x00000A8CU, 0x0024A478U, (u32)D_0074F2A8, 0x00000A8CU, 0x0024A47CU, (u32)D_0074F2B8, 0x00000A8CU,
    0x0024A480U, (u32)D_0074F2D0, 0x00000A8CU, 0x0024A484U, (u32)D_0074F2F0, 0x00000A8CU, 0x0024A488U,
    (u32)D_0074F308, 0x00000A8CU, 0x0024A48CU, (u32)D_0074F318, 0x00000A8CU, 0x0024A490U, (u32)D_0074F330,
    0x00000A8CU, 0x0024A494U, (u32)D_0074F348, 0x00000A8CU, 0x0024A498U, (u32)D_0074F360, 0x00000A8CU,
    0x0024A49CU, (u32)D_0074F380, 0x0000FFFFU, 0x00000000U, 0x00000000U, 0x00000000U, 0x0901000AU,
    0x00100200U, 0x02000B01U, 0x000000FFU, 0x00000000U, 0x00000000U,
};

u32 D_0074F610[8] = {
    0x04010005U, 0x00090100U, 0x01001501U, 0x07010014U, 0x001B0300U, 0x0000FF01U, 0x00000000U, 0x00000000U,
};

u32 D_0074F6B0[8] = {
    0x0D02000BU, 0x00090300U, 0x01001402U, 0x1B020004U, 0x00010100U, 0x01000701U, 0x000000FFU, 0x00000000U,
};

u32 D_0074F6F0[36] = {
    0x00000708U, 0x0024A4C8U, (u32)D_0074F5B0, 0x00000708U, 0x0024A4CCU, (u32)D_0074F5D0, 0x00000708U,
    0x0024A4D0U, (u32)D_0074F5F0, 0x00000708U, 0x0024A4D4U, (u32)D_0074F610, 0x00000708U, 0x0024A4D8U,
    (u32)D_0074F630, 0x00000708U, 0x0024A4DCU, (u32)D_0074F650, 0x00000708U, 0x0024A4E0U, (u32)D_0074F670,
    0x00000708U, 0x0024A4E4U, (u32)D_0074F690, 0x00000708U, 0x0024A4E8U, (u32)D_0074F6B0, 0x00000708U,
    0x0024A4ECU, (u32)D_0074F6D0, 0x0000FFFFU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U,
};

u32 D_0074F780[8] = {
    0x0901000AU, 0x00100200U, 0x01000B01U, 0x06010007U, 0x001B0100U, 0x0000FF01U, 0x00000000U, 0x00000000U,
};

u32 D_0074F7C0[8] = {
    0x1B030007U, 0x00060100U, 0x01001401U, 0x10020004U, 0x000B0100U, 0x0000FF02U, 0x00000000U, 0x00000000U,
};

u32 D_0074F860[8] = {
    0x05020004U, 0x00010300U, 0x01001401U, 0x1B030007U, 0x00060100U, 0x0000FF01U, 0x00000000U, 0x00000000U,
};

u32 D_0074F8A0[8] = {
    0x06010007U, 0x001B0100U, 0x01001501U, 0x0F010014U, 0x000E0100U, 0x0000FF01U, 0x00000000U, 0x00000000U,
};

u32 D_0074F8C0[36] = {
    0x00000708U, 0x0024A4F0U, (u32)D_0074F780, 0x00000708U, 0x0024A4F4U, (u32)D_0074F7A0, 0x00000708U,
    0x0024A4F8U, (u32)D_0074F7C0, 0x00000708U, 0x0024A4FCU, (u32)D_0074F7E0, 0x00000708U, 0x0024A500U,
    (u32)D_0074F800, 0x00000708U, 0x0024A504U, (u32)D_0074F820, 0x00000708U, 0x0024A508U, (u32)D_0074F840,
    0x00000708U, 0x0024A50CU, (u32)D_0074F860, 0x00000708U, 0x0024A510U, (u32)D_0074F880, 0x00000708U,
    0x0024A514U, (u32)D_0074F8A0, 0x0000FFFFU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U,
};

u32 D_0074F970[8] = {
    0x0B01000CU, 0x00070200U, 0x01000601U, 0x0A01001BU, 0x00090100U, 0x0000FF02U, 0x00000000U, 0x00000000U,
};

u32 D_0074F9B0[8] = {
    0x09030005U, 0x00040100U, 0x01001501U, 0x07010014U, 0x001B0300U, 0x0000FF01U, 0x00000000U, 0x00000000U,
};

u32 D_0074FA50[8] = {
    0x0D02000BU, 0x00090300U, 0x01001402U, 0x1B020004U, 0x00010100U, 0x01000703U, 0x000000FFU, 0x00000000U,
};

u32 D_0074FA90[36] = {
    0x00000384U, 0x0024A518U, (u32)D_0074F950, 0x00000384U, 0x0024A51CU, (u32)D_0074F970, 0x00000384U,
    0x0024A520U, (u32)D_0074F990, 0x00000384U, 0x0024A524U, (u32)D_0074F9B0, 0x00000384U, 0x0024A528U,
    (u32)D_0074F9D0, 0x00000384U, 0x0024A52CU, (u32)D_0074F9F0, 0x00000384U, 0x0024A530U, (u32)D_0074FA10,
    0x00000384U, 0x0024A534U, (u32)D_0074FA30, 0x00000384U, 0x0024A538U, (u32)D_0074FA50, 0x00000384U,
    0x0024A53CU, (u32)D_0074FA70, 0x0000FFFFU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U,
};

u32 D_0074FB20[8] = {
    0x0901000AU, 0x00100100U, 0x02000B01U, 0x06010007U, 0x001B0100U, 0x0000FF01U, 0x00000000U, 0x00000000U,
};

u32 D_0074FB60[8] = {
    0x06010007U, 0x001B0100U, 0x01001401U, 0x10020004U, 0x000B0100U, 0x0000FF01U, 0x00000000U, 0x00000000U,
};

u32 D_0074FB80[8] = {
    0x05020009U, 0x000B0100U, 0x03000D03U, 0x1503000EU, 0x00140100U, 0x0000FF01U, 0x00000000U, 0x00000000U,
};

u32 D_0074FCF0[4] = {
    (u32)D_0074F0B0, (u32)D_0074F220, (u32)D_0074F0B0, (u32)D_0074F220,
};

u32 D_0074FD00[4] = {
    (u32)D_0074F3A0, (u32)D_0074F520, (u32)D_0074F3A0, (u32)D_0074F520,
};

u32 D_0074FD10[4] = {
    (u32)D_0074F6F0, (u32)D_0074F8C0, (u32)D_0074F6F0, (u32)D_0074F8C0,
};

u32 D_0074FD20[4] = {
    (u32)D_0074FA90, (u32)D_0074FC60, (u32)D_0074FA90, (u32)D_0074FC60,
};

u32 D_0074FD30[4] = {
    (u32)D_0074FCF0, (u32)D_0074FD00, (u32)D_0074FD10, (u32)D_0074FD20,
};

void (*D_0074FDA0[4])() = {
    Job_WaitForBitsSetFlag, func_006FD400, func_006FD540, func_006FD630,
};

u32 D_0074FEB0[4] = {
    (u32)D_0074FE20, (u32)D_0074FE50, (u32)D_0074FE80, 0x00000000U,
};

void (*D_0074FF30[12])() = {
    func_006FE170, func_006FE890, func_006FF230, func_00701A70, func_00701BC0,
    Enemy_UpdateBrain, func_006FF6E0, func_00700190, func_00701870, func_006FE870,
    Enemy_SlideToSavedPos10B, func_006FE5E0,
};

void (*D_0074FF60[4])() = {
    func_006FE8B0, Enemy_TurnAroundAndReturn, Enemy_TurnToward, NULL,
};

void (*D_0074FF70[4])() = {
    Enemy_PlayActionMotion, Enemy_PlayActionMotion, Enemy_PlayActionMotion, NULL,
};

void (*D_0074FF80[4])() = {
    func_006FF7F0, func_006FFD50, func_007000E0, NULL,
};

void (*D_0074FF90[8])() = {
    func_006FF250, func_006FF250, func_006FF250, func_006FF250, func_006FF250,
    NULL, NULL, NULL,
};

void (*D_0074FFB0[8])() = {
    Enemy_FindDoorPlace, func_007002D0, func_00700430, func_00700B80, func_007002D0,
    func_00700D00, Enemy_LeaveByDoor, NULL,
};

void (*D_0074FFD0[4])() = {
    func_00701AC0, func_00701AC0, func_00701AC0, func_00701AC0,
};

void (*D_00750110[12])() = {
    func_00703ED0, func_007046C0, func_00705060, func_00707EC0, func_00708010,
    Npc_UpdateBrainA, Npc_UpdateBrainB, Enemy_StepAction, func_00707A70, func_007046A0,
    Enemy_SlideToSavedPos10C, func_007043D0,
};

void (*D_00750140[4])() = {
    func_007046E0, Enemy_TurnAroundAndWait, Enemy_TurnTowardB, NULL,
};

void (*D_00750150[4])() = {
    Enemy_PlayActionMotionB, Enemy_PlayActionMotionB, Enemy_PlayActionMotionB, NULL,
};

void (*D_00750160[4])() = {
    func_007056D0, func_00705BD0, func_00705BD0, NULL,
};

void (*D_00750170[8])() = {
    func_00705080, func_00705080, func_00705080, func_00705080, func_00705080,
    func_00705370, NULL, NULL,
};

void (*D_00750190[8])() = {
    Enemy_FindDoorPlaceB, func_00706140, func_007062D0, func_00706A10, func_00706140,
    func_00706EC0, Enemy_LeaveByDoorB, NULL,
};

void (*D_007501B0[4])() = {
    func_00707F10, func_00707F10, func_00707F10, func_00707F10,
};

void (*D_007502E0[8])() = {
    func_00709660, Actor_PlayThenHide, func_00709870, func_00709BF0, func_00709C00,
    NULL, NULL, NULL,
};

void (*D_00750340[8])() = {
    func_0070A140, Enemy_HideAtStart, func_0070A2C0, func_0070A9D0, Enemy_Hide,
    NULL, NULL, NULL,
};

void (*D_007507D0[8])() = {
    func_0070B660, func_0070B920, func_0070C740, func_0070D200, func_0070D230,
    NULL, NULL, NULL,
};

void (*D_007507F0[12])() = {
    func_0070BA50, func_0070BB10, Enemy_PlayThenFinish, func_0070BD50, func_0070BF10,
    func_0070C080, func_0070C2B0, func_0070C3B0, Enemy_SlideToSavedPos20C, NULL,
    NULL, NULL,
};

u32 D_00750820[4] = {
    0x0070C7D0U, (u32)func_0070C880, (u32)func_0070CA10, (u32)func_0070CD70,
};

u32 D_00750830[4] = {
    0x0070D2D0U, (u32)func_0070D540, (u32)func_0070D670, 0x00000000U,
};

void (*D_00750AF0[16])() = {
    func_00710EB0, func_00711040, func_007111F0, func_00711470, func_007119D0,
    func_00711C30, func_00711E10, Job_EndAtOnceD, func_007120E0, Job_EndAtOnceE,
    func_00712790, func_00712A00, func_00712B50, func_00712C60, NULL,
    NULL,
};

void (*D_00750F80[8])() = {
    func_00713EE0, func_00714160, func_00714410, func_007144D0, func_00714650,
    NULL, NULL, NULL,
};

void (*D_00750FA0[4])() = {
    Job_ResetAndAskOtherToWait, func_00714230,
    Job_FinishPose, hold_flag_job_while_character_flagged,
};

void (*D_00751090[8])() = {
    Job_DoNothing, func_00714800, func_00714B80, func_00714C40, func_00714DE0,
    Job_CreateResourceCallback, NULL, NULL,
};

void (*D_007510B0[8])() = {
    Job_DoNothing, Job_DoNothing, Job_DoNothing, Job_DoNothing, Job_DoNothing,
    Job_DoNothing, NULL, NULL,
};

u32 D_00751280[8] = {
    0x0054F9D0U, 0x0054FA44U, 0x0054FAC8U, 0x0054FB70U, 0x0054FAC8U, 0x0054FB70U, 0x0054FC18U, 0x0054F9D0U,
};

u32 D_007512C0[56] = {
    0x00554CECU, 0x00554CFCU, 0x00554D14U, 0x00554D24U, 0x00554D34U, 0x00554D44U, 0x00554D5CU, 0x00554D74U,
    0x00554D8CU, 0x00554DA4U, 0x00554DBCU, 0x00554DCCU, 0x00554DDCU, 0x00554DECU, 0x00554DFCU, 0x00554E0CU,
    0x00554E1CU, 0x00554E2CU, 0x00554E3CU, 0x00554E4CU, 0x00554E5CU, 0x00554E6CU, 0x00554E7CU, 0x00554E8CU,
    0x00554E9CU, 0x00554EACU, 0x00554EBCU, 0x00554ECCU, 0x00554EDCU, 0x00554EECU, 0x00554EFCU, 0x00554F0CU,
    0x00554F1CU, 0x00554F2CU, 0x00554F3CU, 0x00554F4CU, 0x00554F5CU, 0x00554F6CU, 0x00554F7CU, 0x00554F8CU,
    0x00554F9CU, 0x00554FACU, 0x00554FBCU, 0x00554FCCU, 0x00554FDCU, 0x00554FECU, 0x00554FFCU, 0x0055500CU,
    0x0055501CU, 0x0055502CU, 0x0055503CU, 0x0055504CU, 0x0055505CU, 0x0055506CU, 0x0055507CU, 0x00000000U,
};

/* The table at 0x007513C0 is the jump table of Char_StepSideRoll, built from C. */

u32 D_007513E0[12] = {
    0x0055A4F8U, 0x0055A674U, 0x0055A80CU, 0x0055A878U, 0x0055A8E4U, 0x0055A918U, 0x0055A980U, 0x0055AA0CU,
    0x0055AA04U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00751480[12] = {
    0x00564244U, 0x00564270U, 0x0056429CU, 0x005642C8U, 0x00564358U, 0x005643E8U, 0x00564478U, 0x005644A4U,
    0x005644D0U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00751530[24] = {
    0x00567E24U, 0x00567E34U, 0x00567E44U, 0x00567E54U, 0x00567E64U, 0x00567E74U, 0x00567E84U, 0x00567E94U,
    0x00567EA4U, 0x00567EB4U, 0x00567EC4U, 0x00567ED4U, 0x00567EE4U, 0x00567EF4U, 0x00567F04U, 0x00567F14U,
    0x00567F74U, 0x00567F24U, 0x00567F34U, 0x00567F44U, 0x00567F54U, 0x00567F74U, 0x00567F64U, 0x00000000U,
};

u32 D_007515C0[12] = {
    0x0056B1C8U, 0x0056B2F8U, 0x0056B458U, 0x0056B34CU, 0x0056B360U, 0x0056B3A4U, 0x0056B318U, 0x0056B44CU,
    0x0056B41CU, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00751610[12] = {
    0x0057A954U, 0x0057AFE8U, 0x0057A994U, 0x0057AA4CU, 0x0057AB1CU, 0x0057ABB4U, 0x0057AC74U, 0x0057AD0CU,
    0x0057ADD8U, 0x0057AEBCU, 0x00000000U, 0x00000000U,
};

u32 D_00751640[8] = {
    0x0057F564U, 0x0057F5F0U, 0x0057F618U, 0x0057F670U, 0x0057F82CU, 0x0057F868U, 0x00000000U, 0x00000000U,
};

/* The table at 0x007516A0 is the jump table of RegisLicker_FallToFloorStep, built from C. */

u32 D_00751770[8] = {
    0x00589C5CU, 0x00589CECU, 0x00589D7CU, 0x00589E44U, 0x00589F04U, 0x00589FC4U, 0x00589FD8U, 0x0058A068U,
};

u32 D_007517B0[8] = {
    0x0058B3F0U, 0x0058B420U, 0x0058B5DCU, 0x0058B5DCU, 0x0058B408U, 0x0058B3F0U, 0x0058B438U, 0x0058B438U,
};

u32 D_007517D0[8] = {
    0x0058BF98U, 0x0058C034U, 0x0058C0C0U, 0x0058C158U, 0x0058C188U, 0x0058C220U, 0x00000000U, 0x00000000U,
};

u32 D_007517F0[4] = {
    0x0058CD1CU, 0x0058CD80U, 0x0058CE50U, 0x0058CE9CU,
};

u32 D_00751830[12] = {
    0x0058E32CU, 0x0058E364U, 0x0058E3B0U, 0x0058E440U, 0x0058E470U, 0x0058E4B8U, 0x0058E570U, 0x0058E5FCU,
    0x0058E63CU, 0x0058E5BCU, 0x00000000U, 0x00000000U,
};

u32 D_00751860[8] = {
    0x0058E734U, 0x0058E76CU, 0x0058E7E4U, 0x0058E878U, 0x0058E980U, 0x0058E964U, 0x0058E924U, 0x00000000U,
};

u32 D_007518C0[8] = {
    0x0058FA84U, 0x0058FC00U, 0x0058FB34U, 0x0058FC44U, 0x0058FC8CU, 0x0058FCA8U, 0x0058FCB8U, 0x00000000U,
};

u32 D_00751A00[8] = {
    0x005930E8U, 0x005930F0U, 0x005931CCU, 0x00593224U, 0x00593258U, 0x00593284U, 0x005932A0U, 0x005932E0U,
};

u32 D_00751B60[16] = {
    0x005976B0U, 0x0059771CU, 0x00597768U, 0x005977F0U, 0x00597800U, 0x00597810U, 0x00597820U, 0x00597848U,
    0x005978E0U, 0x00597904U, 0x005978E8U, 0x00597900U, 0x00597900U, 0x00597900U, 0x00000000U, 0x00000000U,
};

u32 D_00751BA0[12] = {
    0x00598AECU, 0x00598B48U, 0x00598BA4U, 0x00598C04U, 0x00598BA4U, 0x00598C04U, 0x00598CA8U, 0x00598AF0U,
    0x00598B1CU, 0x00598C64U, 0x00000000U, 0x00000000U,
};

u32 D_00751BD0[12] = {
    0x00598ECCU, 0x00598DA4U, 0x00598DC0U, 0x00598DF4U, 0x00598E28U, 0x00598E44U, 0x00598E78U, 0x00598EC4U,
    0x00598EC4U, 0x00598EACU, 0x00000000U, 0x00000000U,
};

u32 D_00751C00[12] = {
    0x0059D368U, 0x0059D378U, 0x0059D388U, 0x0059D398U, 0x0059D3A8U, 0x0059D3B8U, 0x0059D3C8U, 0x0059D3D8U,
    0x0059D3E8U, 0x0059D3F8U, 0x0059D408U, 0x0059D418U,
};

u32 D_00751C30[8] = {
    0x005A09E4U, 0x005A0CA4U, 0x005A0D64U, 0x005A0F84U, 0x005A10F4U, 0x005A1188U, 0x00000000U, 0x00000000U,
};

u32 D_00751CD0[8] = {
    0x005AB448U, 0x005AB498U, 0x005AB4E8U, 0x005AB538U, 0x005AB588U, 0x005AB5D8U, 0x00000000U, 0x00000000U,
};

u32 D_00751CF0[8] = {
    0x005AB3E4U, 0x005AB3E4U, 0x005AB3F0U, 0x005AB3F0U, 0x005AB3FCU, 0x005AB3FCU, 0x00000000U, 0x00000000U,
};

u32 D_00751D10[8] = {
    0x005AB804U, 0x005AB854U, 0x005AB8A4U, 0x005AB8F4U, 0x005AB944U, 0x005AB994U, 0x005AB9E4U, 0x005ABA34U,
};

u32 D_00751D30[8] = {
    0x005AB794U, 0x005AB794U, 0x005AB7A0U, 0x005AB7A0U, 0x005AB7ACU, 0x005AB7ACU, 0x005AB7B8U, 0x005AB7B8U,
};

u32 D_00751D50[16] = {
    0x005AF0D4U, 0x005AED74U, 0x005AED9CU, 0x005AEDE0U, 0x005AEDF8U, 0x005AEE20U, 0x005AEEB0U, 0x005AEED4U,
    0x005AEEE4U, 0x005AF0D4U, 0x005AEFA8U, 0x005AF0B4U, 0x005AEFBCU, 0x005AEF74U, 0x005AEE20U, 0x00000000U,
};

u32 D_00751D90[16] = {
    0x005AF388U, 0x005AF394U, 0x005AF39CU, 0x005AF3A4U, 0x005AF460U, 0x005AF374U, 0x005AF3DCU, 0x005AF3C0U,
    0x005AF470U, 0x005AF470U, 0x005AF470U, 0x005AF470U, 0x005AF468U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00751DD0[8] = {
    0x005B2D6CU, 0x005B2F30U, 0x005B30F0U, 0x005B3140U, 0x005B32A8U, 0x005B33ECU, 0x005B32A8U, 0x00000000U,
};

u32 D_00751FD0[8] = {
    0x005C7F8CU, 0x005C7FD8U, 0x005C7FF4U, 0x005C806CU, 0x005C80ECU, 0x005C81BCU, 0x00000000U, 0x00000000U,
};

u32 D_007523E0[8] = {
    0x005CF688U, 0x005CF700U, 0x005CF768U, 0x005CF7DCU, 0x005CF880U, 0x005CF930U, 0x00000000U, 0x00000000U,
};

u32 D_00752470[20] = {
    0x005D0058U, 0x005D0178U, 0x005D01A0U, 0x005D01C8U, 0x005D01ECU, 0x005D0238U, 0x005D0298U, 0x005D02E0U,
    0x005D0324U, 0x005D0390U, 0x005D03DCU, 0x005D0408U, 0x005D0450U, 0x005D0490U, 0x005D0500U, 0x005D0564U,
    0x005D05D0U, 0x005D0618U, 0x00000000U, 0x00000000U,
};

u32 D_007524C0[24] = {
    0x005D06E0U, 0x005D07D4U, 0x005D07FCU, 0x005D0824U, 0x005D0880U, 0x005D08CCU, 0x005D0930U, 0x005D0978U,
    0x005D09BCU, 0x005D0A20U, 0x005D0A88U, 0x005D0ACCU, 0x005D0B14U, 0x005D0B74U, 0x005D0BA0U, 0x005D0BE8U,
    0x005D0C28U, 0x005D0C98U, 0x005D0CFCU, 0x005D0D68U, 0x005D0DB0U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_007525F0[8] = {
    0x005D2120U, 0x005D21B8U, 0x005D21DCU, 0x005D2234U, 0x005D2288U, 0x005D2304U, 0x00643325U, 0x00000000U,
};

u32 D_00752610[12] = {
    0x005D2914U, 0x005D291CU, 0x005D2924U, 0x005D292CU, 0x005D2934U, 0x005D293CU, 0x005D2954U, 0x005D2960U,
    0x005D296CU, 0x005D2978U, 0x005D2984U, 0x005D2990U,
};

u32 D_00752680[12] = {
    0x005D37D4U, 0x005D3830U, 0x005D3848U, 0x005D3878U, 0x005D38B4U, 0x005D3900U, 0x005D3944U, 0x005D3988U,
    0x005D39E4U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_007526B0[12] = {
    0x005D3A5CU, 0x005D3AE8U, 0x005D3B00U, 0x005D3B24U, 0x005D3B2CU, 0x005D3B4CU, 0x005D3B98U, 0x005D3BE8U,
    0x005D3C2CU, 0x005D3C88U, 0x00000000U, 0x00000000U,
};

u32 D_00752740[12] = {
    0x005D3DC0U, 0x005D3DF4U, 0x005D3E64U, 0x005D3E98U, 0x005D3EC4U, 0x005D3FC4U, 0x005D3FF8U, 0x005D4078U,
    0x005D40D0U, 0x005D4258U, 0x00000000U, 0x00000000U,
};

u32 D_00752770[8] = {
    0x005D6E10U, 0x005D6E3CU, 0x005D6E08U, 0x005D6E3CU, 0x005D6E6CU, 0x005D6F10U, 0x00000000U, 0x00000000U,
};

u32 D_00752790[8] = {
    0x005D8668U, 0x005D8758U, 0x005D8860U, 0x005D88A0U, 0x005D89A0U, 0x005D893CU, 0x005D898CU, 0x00000000U,
};

u32 D_00752800[12] = {
    0x005DBF70U, 0x005DBFACU, 0x005DC26CU, 0x005DC278U, 0x005DC2B0U, 0x005DC2D4U, 0x005DC38CU, 0x005DC38CU,
    0x005DC38CU, 0x005DC38CU, 0x005DC31CU, 0x005DC338U,
};

u32 D_00752830[8] = {
    0x005DD104U, 0x005DD1E0U, 0x005DD24CU, 0x005DD2F8U, 0x005DD2F8U, 0x005DD37CU, 0x00000000U, 0x00000000U,
};

u32 D_00752870[16] = {
    0x005DFD94U, 0x005DFDC8U, 0x005DFE08U, 0x005DFE78U, 0x005DFEC4U, 0x005DFF18U, 0x005DFFE8U, 0x005E0070U,
    0x005E010CU, 0x005E01F8U, 0x005E0274U, 0x005E0290U, 0x005E02E8U, 0x005E0340U, 0x005E040CU, 0x005E0438U,
};

u32 D_007528F0[8] = {
    0x005E4B28U, 0x005E4AA8U, 0x005E4AA8U, 0x005E4AA8U, 0x005E4AA8U, 0x005E4AA8U, 0x005E4AA8U, 0x005E4AA8U,
};

u32 D_00752910[12] = {
    0x005E836CU, 0x005E86ACU, 0x005E8708U, 0x005E8748U, 0x005E8778U, 0x005E87FCU, 0x005E8840U, 0x005E8874U,
    0x005E88A4U, 0x005E8924U, 0x005E8950U, 0x00000000U,
};

/* The table at 0x00752960 is the jump table of AlphaHunter_AppearAfterDelay, built from C. */

u32 D_00752980[8] = {
    0x005EE73CU, 0x005EE760U, 0x005EE800U, 0x005EE8D4U, 0x005EE8F8U, 0x005EE968U, 0x00000000U, 0x00000000U,
};

u32 D_007529A0[16] = {
    0x005EEBDCU, 0x005EEDD0U, 0x005EEE20U, 0x005EEE5CU, 0x005EEE7CU, 0x005EEEECU, 0x005EEF20U, 0x005EEF58U,
    0x005EEF80U, 0x005EF0C4U, 0x005EF118U, 0x005EF140U, 0x005EF160U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_007529E0[16] = {
    0x005EF3D4U, 0x005EF704U, 0x005EF754U, 0x005EF790U, 0x005EF7B0U, 0x005EF820U, 0x005EF854U, 0x005EF88CU,
    0x005EF8B4U, 0x005EF9F8U, 0x005EFA4CU, 0x005EFA74U, 0x005EFA94U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00752A20[8] = {
    0x005F9AE4U, 0x005F9B44U, 0x005F9BA4U, 0x005F9C0CU, 0x005F9C6CU, 0x005F9CE0U, 0x005F9D64U, 0x00000000U,
};

u32 D_00752AC0[12] = {
    0x0060008CU, 0x006000ECU, 0x0060014CU, 0x0060018CU, 0x006001CCU, 0x00600264U, 0x00600388U, 0x006003D8U,
    0x006002C4U, 0x00600340U, 0x00600420U, 0x00000000U,
};

u32 D_00752AF0[12] = {
    0x0060399CU, 0x0060399CU, 0x0060399CU, 0x0060399CU, 0x0060399CU, 0x0060399CU, 0x0060399CU, 0x0060399CU,
    0x0060399CU, 0x0060399CU, 0x0060399CU, 0x00000000U,
};

u32 D_00752B20[16] = {
    0x00603B60U, 0x00603B60U, 0x00603B60U, 0x00603B60U, 0x00603B60U, 0x00603B60U, 0x00603B60U, 0x00603B60U,
    0x00603B60U, 0x00000000U, 0x20584F42U, 0x5453414DU, 0x00005245U, 0x00000000U, 0x00000020U, 0x00000000U,
};

u32 D_00752BE0[8] = {
    0x00603D6CU, 0x00603DC8U, 0x00603D6CU, 0x00603D6CU, 0x00603D6CU, 0x00603DC8U, 0x00603D6CU, 0x00000000U,
};

u32 D_00752C40[8] = {
    0x00604194U, 0x006041CCU, 0x006041F4U, 0x006041F4U, 0x00604194U, 0x00604194U, 0x006041F4U, 0x00000000U,
};

u32 D_00752C60[8] = {
    0x00604058U, 0x00604030U, 0x00604030U, 0x00604030U, 0x00604058U, 0x00604058U, 0x00604030U, 0x00000000U,
};

u32 D_00752CC0[8] = {
    0x00604414U, 0x00604490U, 0x00604490U, 0x00604490U, 0x00604414U, 0x00604414U, 0x00604490U, 0x00000000U,
};

u32 D_00752D20[8] = {
    0x00604948U, 0x00604980U, 0x006049A8U, 0x006049A8U, 0x006049A8U, 0x00604948U, 0x006049A8U, 0x00000000U,
};

u32 D_00752D40[12] = {
    0x0060941CU, 0x0060942CU, 0x0060943CU, 0x0060944CU, 0x00609454U, 0x0060945CU, 0x00609464U, 0x00609474U,
    0x00609484U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00752D70[12] = {
    0x006092F4U, 0x00609300U, 0x0060930CU, 0x00609318U, 0x00609324U, 0x00609330U, 0x0060933CU, 0x00609348U,
    0x00609354U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00752DA0[12] = {
    0x00609248U, 0x00609248U, 0x00609248U, 0x00609248U, 0x00609248U, 0x00609248U, 0x00609248U, 0x00609248U,
    0x00609248U, 0x00609248U, 0x00608F80U, 0x00000000U,
};

u32 D_00752DD0[12] = {
    0x00609D14U, 0x00609D14U, 0x00609D14U, 0x00609D14U, 0x00609D14U, 0x00609D14U, 0x00609D14U, 0x00609D14U,
    0x00609D14U, 0x00609D14U, 0x00609AB8U, 0x00000000U,
};

u32 D_00752F40[8] = {
    0x0060AD64U, 0x0060ADE4U, 0x0060AF38U, 0x0060AF54U, 0x0060AF38U, 0x0060AFB4U, 0x00000000U, 0x00000000U,
};

u32 D_00753010[12] = {
    0x0060F630U, 0x0060F544U, 0x0060F574U, 0x0060F630U, 0x0060F5A4U, 0x0060F5C4U, 0x0060F630U, 0x0060F5E4U,
    0x0060F60CU, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00753040[12] = {
    0x0060F630U, 0x0060F418U, 0x0060F448U, 0x0060F630U, 0x0060F478U, 0x0060F4A0U, 0x0060F630U, 0x0060F4C8U,
    0x0060F4F0U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00753090[8] = {
    0x00612D8CU, 0x00612D74U, 0x00612D74U, 0x00612DC4U, 0x00612D24U, 0x00612DACU, 0x00000000U, 0x00000000U,
};

u32 D_007531B0[8] = {
    0x006293E8U, 0x006292E4U, 0x006292F4U, 0x0062936CU, 0x00629384U, 0x00629390U, 0x006293D4U, 0x00629300U,
};

u32 D_007531D0[8] = {
    0x00629050U, 0x006290D8U, 0x0062949CU, 0x0062968CU, 0x006294B8U, 0x00629548U, 0x006295D8U, 0x00000000U,
};

u32 D_007531F0[12] = {
    0x0062C2ECU, 0x0062C39CU, 0x0062C410U, 0x0062C578U, 0x0062C5C8U, 0x0062C610U, 0x0062C69CU, 0x0062C69CU,
    0x0062C69CU, 0x0062C69CU, 0x0062C638U, 0x0062C654U,
};

u32 D_00753220[12] = {
    0x0062E5C8U, 0x0062E6C4U, 0x0062E5D8U, 0x0062E614U, 0x0062E5D8U, 0x0062E614U, 0x0062E5D8U, 0x0062E614U,
    0x0062E614U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_007532B0[8] = {
    0x006354D0U, 0x0063559CU, 0x00635A88U, 0x00636010U, 0x00635BACU, 0x00635DD4U, 0x00635EC8U, 0x00000000U,
};

u32 D_007532D0[12] = {
    0x006383F8U, 0x006383F8U, 0x006383F8U, 0x006383F8U, 0x006383F8U, 0x006383F8U, 0x006383F8U, 0x006383F8U,
    0x006383F8U, 0x006383F8U, 0x006383F8U, 0x006383F8U,
};

u32 D_00753300[12] = {
    0x006380B8U, 0x006380B8U, 0x006380B8U, 0x006380B8U, 0x006380B8U, 0x006380B8U, 0x006380B8U, 0x006380B8U,
    0x006380B8U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00753350[8] = {
    0x0063A544U, 0x0063A5E8U, 0x0063A5D8U, 0x0063A550U, 0x0063A60CU, 0x0063A644U, 0x00000000U, 0x00000000U,
};

u32 D_007533A0[8] = {
    0x0064008CU, 0x0064006CU, 0x0064008CU, 0x0064008CU, 0x0064005CU, 0x0064008CU, 0x006400ECU, 0x006400ECU,
};

u32 D_00753420[8] = {
    0x00642118U, 0x00642190U, 0x0064219CU, 0x00642254U, 0x00642334U, 0x00642534U, 0x006426ACU, 0x00642720U,
};

u32 D_00753460[8] = {
    0x006458ECU, 0x00645948U, 0x0064598CU, 0x006459ECU, 0x00645B54U, 0x00645BB4U, 0x00645D38U, 0x00000000U,
};

u32 D_00753480[8] = {
    0x006460ACU, 0x00646190U, 0x006461E8U, 0x00646284U, 0x006462B0U, 0x006462F4U, 0x00646354U, 0x006463F4U,
};

u32 D_007534A0[12] = {
    0x0064B9B0U, 0x0064AB30U, 0x0064B9B0U, 0x0064AB30U, 0x0064B9B0U, 0x0064AB30U, 0x0064AB30U, 0x0064AB30U,
    0x0064AB30U, 0x0064AB30U, 0x00000000U, 0x00000000U,
};

u32 D_007534F0[12] = {
    0x0064CCBCU, 0x0064CD68U, 0x0064CD90U, 0x0064CE40U, 0x0064CEB0U, 0x0064CF10U, 0x0064CFE4U, 0x0064D044U,
    0x0064D118U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00753520[24] = {
    0x00650D58U, 0x00650D84U, 0x00650E5CU, 0x00650E8CU, 0x00650EC8U, 0x00650F94U, 0x00651010U, 0x0065104CU,
    0x00651118U, 0x00651148U, 0x00651184U, 0x006511E4U, 0x00650E5CU, 0x00650F94U, 0x00651118U, 0x00651270U,
    0x00651270U, 0x00651270U, 0x00651270U, 0x00651270U, 0x00651214U, 0x00651248U, 0x00000000U, 0x00000000U,
};

u32 D_00753580[12] = {
    0x0065175CU, 0x006517A4U, 0x006517ECU, 0x006517ECU, 0x00651968U, 0x006517ECU, 0x00651A40U, 0x00651A40U,
    0x00651A40U, 0x00651A40U, 0x0065199CU, 0x006519D0U,
};

u32 D_00753650[12] = {
    0x00659270U, 0x0065928CU, 0x00659304U, 0x006592C8U, 0x00659304U, 0x00659338U, 0x00659374U, 0x00659304U,
    0x00659394U, 0x00659394U, 0x00000000U, 0x00000000U,
};

u32 D_007536C0[12] = {
    0x0065CD18U, 0x0065CD60U, 0x0065CDB8U, 0x0065CEC0U, 0x0065CF9CU, 0x0065CFD8U, 0x0065CFF8U, 0x0065D020U,
    0x0065D04CU, 0x0065D038U, 0x00000000U, 0x00000000U,
};

u32 D_007536F0[16] = {
    0x0065D220U, 0x0065D228U, 0x0065D410U, 0x0065D500U, 0x0065D540U, 0x0065D578U, 0x0065D6ACU, 0x0065D6D0U,
    0x0065D884U, 0x0065D948U, 0x0065D9B8U, 0x0065D9F0U, 0x0065DA6CU, 0x0065DA94U, 0x0065DA9CU, 0x0065DAC0U,
};

u32 D_00753780[16] = {
    0x0065DEF8U, 0x0065DF00U, 0x0065E2FCU, 0x0065E510U, 0x0065E53CU, 0x0065E560U, 0x0065E768U, 0x0065E7A8U,
    0x0065EF08U, 0x0065EFACU, 0x0065F100U, 0x0065F128U, 0x0065F18CU, 0x0065F1A4U, 0x0065F1B8U, 0x0065F1CCU,
};

u32 D_007537E0[12] = {
    0x006610F8U, 0x006610F8U, 0x006610F8U, 0x006610F8U, 0x006610F8U, 0x006610F8U, 0x006610F8U, 0x006610F8U,
    0x006610F8U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00753810[24] = {
    0x00661160U, 0x00661160U, 0x00661160U, 0x00661160U, 0x00661160U, 0x00661160U, 0x00661160U, 0x00661160U,
    0x00661160U, 0x00661160U, 0x00661108U, 0x006610C8U, 0x00661160U, 0x00661160U, 0x00661160U, 0x00661160U,
    0x00661160U, 0x00661160U, 0x00661160U, 0x00661160U, 0x00661160U, 0x00661130U, 0x00000000U, 0x00000000U,
};

u32 D_00753890[8] = {
    0x00663DC8U, 0x00663E4CU, 0x00663F00U, 0x00663FA8U, 0x00664014U, 0x006640ACU, 0x00664150U, 0x0066421CU,
};

u32 D_007538B0[12] = {
    0x006644F0U, 0x006645BCU, 0x00664728U, 0x006647B0U, 0x00664860U, 0x006645BCU, 0x00664920U, 0x006648D4U,
    0x00664728U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_007539A0[8] = {
    0x0067D0A4U, 0x0067D10CU, 0x0067D1A8U, 0x0067D26CU, 0x0067D3DCU, 0x0067D324U, 0x0067D360U, 0x00000000U,
};

u32 D_007539C0[8] = {
    0x0067D564U, 0x0067D5CCU, 0x0067D668U, 0x0067D738U, 0x0067D8A0U, 0x0067D7F0U, 0x0067D828U, 0x00000000U,
};

u32 D_00753AC0[8] = {
    0x00684134U, 0x00684120U, 0x0068412CU, 0x0068412CU, 0x0068412CU, 0x00684134U, 0x00684120U, 0x00000000U,
};

u32 D_00753AE0[28] = {
    0x00688378U, 0x00688378U, 0x006883E0U, 0x006883E0U, 0x00688378U, 0x00688378U, 0x00688378U, 0x006883E0U,
    0x006883E0U, 0x006883E0U, 0x00688378U, 0x00688378U, 0x00688378U, 0x00688378U, 0x00688378U, 0x006883E0U,
    0x006883E0U, 0x00688378U, 0x00688378U, 0x00688378U, 0x00688378U, 0x00688378U, 0x722F7325U, 0x64333025U,
    0x6F74732EU, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00753BD0[8] = {
    0x00695350U, 0x00695398U, 0x00695398U, 0x00695350U, 0x00695350U, 0x00695398U, 0x00695398U, 0x00000000U,
};

u32 D_00753DA0[8] = {
    0x006A9098U, 0x006A90C4U, 0x006A9130U, 0x006A91C0U, 0x006A9210U, 0x006A9288U, 0x00000000U, 0x00000000U,
};

u32 D_00753E20[8] = {
    0x006B30ACU, 0x006B3134U, 0x006B3134U, 0x006B3134U, 0x006B32D4U, 0x006B34A4U, 0x00000000U, 0x00000000U,
};

u32 D_00755070[8] = {
    0x006BBE94U, 0x006BBFD0U, 0x006BC080U, 0x006BC0A8U, 0x006BC090U, 0x006BC0A0U, 0x003E493CU, 0x00000000U,
};

u32 D_007550B0[8] = {
    0x006BCFB0U, 0x006BCF48U, 0x006BCF98U, 0x006BCFB0U, 0x006BCFA0U, 0x006BCFA8U, 0x00000000U, 0x00000000U,
};

u32 D_007550D0[8] = {
    0x006BDFB0U, 0x006BE094U, 0x006BE114U, 0x006BE13CU, 0x006BE21CU, 0x006BE2B0U, 0x00000000U, 0x00000000U,
};

u32 D_007550F0[12] = {
    0x006BFC24U, 0x006BFC24U, 0x006BFC7CU, 0x006BFC34U, 0x006BFC4CU, 0x006BFCD4U, 0x006BFCF0U, 0x006BFD10U,
    0x006BFD08U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00755120[12] = {
    0x006BFAA4U, 0x006BFAC8U, 0x006BFD68U, 0x006C0244U, 0x006C0294U, 0x006C02F4U, 0x006C0318U, 0x006C03B8U,
    0x006C03C4U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00755150[12] = {
    0x006C08F0U, 0x006C08F0U, 0x006C0940U, 0x006C0900U, 0x006C0918U, 0x006C09F0U, 0x006C0A0CU, 0x006C0AD4U,
    0x006C0A24U, 0x006C0A50U, 0x006C0AACU, 0x00000000U,
};

u32 D_00755180[12] = {
    0x006C05C0U, 0x006C061CU, 0x006C0B38U, 0x006C0DE4U, 0x006C0E38U, 0x006C0E80U, 0x006C0EA0U, 0x006C0FECU,
    0x006C1000U, 0x006C11FCU, 0x006C1568U, 0x00000000U,
};

u32 D_00755330[8] = {
    0x006CF138U, 0x006CF220U, 0x006CF270U, 0x006CF368U, 0x006CF408U, 0x006CF4A8U, 0x006CF4C4U, 0x006CF508U,
};

u32 D_00755350[8] = {
    0x006D3574U, 0x006D3404U, 0x006D33CCU, 0x006D33CCU, 0x006D33CCU, 0x006D33F8U, 0x006D33F8U, 0x00000000U,
};

u32 D_00755370[8] = {
    0x006D3AC4U, 0x006D39F4U, 0x006D399CU, 0x006D399CU, 0x006D399CU, 0x006D39D8U, 0x006D39D8U, 0x00000000U,
};

/* The table at 0x00755390 is the jump table of Actor_PlaceFromScenarioRecord, built from C. */

u32 D_007553B0[8] = {
    0x006DF3F0U, 0x006DF484U, 0x006DF4A8U, 0x006DF50CU, 0x006DF52CU, 0x006DF54CU, 0x006DF5D4U, 0x00000000U,
};

u32 D_007553D0[8] = {
    0x006DF954U, 0x006DFA40U, 0x006DFAACU, 0x006DFACCU, 0x006DFB7CU, 0x006DFC14U, 0x00000000U, 0x00000000U,
};

u32 D_007553F0[8] = {
    0x006E156CU, 0x006E15F4U, 0x006E166CU, 0x006E16C0U, 0x006E172CU, 0x006E1754U, 0x006E17D8U, 0x00000000U,
};

u32 D_00755410[12] = {
    0x006E18DCU, 0x006E1B20U, 0x006E2648U, 0x006E2970U, 0x006E2AE8U, 0x006E2BF4U, 0x006E30E4U, 0x006E3520U,
    0x006E35D4U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00755440[8] = {
    0x006E36CCU, 0x006E3740U, 0x006E3780U, 0x006E3800U, 0x006E3828U, 0x006E38A0U, 0x00000000U, 0x00000000U,
};

u32 D_00755460[8] = {
    0x006E6660U, 0x006E66FCU, 0x006E6764U, 0x006E68C4U, 0x006E6984U, 0x006E69A0U, 0x00000000U, 0x00000000U,
};

u32 D_00755480[92] = {
    0x006E8508U, 0x006E8518U, 0x006E8528U, 0x006E8538U, 0x006E8548U, 0x006E8924U, 0x006E8558U, 0x006E8568U,
    0x006E8578U, 0x006E8588U, 0x006E8598U, 0x006E8924U, 0x006E8924U, 0x006E8924U, 0x006E85A8U, 0x006E8924U,
    0x006E8924U, 0x006E85B8U, 0x006E85C8U, 0x006E85D8U, 0x006E85E8U, 0x006E8924U, 0x006E8924U, 0x006E8924U,
    0x006E85F8U, 0x006E8608U, 0x006E8924U, 0x006E8924U, 0x006E8618U, 0x006E8628U, 0x006E8638U, 0x006E8648U,
    0x006E8658U, 0x006E8668U, 0x006E8678U, 0x006E8688U, 0x006E8924U, 0x006E8924U, 0x006E8924U, 0x006E8924U,
    0x006E8698U, 0x006E86A8U, 0x006E86B8U, 0x006E86C8U, 0x006E86D8U, 0x006E86E8U, 0x006E86F8U, 0x006E8708U,
    0x006E8924U, 0x006E8924U, 0x006E8718U, 0x006E8728U, 0x006E8738U, 0x006E8748U, 0x006E8758U, 0x006E8768U,
    0x006E8778U, 0x006E8788U, 0x006E8798U, 0x006E87A8U, 0x006E87B8U, 0x006E87C8U, 0x006E87D8U, 0x006E87E8U,
    0x006E87F8U, 0x006E8808U, 0x006E8818U, 0x006E8828U, 0x006E8838U, 0x006E8848U, 0x006E8858U, 0x006E8868U,
    0x006E8878U, 0x006E8888U, 0x006E8898U, 0x006E8924U, 0x006E88A8U, 0x006E88B8U, 0x006E88C8U, 0x006E88D8U,
    0x006E8924U, 0x006E8924U, 0x006E8924U, 0x006E8924U, 0x006E8924U, 0x006E8924U, 0x006E8924U, 0x006E88E8U,
    0x006E88F8U, 0x006E8908U, 0x006E8918U, 0x00000000U,
};

u32 D_00755650[16] = {
    0x006F846CU, 0x006F8484U, 0x006F849CU, 0x006F8558U, 0x006F8568U, 0x006F8578U, 0x006F8588U, 0x006F8718U,
    0x006F8718U, 0x006F8718U, 0x006F8598U, 0x006F85A8U, 0x006F85B8U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00755690[8] = {
    0x006FA2E8U, 0x006FA3DCU, 0x006FA44CU, 0x006FA46CU, 0x006FA530U, 0x006FA5B8U, 0x00000000U, 0x00000000U,
};

u32 D_007556B0[8] = {
    0x006FB104U, 0x006FB224U, 0x006FB274U, 0x006FB29CU, 0x006FB30CU, 0x006FB34CU, 0x00000000U, 0x00000000U,
};

u32 D_007556D0[8] = {
    0x006FB4B0U, 0x006FB5E8U, 0x006FB638U, 0x006FB660U, 0x006FB6D8U, 0x006FB6ECU, 0x00000000U, 0x00000000U,
};

u32 D_00755710[8] = {
    0x00707D78U, 0x00707D18U, 0x00707C9CU, 0x00707C9CU, 0x00707C9CU, 0x00707CD8U, 0x00707CD8U, 0x00000000U,
};

u32 D_00755730[8] = {
    0x0070CA5CU, 0x0070CB04U, 0x0070CB5CU, 0x0070CC40U, 0x0070CCD8U, 0x0070CD08U, 0x00000000U, 0x00000000U,
};

u32 D_007557F0[8] = {
    0x00711E68U, 0x00711EDCU, 0x00711F44U, 0x00711F84U, 0x00711FE4U, 0x00712000U, 0x00000000U, 0x00000000U,
};

u32 D_00755810[8] = {
    0x00712194U, 0x007122F4U, 0x0071237CU, 0x007124E0U, 0x00712670U, 0x007126A0U, 0x007126BCU, 0x00000000U,
};

u32 D_00755830[8] = {
    0x0071282CU, 0x0071284CU, 0x00712870U, 0x007128B0U, 0x007128ECU, 0x00712908U, 0x00000000U, 0x00000000U,
};

u32 D_00755890[8] = {
    0x00714D94U, 0x00714CBCU, 0x00714CE0U, 0x00714CF8U, 0x00714D10U, 0x00714D28U, 0x00714D68U, 0x00714D84U,
};
