/* FILE 1 ONLY | menus > in game > game_ptr_tables_f1.c */
/* GAME.BIN: initialized non-enemy dispatch, script opcode, and data pointer tables. */
#include "common.h"
#include "src/menus/in_game/game_ptr_tables_f1.h"
#include "enums/script_op.h"

void (*D_006D4EC0[4])() = {
    Effect_ShowAndRunStep1, func_005426E0, Effect_FreePartsAndSlotB, NULL,
};

u32 D_006D4F00[4] = {
    (u32)D_006D4ED0, (u32)D_006D4EE0, (u32)D_006D4EF0, 0x00000000U,
};

void (*D_006D4F10[4])() = {
    Effect_StartColourParticle, integrate_local_effect_motion, tick_effect_fade_after_delay, NULL,
};

u32 D_006D5020[52] = {
    0x00000000U, 0x00000000U, 0xC0000000U, 0x00000002U, 0x00000000U, 0x00000004U, 0x00000000U, 0x0000000CU,
    0xC2780000U, 0x0000000FU, 0xC3070000U, 0x00000011U, 0xC3820000U, 0x00000013U, 0xC33B0000U, 0x00000017U,
    0xC35D0000U, 0x0000001BU, 0xC3740000U, 0x0000001DU, 0xC3816666U, 0x0000001EU, 0xC3730000U, 0x0000001FU,
    0xC3816666U, 0x00000022U, 0xC3816666U, 0x00000028U, 0x00000000U, 0xFFFFFFFFU, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000001U, (u32)D_006D4F60, 0x00000001U, (u32)D_006D4FA0, 0x00000001U, 0x00000000U,
    0x00000001U, (u32)D_006D5020, 0x00000001U, 0x00000000U, 0x00000001U, 0x00000000U, 0x00000001U,
    0x00000000U, 0x00000001U, 0x00000000U, 0x00000001U, 0x00000000U, 0x00000001U,
};

u32 D_006D50F0[84] = {
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000006U, 0xBC8EF998U, 0x00000007U, 0x00000000U, 0x00000008U,
    0x00000000U, 0x0000000AU, 0xBD8EFA1EU, 0x0000000BU, 0xBD567770U, 0x0000000CU, 0x00000000U, 0x0000000EU,
    0x00000000U, 0x00000026U, 0xBDB2B884U, 0x00000027U, 0xBF6CCE70U, 0x0000002CU, 0xBFE1A2E0U, 0x0000002EU,
    0xBFF1463DU, 0x00000030U, 0xBFCFC393U, 0x00000034U, 0xBFB07CD9U, 0x00000036U, 0xBFA9C91DU, 0x00000038U,
    0xBFAC050CU, 0x0000003AU, 0xBFB4F4AEU, 0x0000003CU, 0xBFCD87ADU, 0x0000003EU, 0xBFD8B335U, 0x00000040U,
    0xBFD8B335U, 0x00000042U, 0xBFC90FD8U, 0x00000046U, 0xBFBDE450U, 0x00000048U, 0xBFBBA869U, 0x0000004AU,
    0xBFC02036U, 0x0000004CU, 0xBFC90FD8U, 0x0000004FU, 0xBFCD87ADU, 0x00000052U, 0xBFCD87ADU, 0x00000056U,
    0xBFC90FD8U, 0x0000005DU, 0xBFC90FD8U, 0x00000078U, 0x00000000U, 0xFFFFFFFFU, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000001U, 0x00000000U, 0x00000001U, (u32)D_006D50F0, 0x00000001U, 0x00000000U,
    0x00000001U, 0x00000000U, 0x00000001U, 0x00000000U, 0x00000001U, 0x00000000U, 0x00000001U, 0x00000000U,
    0x00000001U, 0x00000000U, 0x00000001U, 0x00000000U, 0x00000001U,
};

void (*D_006D5680[4])() = {
    init_model_bound_effect, Effect_UpdateModelWork,
    JointEffect_UpdateParts,
    release_room_gated_effect_resources,
};

void (*D_006D5C30[4])() = {
    ItemActor_Update, Item_StepWeaponParts,
    activate_delayed_item_at_zero, ItemActor_Update,
};

void (*D_006D5CD0[24])() = {
    Job_EnemyInZoneEvent, Task_MoveFourRoomPartsWithGridBit,
    Task_MoveFourRoomPartsWithGridBit, Task_ShakeRoomPartByCounter, Task_TurnRoomPartByCounter,
    Job_WatchRoomCounterWithBurstsA, InteractionJob_Run,
    refresh_session_flag, Job_SpawnPoseShot,
    Job_SpawnListedEffects,
    Job_StartKind6AAndFree,
    Job_WatchRoomCounterWithBurstsB,
    PoseJob_Run, Task_MoveFourRoomParts,
    Task_RunCodeEntry,
    Job_RandomizeEightFlags,
    Job_FollowRoomCounterWithTwoTasks,
    Job_RunLightPuzzleB,
    ScriptJob_SpinModelWithSound,
    Job_RandomSoundEvent, Job_DropRoomModelByChance,
    Job_RunDialLock,
    Job_SoundPairEvent, Job_FadeRoomModelsByEvent,
};

void (*D_006D5DB0[8])() = {
    InteractionJob_Start, InteractionJob_ClaimItemSlot, InteractionJob_QueueMarker, Job_End,
    InteractionJob_WaitForClaim, InteractionJob_ResumeOrCancel, NULL, NULL,
};

void (*D_006D5E70[4])() = {
    PoseJob_Start, Job_InitFourTargetPoses,
    Job_FinishPose,
    PoseJob_ResumeOrCancel,
};

void (*D_006D5FF0[8])() = {
    initialize_sliding_wait_phase,
    Slider_StartBackAlongX,
    Slider_StepMove, slide_door_to_stop, begin_positive_x_return_after_pause,
    advance_positive_x_return_and_snap, NULL, NULL,
};

u32 D_006D6010[44] = {
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x0001FF00U, 0x00010000U, 0x0FFF0000U, 0x00010001U, 0x00000100U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x270FFF00U, 0x00010009U, 0x00FF0000U, 0x00020105U, 0x00000200U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x0001010AU, 0x00010000U, 0x00FF0000U, 0x00030105U, 0x00000100U, 0x04000000U, 0x00000000U, 0x00000000U,
    0x03200100U, 0x00010000U, 0x00010000U, 0x00040103U, 0x000A0200U, 0x40000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0xFFFF0064U,
};

u32 D_006D61E0[4] = {
    (u32)D_006D6160, (u32)D_0070E440, (u32)D_006D61A0, (u32)D_0070E480,
};

void (*D_006D66F0[44])() = {
    NULL, RoomJob_RunByKind, RoomJob_RunByKind,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, dispatch_work_class_callback_through, NULL, NULL, NULL,
    NULL, NULL, NULL, dispatch_guest_callback_category, NULL, NULL,
    NULL, NULL, NULL, Char_RunHandlerForType, NULL, NULL,
};

void (*D_006D67A0[4])() = {
    Job_AskWithCameraThenFlag, Job_AskWithCameraThenFlagBusy,
    tick_prompt_with_flag64_completion,
    tick_channel_gated_actor_pose_action_with_retained_cleanup_phase_candidate,
};

void (*D_006D67B0[4])() = {
    tick_channel_gated_actor_pose_request_three_with_saved_cleanup_phase_candidate,
    Job_StepPromptWait, admit_flag68_timer_callback,
    Job_StepStoryFlagQuestion,
};

void (*D_006D67C0[4])() = {
    update_item_text_task, Job_ForceRoomCameraUntilReleased,
    NULL, NULL,
};

void (*D_006D67D0[12])() = {
    Job_ClearPlayerFlag, Job_ClearPlayerFlag,
    Job_SetPlayerFlag, Job_EndRegistered,
    Job_EndRegistered, Job_SetPlayerFlag,
    Job_EndRegistered,
    Job_EndRegistered,
    Job_EndRegistered,
    Job_EndRegistered, NULL, NULL,
};

u32 D_006D68C0[4] = {
    (u32)D_006D6850, (u32)D_006D6850, (u32)D_006D6850, (u32)D_006D6850,
};

u32 D_006D6980[4] = {
    (u32)D_006D6910, (u32)D_006D6910, (u32)D_006D6910, (u32)D_006D6910,
};

u32 D_006D6A40[4] = {
    (u32)D_006D69D0, (u32)D_006D69D0, (u32)D_006D69D0, (u32)D_006D69D0,
};

u32 D_006D6B00[4] = {
    (u32)D_006D6A90, (u32)D_006D6A90, (u32)D_006D6A90, (u32)D_006D6A90,
};

u32 D_006D6BC0[4] = {
    (u32)D_006D6B50, (u32)D_006D6B50, (u32)D_006D6B50, (u32)D_006D6B50,
};

u32 D_006D6C80[4] = {
    (u32)D_006D6C10, (u32)D_006D6C10, (u32)D_006D6C10, (u32)D_006D6C10,
};

u32 D_006D6D00[16] = {
    (u32)Zone_StepDoor,
    (u32)Zone_StartDoorWalkFromKind1,
    (u32)Zone_OnDoorTouched,
    (u32)Zone_SetFlagOnEntry,
    (u32)collision_proxy_consume_query_or_destroy_inventory_content_and_publish_flag_candidate,
    (u32)Zone_ShowMessageOnEntry,
    (u32)Zone_StartReactionOnTouch,
    (u32)Zone_StartInteractionForCharacter,
    (u32)Zone_SetRoomBitOnEntry,
    (u32)Zone_PlayCenterSound, (u32)collision_proxy_type_ten_empty_original,
    (u32)Zone_SetOrClearRoomBit,
    (u32)Zone_TurnOff, (u32)Zone_StepShutterHit, 0x00000000U,
    0x00000000U,
};

void (*D_006D6D40[8])() = {
    request_take_item_from_zone,
    Count_PushContact,
    Zone_MarkTouchingCharacter,
    Char_TurnToGridExitSide,
    DoorZone_TouchPrompt,
    Zone_MarkUsedAndFlagPlayer,
    collision_proxy_request_class_zero_actor, NULL,
};

u32 D_006D71F0[16] = {
    0x00000000U, 0x0023A8B0U, 0x0023A8B8U, 0x00000000U, 0x00000000U, (u32)D_006D71D0, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, (u32)D_006D71E0, 0x00000000U, 0x0023A8C0U,
    0x00000000U, 0x00000000U,
};

u32 D_006D7270[48] = {
    (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230,
    (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230,
    (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230,
    (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230,
    (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230,
    (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230,
    (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230,
    (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230, (u32)D_006D7230,
};

u32 D_006D81E0[16] = {
    0x00000033U, (u32)Effect_UpdateSimple, 0x00000034U, (u32)Effect_UpdateSimple,
    0x00000036U, (u32)Effect_UpdateSimple, 0x00000037U, (u32)Effect_UpdateSimple,
    0x00000038U, (u32)Effect_UpdateSimple, 0x00000039U, (u32)Effect_UpdateSimple,
    0x0000002EU, (u32)Effect_UpdateSimple, 0x00000000U, 0x00000000U,
};

u32 D_006D8630[8] = {
    (u32)D_006D85F0, (u32)D_006D85E0, (u32)D_006D8610, (u32)D_006D8600, (u32)D_006D8620, 0x00000000U,
    0x00000000U, 0x00000000U,
};

u32 D_006D86C0[4] = {
    (u32)D_006D8650, (u32)D_006D8650, (u32)D_006D8650, (u32)D_006D8650,
};

u32 D_006D87F0[12] = {
    (u32)D_006D86D0, (u32)D_006D86F0, (u32)D_006D8710, (u32)D_006D8730, (u32)D_006D8750, (u32)D_006D8770,
    (u32)D_006D8790, (u32)D_006D87B0, (u32)D_006D87D0, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006D88D0[4] = {
    (u32)D_006D8860, (u32)D_006D8860, (u32)D_006D8860, (u32)D_006D8860,
};

u32 D_006D8A00[12] = {
    (u32)D_006D88E0, (u32)D_006D8900, (u32)D_006D8920, (u32)D_006D8940, (u32)D_006D8960, (u32)D_006D8980,
    (u32)D_006D89A0, (u32)D_006D89C0, (u32)D_006D89E0, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006D8B30[8] = {
    (u32)func_005C2370,
    (u32)Char_StartItemStep2F,
    (u32)handle_selected_resource_self_or_near_actor_use_with_slot_cleanup_candidate,
    (u32)Char_DrawItemForUse,
    (u32)handle_selected_resource_pair_immediate_recipe_or_deferred_action_and_cleanup_candidate,
    (u32)ItemAction_ShowText,
    (u32)sequence_selected_resource_disassociation_request_reply_and_action_two_five_candidate,
    (u32)ItemMenu_UseSelected,
};

u32 D_006D8D30[16] = {
    (u32)D_006D8CF0, 0x0023A970U, 0x0023A978U, 0x0023A980U, (u32)D_006D8D00, 0x0023A988U, 0x0023A990U,
    0x0023A998U, 0x0023A9A0U, (u32)D_006D8D18, 0x0023A9A8U, 0x0023A9B0U, 0x0023A9B8U, 0x00000000U,
    0x00000000U, 0x00000000U,
};

u32 D_006D8DA0[24] = {
    0x0023A9D8U, 0x0023A9E0U, 0x0023A9E8U, 0x0023A9F0U, 0x0023A9F8U, 0x0023AA00U, 0x0023AA08U, 0x0023AA10U,
    0x0023AA18U, 0x0023AA20U, 0x0023AA28U, (u32)D_006D8D80, 0x0023AA30U, (u32)D_006D8D90, 0x0023AA38U,
    0x0023AA40U, 0x00000000U, 0x00000000U, 0x00023736U, 0x3A000138U, 0x00FF0003U, 0x00000000U, 0x00000000U,
    0x00000000U,
};

u32 D_006D8E60[20] = {
    (u32)D_006D8DE8, 0x0023AA48U, 0x0023AA50U, 0x0023AA58U, 0x0023AA60U, 0x0023AA68U, (u32)D_006D8E00,
    (u32)D_006D8E18, 0x0023AA70U, (u32)D_006D8E28, 0x0023AA78U, (u32)D_006D8E38, 0x0023AA80U, 0x0023AA88U,
    0x0023AA90U, (u32)D_006D8E48, 0x0023AA98U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006D8EB0[44] = {
    (u32)D_006D8D30, (u32)D_006D8D30, (u32)D_006D8D30, (u32)D_006D8D30, (u32)D_006D8D30, (u32)D_006D8D30,
    (u32)D_006D8D70, (u32)D_006D8D30, (u32)D_006D8D30, (u32)D_006D8D30, (u32)D_006D8D30, (u32)D_006D8D30,
    (u32)D_006D8D30, (u32)D_006D8D30, (u32)D_006D8D30, (u32)D_006D8D30, (u32)D_006D8D30, (u32)D_006D8D30,
    (u32)D_006D8D30, (u32)D_006D8D30, (u32)D_006D8D30, (u32)D_006D8D30, (u32)D_006D8D30, (u32)D_006D8D30,
    (u32)D_006D8D30, (u32)D_006D8D30, (u32)D_006D8D30, (u32)D_006D8D30, (u32)D_006D8D30, (u32)D_006D8D30,
    (u32)D_006D8D30, (u32)D_006D8D30, (u32)D_006D8D30, (u32)D_006D8D30, (u32)D_006D8D30, (u32)D_006D8DA0,
    (u32)D_006D8D30, (u32)D_006D8D30, (u32)D_006D8D30, (u32)D_006D8D30, (u32)D_006D8D30, (u32)D_006D8E60,
    0x00000000U, 0x00000000U,
};

u32 D_006D9CE0[192] = {
    0x00000065U, 0x0059008FU, 0x005A00A2U, 0x00000065U, 0x00BB0057U, 0x001000DAU, 0x00000065U, 0x00D30057U,
    0x001000DAU, 0x00000065U, 0x00EB008FU, 0x002100A2U, 0x00000065U, (u32)D_00710147, 0x001000F2U,
    0x00000065U, 0x00890147U, 0x001000F2U, 0x00000065U, 0x00A10147U, 0x001000F2U, 0x00000065U, 0x00B90147U,
    0x001000F2U, 0x00000065U, 0x00D10147U, 0x001000F2U, 0x00000065U, 0x0135003FU, 0x004701FAU, 0x00000022U,
    0x00560088U, 0x001400B0U, 0x00000026U, 0x00690088U, 0x001300B0U, 0x00000026U, 0x007C0088U, 0x001300B0U,
    0x00000026U, 0x008F0088U, 0x001300B0U, 0x0000002AU, 0x00A20088U, 0x001300B0U, 0x0000001BU, 0x00B70050U,
    0x00180010U, 0x0000001CU, 0x00B70128U, 0x00180010U, 0x0000001DU, 0x00B70060U, 0x001800C8U, 0x0000001BU,
    0x00CF0050U, 0x00180010U, 0x0000001CU, 0x00CF0128U, 0x00180010U, 0x0000001DU, 0x00CF0060U, 0x001800C8U,
    0x00000022U, 0x00E90088U, 0x001400B0U, 0x0000002AU, 0x00FC0088U, 0x001300B0U, 0x0000001BU, 0x006D0140U,
    0x00180010U, 0x0000001CU, 0x006D0230U, 0x00180010U, 0x0000001DU, (u32)func_006D0150, 0x001800E0U,
    0x0000001BU, 0x00850140U, 0x00180010U, 0x0000001CU, 0x00850230U, 0x00180010U, 0x0000001DU, 0x00850150U,
    0x001800E0U, 0x0000001BU, 0x009D0140U, 0x00180010U, 0x0000001CU, 0x009D0230U, 0x00180010U, 0x0000001DU,
    0x009D0150U, 0x001800E0U, 0x0000001BU, 0x00B50140U, 0x00180010U, 0x0000001CU, 0x00B50230U, 0x00180010U,
    0x0000001DU, 0x00B50150U, 0x001800E0U, 0x0000001BU, 0x00CD0140U, 0x00180010U, 0x0000001CU, 0x00CD0230U,
    0x00180010U, 0x0000001DU, 0x00CD0150U, 0x001800E0U, 0x00000023U, 0x01330038U, 0x00140010U, 0x00000025U,
    0x01330048U, 0x001400E8U, 0x00000027U, 0x01460038U, 0x00130010U, 0x00000029U, 0x01460048U, 0x001300E8U,
    0x00000027U, 0x01590038U, 0x00130010U, 0x00000029U, 0x01590048U, 0x001300E8U, 0x0000002BU, 0x016C0038U,
    0x00130010U, 0x0000002DU, 0x016C0048U, 0x001300E8U, 0x0000002EU, 0x01330130U, 0x00140018U, 0x0000002FU,
    0x01460130U, 0x00130018U, 0x0000002FU, 0x01590130U, 0x00130018U, 0x00000030U, 0x016C0130U, 0x00130018U,
    0x00000025U, 0x01330148U, 0x001400E8U, 0x00000024U, 0x01330230U, 0x00140010U, 0x00000029U, 0x01460148U,
    0x001300E8U, 0x00000028U, 0x01460230U, 0x00130010U, 0x00000029U, 0x01590148U, 0x001300E8U, 0x00000028U,
    0x01590230U, 0x00130010U, 0x0000002DU, 0x016C0148U, 0x001300E8U, 0x0000002CU, 0x016C0230U, 0x00130010U,
    0x00000007U, 0x01900030U, 0x001000BFU, 0x00000008U, 0x01900100U, 0x00100046U, 0x00000005U, 0x001B0194U,
    0x00180060U, 0x0000000CU, 0x001A0204U, 0x00180011U, 0x0000000FU, 0x001A0204U, 0x00180023U, 0x00000000U,
    0x00000000U, 0x00000000U,
};

u32 D_006DA020[16] = {
    (u32)D_0070A8D0, (u32)D_0070A8D8, (u32)D_0070A8E0, (u32)D_0070A8E8, (u32)D_0070A8F0, (u32)D_0070A900,
    (u32)D_0070A910, (u32)D_0070A920, (u32)D_0070A940, (u32)D_0070A960, (u32)D_0070A980, (u32)D_0070A9A0,
    (u32)D_0070A9C0, (u32)D_0070A9E0, 0x00000000U, 0x00000000U,
};

u32 D_006DA350[8] = {
    (u32)D_0070ACC0, (u32)D_0070ACE0, (u32)D_0070AD00, (u32)D_0070AD20, (u32)D_0070AD40, (u32)D_0070AD60,
    (u32)D_0070AD80, (u32)D_0070ADA0,
};

u32 D_006DA370[12] = {
    (u32)D_0070ADC0, (u32)D_0070ACE0, (u32)D_0070ADE0, (u32)D_0070AE00, (u32)D_0070AE20, (u32)D_0070AE40,
    (u32)D_0070AE60, (u32)D_0070AE80, 0x00000000U, 0x42700000U, 0x00000000U, 0x42480000U,
};

u32 D_006DA5C0[4] = {
    (u32)D_006DA3C0, (u32)D_006DA430, (u32)D_006DA4B0, (u32)D_006DA530,
};

u32 D_006DA6E0[44] = {
    (u32)D_006DA5D0, (u32)D_006DA610, (u32)D_006DA690, 0x00000000U, 0x00000000U, 0x00000000U, 0x3DB2B884U,
    0x00000005U, 0xBD567770U, 0x00000008U, 0x3D567770U, 0x0000000BU, 0x00000000U, 0x0000000FU, 0x00000000U,
    0xFFFFFFFFU, 0x00000000U, 0x00000000U, 0x3D567770U, 0x00000004U, 0xBD7A365DU, 0x00000006U, 0x3C8EF998U,
    0x00000009U, 0xBC0EFBB1U, 0x0000000BU, 0x00000000U, 0x0000000FU, 0x00000000U, 0xFFFFFFFFU, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0xBCD67770U, 0x00000001U, 0xBC0EFBB1U, 0x00000002U, 0xBC8EF998U,
    0x00000003U, 0x00000000U, 0x00000006U, 0x00000000U, 0xFFFFFFFFU,
};

u32 D_006DC470[4] = {
    0x00000020U, 0x01320132U, 0x00000020U, 0x01330133U,
};

u32 D_006DDB30[264] = {
    (u32)Char_CheckStandActions, (u32)Char_ChooseActionTurningOnSpot,
    (u32)Char_ChooseActionTurningOnSpot, (u32)Char_ChooseActionWalking,
    (u32)Char_ChooseActionTurningWalking,
    (u32)Char_ChooseActionTurningWalking, (u32)Char_ChooseActionRunning,
    (u32)Char_ChooseActionTurningRunning,
    (u32)Char_ChooseActionTurningRunning, (u32)Char_ChooseActionBackingAway,
    (u32)Char_ChooseActionTurningBackingAway, (u32)Char_ChooseActionTurningBackingAway,
    (u32)Char_ChooseActionStep0C, (u32)Char_ChooseActionSteps0D0E,
    (u32)Char_ChooseActionSteps0D0E, (u32)Char_ChooseActionSteps0F1034,
    (u32)Char_ChooseActionSteps0F1034, (u32)route_actor_by_stick, (u32)func_0068F680,
    (u32)actor_action_one_ce2_f80_transition, (u32)actor_action_one_ce2_f80_transition,
    (u32)Char_ChooseActionQuickTurning,
    (u32)Char_CheckZonesInStep16,
    (u32)Char_StepAlwaysZero, (u32)Char_StepAlwaysZero,
    (u32)Char_CheckNothingInStep19, (u32)Char_CheckStep1AConfirm,
    (u32)Char_StepAlwaysZero, (u32)Char_TryZoneOrIdleAction,
    (u32)Char_CheckStep1DConfirm, (u32)Char_StepAlwaysZero,
    (u32)Char_StepAlwaysZero, (u32)Char_TryZoneOrIdleAction,
    (u32)Char_TryZoneOrIdleAction, (u32)Char_TryZoneOrIdleAction,
    (u32)Char_StepAlwaysZero,
    (u32)wait_for_item_action_confirmation,
    (u32)Char_TryZoneOrIdleAction, (u32)Char_StepAlwaysZero,
    (u32)Char_StepAlwaysZero, (u32)Char_StepAlwaysZero,
    (u32)Char_StepAlwaysZero, (u32)Char_StepAlwaysZero,
    (u32)Char_StepAlwaysZero, (u32)Char_CheckStep2CInterrupt, (u32)Char_StepAlwaysZero,
    (u32)Char_StepAlwaysZero, (u32)Char_TryZoneOrIdleAction,
    (u32)Char_StepAlwaysZero, (u32)Char_TryZoneOrIdleAction,
    (u32)Char_ChooseActionStopping, (u32)Char_StepAlwaysZero,
    (u32)Char_ChooseActionSteps0F1034, (u32)Char_StepAlwaysZero,
    (u32)Char_WaitForServerAnswer,
    (u32)Char_StepAlwaysZero, (u32)Char_TryZoneOrIdleAction,
    (u32)Char_CheckZonesInStep39,
    (u32)Char_CheckObstacleInStep3A,
    (u32)Char_StepAlwaysZero,
    (u32)check_player_zones_and_idle_005F7E80,
    (u32)Char_StepAlwaysZero, (u32)Char_CheckStepEndButton,
    (u32)Char_CheckStepEndButton, (u32)Char_CheckStepEndButton,
    (u32)Char_StepAlwaysZero, (u32)Char_StepAlwaysZero,
    (u32)Char_StepAlwaysZero, (u32)Char_StepAlwaysZero,
    (u32)Char_StepAlwaysZero, (u32)Char_CheckStandActions,
    (u32)actor_action_one_ce2_f80_transition, (u32)Char_StepAlwaysZero,
    (u32)Char_StepAlwaysZero,
    (u32)Char_PrioritizeControls,
    (u32)Char_ChooseActionReadyTurningOnSpot, (u32)Char_ChooseActionReadyTurningOnSpot,
    (u32)Char_ChooseActionReadyWalking, (u32)Char_ChooseActionReadyTurningWalking,
    (u32)Char_ChooseActionReadyTurningWalking, (u32)Char_ChooseActionReadyRunning,
    (u32)Char_ChooseActionReadyTurningRunning, (u32)Char_ChooseActionReadyTurningRunning,
    (u32)Char_ChooseActionReadyBackingAway, (u32)Char_ChooseActionReadyTurnBackAway,
    (u32)Char_ChooseActionReadyTurnBackAway, (u32)Char_StepAlwaysZero,
    (u32)Char_StepAlwaysZero, (u32)Char_StepAlwaysZero,
    (u32)Char_StepAlwaysZero,
    (u32)Char_StepClip101CRelease,
    (u32)Char_StepAlwaysZero, (u32)Char_StepAlwaysZero,
    (u32)Char_StepAlwaysZero, (u32)Char_StepAlwaysZero,
    (u32)Char_StepAlwaysZero,
    (u32)check_player_zones_and_idle_005F7CE0, (u32)func_005F7D60,
    (u32)actor_action_one_ce2_f80_transition, (u32)Char_StepAlwaysZero,
    (u32)Char_StepAlwaysZero, (u32)Char_StepAlwaysZero,
    (u32)Char_StepAlwaysZero, (u32)Char_StepAlwaysZero,
    (u32)Char_StepAlwaysZero, (u32)Char_StepAlwaysZero,
    (u32)Char_StepAlwaysZero, (u32)func_005F5520, (u32)func_005F5530,
    (u32)Player_SetButtonModeOrStartStep6E, (u32)func_005F55C0,
    (u32)func_005F55D0, (u32)func_005F55E0, (u32)func_005F5600, (u32)func_005F5600, (u32)func_005F5600,
    (u32)Player_CheckIdleActions, (u32)preempt_actor_control_chain,
    (u32)preempt_actor_control_chain,
    (u32)Player_CheckUpReleasedStep74,
    (u32)preempt_actor_control_chain_or_select, (u32)preempt_actor_control_chain_or_select,
    (u32)Player_CheckDownReleasedStep74,
    (u32)Player_CheckDownStep74Or7A,
    (u32)Player_CheckDownStep74Or7A, (u32)func_005F5CF0,
    (u32)func_005F5D00, (u32)seed_actor_cdd_and_edge_timer, (u32)func_005F5D60,
    (u32)Char_StepCddEdgeAction,
    (u32)Npc_StartStep81OnLeftReleased,
    (u32)Npc_StartStep81OnRightReleased, (u32)Char_StepAlwaysZero,
    (u32)Char_StepAlwaysZero, (u32)Char_StepAlwaysZero,
    (u32)Char_StepAlwaysZero, (u32)func_005F5FE0,
    (u32)Npc_StartStep8AWithoutUp, (u32)func_005F6040,
    (u32)Npc_StartStep8AWithoutUpViaAdapter, (u32)func_005F60A0,
    (u32)func_005F60B0, (u32)func_005F60C0, (u32)func_005F60C0, (u32)route_control_request,
    (u32)route_control_request, (u32)func_005F61B0, (u32)func_005F61B0, (u32)func_005F61B0,
    (u32)func_005F61B0, (u32)Char_StepAlwaysZero, (u32)Char_StepAlwaysZero,
    (u32)route_reciprocal_related_actor_control_states98_througha1_b5_dd_candidate,
    (u32)route_reciprocal_related_actor_control_states98_througha1_b5_dd_candidate,
    (u32)route_reciprocal_related_actor_control_states98_througha1_b5_dd_candidate,
    (u32)route_reciprocal_related_actor_control_states98_througha1_b5_dd_candidate,
    (u32)route_reciprocal_related_actor_control_states98_througha1_b5_dd_candidate,
    (u32)route_reciprocal_related_actor_control_states98_througha1_b5_dd_candidate,
    (u32)route_reciprocal_related_actor_control_states98_througha1_b5_dd_candidate,
    (u32)route_reciprocal_related_actor_control_states98_througha1_b5_dd_candidate,
    (u32)route_reciprocal_related_actor_control_states98_througha1_b5_dd_candidate,
    (u32)route_reciprocal_related_actor_control_states98_througha1_b5_dd_candidate,
    (u32)route_reciprocal_related_actor_control_states98_througha1_b5_dd_candidate,
    (u32)Actor_CheckReleaseFromLink, (u32)Actor_CheckReleaseFromLink, (u32)Actor_CheckReleaseFromLink,
    (u32)Actor_CheckReleaseFromLink, (u32)Actor_CheckReleaseFromLink, (u32)Actor_CheckReleaseFromLink,
    (u32)Actor_CheckReleaseFromLink, (u32)Actor_CheckReleaseFromLink, (u32)Actor_CheckReleaseFromLink,
    (u32)Actor_CheckReleaseFromLink, (u32)Actor_CheckReleaseFromLink,
    (u32)route_grid_slot_request_by_answer,
    (u32)Grid_SettleSharedPusher, (u32)func_005F7770,
    (u32)func_005F7780, (u32)Char_YieldSharedGrid, (u32)Char_StepAlwaysZero,
    (u32)Char_JoinSharedGridPush, (u32)route_reciprocal_related_actor_control_states98_througha1_b5_dd_candidate,
    (u32)roll_gauge_boost_or_reset, (u32)check_player_zones_and_idle_005F7CA0,
    (u32)check_player_zones_and_idle_005F7D20, (u32)func_00558920,
    (u32)Mash_InterruptToStepBC, (u32)Mash_EnterStepBC, (u32)func_00558A40,
    (u32)func_00558A50,
    (u32)choose_step_3_or_4_by_chance_or_frames,
    (u32)func_00558BE0, (u32)func_00558BF0, (u32)func_00558C00, (u32)func_00558C10,
    (u32)Player_WaitForHelpers, (u32)func_00558D00,
    (u32)Player_HeldUntilMashedOrHelped20, (u32)func_00558E50,
    (u32)func_00558E60, (u32)Player_HeldUntilMashedOrHelped60,
    (u32)func_00559000, (u32)func_00559010, (u32)Char_StepAlwaysZero,
    (u32)Char_StepAlwaysZero,
    (u32)Player_ReadControlsWhileWaiting,
    (u32)Char_StepAlwaysZero, (u32)Char_StepAlwaysZero,
    (u32)Player_StartStepCDOnLeftReleased,
    (u32)Player_StartStepCDOnRightReleased, (u32)Char_StepAlwaysZero,
    (u32)Char_StepAlwaysZero, (u32)Char_StepAlwaysZero,
    (u32)Char_StepAlwaysZero, (u32)Char_StepAlwaysZero,
    (u32)Player_GrabbedMash, (u32)Player_GrabbedBreakFree, (u32)func_0054E960,
    (u32)func_0054E970, (u32)Char_StepAlwaysZero, (u32)Char_StepAlwaysZero,
    (u32)route_reciprocal_related_actor_control_states98_througha1_b5_dd_candidate, (u32)func_005F5D10,
    (u32)func_0054E980, (u32)func_005F55F0, (u32)Always_Zero, 0x00000000U, 0x00000000U,
    0x00140001U, 0xFF1CFF11U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0xC1200000U, 0x41200000U, 0x41F00000U, 0x00000005U, 0x00000000U, 0xC1200000U, 0x00000000U,
    0x41F00000U, 0x00000013U, 0x00000000U, 0x00000000U, 0x00000000U, 0xBF800000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x428C0000U,
};

u32 D_006DE870[14] = {
    0x00500000U, 0xFFFFFF02U, 0x00000000U, 0x41200000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006DEC90[16] = {
    (u32)actor_dispatch_noop, (u32)Char_RunStep, (u32)Char_RunItemActionStep,
    (u32)Char_RunAction3Step, (u32)actor_dispatch_noop,
    (u32)Player_StepStruggle, (u32)actor_dispatch_noop, (u32)actor_dispatch_noop,
    (u32)actor_dispatch_noop, (u32)actor_dispatch_noop, (u32)actor_dispatch_noop, (u32)actor_dispatch_noop,
    (u32)actor_dispatch_noop, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006DF100[28] = {
    0x006465A0U, (u32)Char_StepAim, (u32)Char_StepFire, (u32)Char_StepStyleShot, (u32)Char_StepUseItem,
    (u32)Char_StepAimTurnNeg, (u32)Char_StepAimTurnPos, (u32)Char_StepShotEnd, (u32)Char_StepAimMotion,
    (u32)Char_StepAimBlend, (u32)Char_StepAimAtTarget, (u32)Char_StepShotFollowUp, (u32)Char_StepBurstFire,
    (u32)Char_StepMultiShot, (u32)Char_StepStyleShot,
    (u32)Player_Action2Steps0FAnd10,
    (u32)Player_Action2Steps0FAnd10, (u32)actor_action_two_step11,
    (u32)Char_StepStand, (u32)Char_StepStand, (u32)Char_PlayBlowAndFollowUp,
    (u32)Char_PlayMotionAndHoldGunLevel, (u32)Char_StepTilt,
    (u32)Char_PlayMotionThenStep10, (u32)Char_PlayMotionAndUseUpItem,
    (u32)Char_LevelGunAndPlayShort, (u32)Char_StepTiltTurn, (u32)Char_LevelGunAndPlay,
};

u32 D_006DF6E0[4] = {
    (u32)D_006DF6B0, (u32)D_006DF6C0, (u32)D_006DF6D0, 0x00000000U,
};

u32 D_006DFD20[10] = {
    0x00000000U, 0x00000000U, 0x41F00000U, 0x41F00000U, 0x00000015U, 0x00000000U, 0x00000000U, 0x00000000U,
    0xBF800000U, 0x00000000U,
};

u32 D_006DFD50[4] = {
    (u32)D_006DFD20, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006E0350[16] = {
    0xFFFF0001U, 0xFF150906U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006E0460[4] = {
    (u32)D_006E03D0, (u32)D_006E0410, 0x00000000U, 0x00000000U,
};

u32 D_006E04D0[4] = {
    (u32)D_006E0470, (u32)D_006E0490, (u32)D_006E04B0, 0x00000000U,
};

u32 D_006E2480[4] = {
    (u32)D_006E2410, 0x006E2410U, 0x006E2410U, 0x006E2410U,
};

u32 D_006E3810[16] = {
    0x00010004U, 0x00050006U, 0x00070000U, 0x0001000FU, 0x00000007U, 0x00040005U, 0x00060001U, 0x000F0001U,
    0x000F0006U, 0x00070004U, 0x00050001U, 0x00000001U, 0x00010005U, 0x00060007U, 0x0004000FU, 0x00010000U,
};

u32 D_006E3850[4] = {
    (u32)D_006E3750, (u32)D_006E3790, (u32)D_006E37D0, (u32)D_006E3810,
};

#define NOP (u32)Scr_Nop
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
    [SCR_OP_LOOP_BACK] = (u32)Scr_LoopBack,
    [SCR_OP_SKIP] = (u32)Scr_Skip,
    [SCR_OP_SLEEP] = (u32)Scr_Sleep,
    [SCR_OP_START_TIMER] = (u32)Scr_StartTimer,
    [SCR_OP_STOP_TIMER] = (u32)Scr_StopTimer,
    [SCR_OP_NEXT_ROUTINE] = (u32)Scr_NextRoutine,
    [SCR_OP_IF_EVENT_FLAG] = (u32)Scr_IfEventFlag,
    [9] = NOP,   /* 9: unused */
    [SCR_OP_LOOP_BACK_AND_YIELD] = (u32)Scr_LoopBackAndYield,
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
    [22] = (u32)Scr_CameraView,
    [SCR_OP_IF_CAMERA] = (u32)Scr_IfCamera,
    [24] = NOP, NOP, NOP, NOP, NOP, NOP, NOP, NOP,   /* 24-31: unused */
    [SCR_OP_SELECT_LIGHT_SET] = (u32)Scr_SelectLightSet,
    [33] = NOP, NOP,   /* 33-34: unused */
    [SCR_OP_LIGHT_ON] = (u32)Scr_LightOn,
    [SCR_OP_LIGHT_OFF] = (u32)Scr_LightOff,
    [SCR_OP_ALL_LIGHTS_ON] = (u32)Scr_AllLightsOn,
    [38] = NOP, NOP, NOP, NOP, NOP, NOP, NOP, NOP,   /* 38-45: unused */
    [46] = NOP, NOP,   /* 46-47: unused */
    [SCR_OP_RESTORE_ITEM] = (u32)Scr_RestoreItem,
    [SCR_OP_TAKE_ITEM] = (u32)Scr_TakeItem,
    [SCR_OP_SHOW_ITEM] = (u32)Scr_ShowItem,
    [SCR_OP_MAKE_ITEM_AREA] = (u32)Scr_PlaceItemAgain,
    [SCR_OP_IF_ITEM_TAKEN] = (u32)Scr_IfItemTaken,
    [SCR_OP_TAKE_ITEM_FROM_HOLDER] = (u32)Scr_ItemTakeFromHolder,
    [SCR_OP_IF_ITEM_COUNT] = (u32)Scr_IfItemCount,
    [SCR_OP_SET_ITEM_GLINT] = (u32)Scr_ItemPlaceGlint,
    [SCR_OP_GIVE_ITEM_TO_PLAYER] = (u32)Scr_GiveCharExtraItem,
    [SCR_OP_GIVE_ITEM_TO_CHARACTER] = (u32)Scr_GiveKindExtraItem,
    [SCR_OP_GIVE_ITEM_TO_NPC] = (u32)Scr_GiveEnemyExtraItem,
    [SCR_OP_SELECT_ITEM_BY_ID] = (u32)Scr_SelectItemById,
    [SCR_OP_SELECT_ITEM_BY_TYPE] = (u32)Scr_SelectItemByType,
    [SCR_OP_NPC_HOLD_ITEM] = (u32)script_op_select_npc_item,
    [62] = (u32)script_op_set_matching_resource_triplet,
    [63] = (u32)script_op_set_matching_resource_two,
    [SCR_OP_FLAG_WORD_SET] = (u32)Scr_FlagWordSet,
    [SCR_OP_FLAG_WORD_CLEAR] = (u32)Scr_FlagWordClear,
    [SCR_OP_FLAG_WORD_SET_TOLD] = (u32)Scr_FlagWordSetTold,
    [SCR_OP_FLAG_WORD_CLEAR_TOLD] = (u32)Scr_FlagWordClearTold,
    [68] = (u32)script_op_flag_value_adapter,
    [SCR_OP_SET_OPTION] = (u32)Scr_SetOption,
    [SCR_OP_CLAIM_REQUEST_OR_RELEASE] = (u32)Script_ClaimRequestOrRelease,
    [71] = (u32)script_op_condition_predicate_nonzero,
    [72] = (u32)script_op_condition_predicate_equals_one,
    [73] = (u32)script_op_condition_byte_flag_bank,
    [SCR_OP_SET_ZONE_FLAGS] = (u32)Scr_SetZoneFlags,
    [75] = (u32)script_op_set_type_one_packed_parameter,
    [SCR_OP_SHOW_MAP_LEVEL] = (u32)Script_ShowMapLevel,
    [77] = (u32)Script_IfGlobalMaskBit,
    [78] = NOP, NOP,   /* 78-79: unused */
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
    [SCR_OP_SET_ROOM_VARIANT] = (u32)Script_SetRoomVariant,
    [SCR_OP_ENABLE_KIND1_ZONES] = (u32)Script_EnableZone1,
    [SCR_OP_DISABLE_KIND1_ZONES] = (u32)Script_DisableZone1,
    [SCR_OP_ENABLE_DOOR_ZONES] = (u32)func_0065CE50,
    [SCR_OP_DISABLE_DOOR_ZONES] = (u32)func_0065CED0,
    [SCR_OP_SET_DOOR_LOCK] = (u32)Scr_SetDoorLock,
    [SCR_OP_END_SCENARIO] = (u32)script_op_publish_terminal_actor,
    [SCR_OP_KILL_PLAYER] = (u32)Script_ForcePlayerDead,
    [SCR_OP_MESSAGE] = (u32)Scr_Message,
    [99] = (u32)script_op_select_paired_control_action,
    [100] = (u32)script_op_set_all_actor_byte54d,
    [101] = (u32)script_op_store_global_byte_4b9d17,
    [102] = NOP, NOP,   /* 102-103: unused */
    [104] = (u32)script_op_queue_actor_type_control,
    [SCR_OP_BOOK_START_POINT] = (u32)script_op_queue_actor_control,
    [SCR_OP_CLEAR_START_POINTS] = (u32)Scr_ClearSceneSlots,
    [107] = (u32)script_op_raise_global_request_4bae30,
    [SCR_OP_BOOK_START_POINT_AND_REACT] = (u32)script_op_queue_actor_control_with_mode,
    [109] = NOP, NOP, NOP,   /* 109-111: unused */
    [SCR_OP_PLAY_MUSIC] = (u32)Scr_PlayMusic,
    [SCR_OP_STOP_STREAM] = (u32)script_op_call_1ae190_zero,
    [114] = (u32)Script_EnableZone9,
    [SCR_OP_PLAY_SOUND] = (u32)script_op_sound_with_optional_position,
    [SCR_OP_START_POSITIONAL_SOUND] = (u32)Script_PlaySoundAtPosition,
    [117] = NOP, NOP, NOP, NOP, NOP, NOP, NOP, NOP,   /* 117-124: unused */
    [125] = NOP,   /* 125: unused */
    [126] = (u32)script_op_set_record32_flag1,
    [127] = (u32)script_op_clear_record32_flag1,
    [SCR_OP_PLACE_NPC_MODEL] = (u32)Script_PlaceNpc,
    [SCR_OP_UNPLACE_NPC_MODEL] = (u32)script_op_object_release_and_notify,
    [130] = (u32)Scr_NpcAction,
    [131] = (u32)script_op_store_indexed_byte_4b9da0,
    [SCR_OP_REMAP_ABSENT_CHARACTERS] = (u32)Scr_RemapAbsentChars,
    [SCR_OP_ADD_ROOM_NPC] = (u32)Scr_AddRoomPair,
    [SCR_OP_REMOVE_NPC_MODEL_ALL_SCENARIOS] = (u32)script_op_remove_object_pairs_all_rows,
    [SCR_OP_REMOVE_NPC_MODEL] = (u32)script_op_remove_object_pairs_row,
    [SCR_OP_PLACE_NPC] = (u32)Scr_PlaceNpc,
    [137] = (u32)Scr_SetNpcPosition,
    [138] = (u32)Scr_NpcFindA,
    [139] = (u32)Scr_NpcFindB,
    [140] = (u32)Scr_NpcFindC,
    [141] = NOP, NOP, NOP,   /* 141-143: unused */
    [144] = (u32)Script_StartColorFade,
    [145] = (u32)script_op_store_global_word_49f784,
    [146] = (u32)script_op_create_actor_callback_task,
    [SCR_OP_NEW_MODEL_CALLBACK_TASK] = (u32)Scr_NewModelCallbackTask,
    [148] = (u32)script_op_create_linked_task_type_five,
    [SCR_OP_TRIGGER_ROOM_MODEL_TURN] = (u32)Scr_TriggerRoomModelTurn,
    [150] = NOP, NOP, NOP, NOP, NOP, NOP, NOP, NOP,   /* 150-157: unused */
    [158] = NOP, NOP,   /* 158-159: unused */
    [160] = (u32)Script_SetGlobalMaskBit,
    [161] = (u32)Script_ClearGlobalMaskBit,
    [162] = (u32)script_op_set_global_mask_all,
    [163] = (u32)script_op_clear_global_mask_all,
    [SCR_OP_SET_EXTENDED_FLAG_BIT] = (u32)script_op_set_extended_flag_bit,
    [SCR_OP_CLEAR_EXTENDED_FLAG_BIT] = (u32)script_op_clear_extended_flag_bit,
    [SCR_OP_START_EFFECT] = (u32)script_op_call_scene_parameter_577ab0,
    [167] = (u32)script_op_call_scene_parameter_577b00,
    [168] = (u32)script_op_set_scaled_parameters,
    [169] = NOP, NOP, NOP, NOP, NOP, NOP, NOP,   /* 169-175: unused */
    [SCR_OP_SHOW_ROOM_PART] = (u32)script_op_clear_actor_mapping_flag80,
    [SCR_OP_HIDE_ROOM_PART] = (u32)Scr_HideRoomPart,
    [178] = (u32)script_op_clear_alternate_actor_mapping,
    [179] = (u32)script_op_set_alternate_actor_mapping,
    [180] = (u32)script_op_adjust_actor_matrix,
    [181] = (u32)Scr_SetZoneSwitchValue,
    [182] = NOP,   /* 182: unused */
    [183] = (u32)script_op_condition_strided_plus4,
    [SCR_OP_IF_FLAG_WORD] = (u32)script_op_condition_strided_halfword,
    [185] = NOP, NOP, NOP, NOP, NOP, NOP, NOP,   /* 185-191: unused */
    [SCR_OP_ENABLE_GRID_PART] = (u32)Script_EnableGrid,
    [SCR_OP_DISABLE_GRID_PART] = (u32)Script_DisableGrid,
    [SCR_OP_IF_ROOM_PART] = (u32)script_op_condition_mapped_resource_type,
    [195] = (u32)script_op_if_mapped_item_present,
    [SCR_OP_MOVE_GRID_PART] = (u32)script_op_set_grid_object_pos,
    [SCR_OP_SET_ROOM_OBJECT_FLAG_10] = (u32)script_op_set_resource_flag10,
    [SCR_OP_CLEAR_ROOM_OBJECT_FLAG_10] = (u32)script_op_clear_resource_flag10,
    [SCR_OP_SET_ROOM_OBJECT_FLAG_20] = (u32)script_op_set_resource_flag20,
    [200] = NOP, NOP, NOP, NOP, NOP, NOP, NOP, NOP,   /* 200-207: unused */
    [SCR_OP_START_EVENT] = (u32)Scr_StartEvent,
    [SCR_OP_SETUP_EVENT] = (u32)Scr_SetupEvent,
    [210] = NOP, NOP, NOP, NOP, NOP, NOP, NOP, NOP,   /* 210-217: unused */
    [218] = NOP, NOP, NOP, NOP, NOP, NOP, NOP, NOP,   /* 218-225: unused */
    [226] = NOP,   /* 226: unused */
    [227] = (u32)Script_IfFlagMain,
    [SCR_OP_ELSE] = (u32)Scr_Else,
    [SCR_OP_END_IF] = (u32)Scr_EndIf,
    [SCR_OP_IF_GLOBAL_FLAG] = (u32)Scr_IfFlagB,
    [SCR_OP_SET_FLAG_BY_ZONE] = (u32)Scr_SetFlagByZone,
    [SCR_OP_SET_PLAYER_COUNTER] = (u32)script_op_store_session_counter,
    [233] = (u32)script_op_condition_use_counter,
    [SCR_OP_IF_CHARACTER_IN_GAME] = (u32)Scr_IfKindInGame,
    [SCR_OP_FLAG_IF_CHARACTER_IN] = (u32)script_op_set_flag_on_actor_pair_match,
    [SCR_OP_IF_EVENT_FLAG_ONLY] = (u32)Scr_IfFlagAB,
    [SCR_OP_IF_FLAG_PAIR] = (u32)Scr_IfFlagPair,
    [SCR_OP_IF_DIFFICULTY] = (u32)Scr_IfDifficulty,
    [239] = (u32)script_op_condition_byte_index_flag_bank,
    [SCR_OP_CLEAR_RENDER_MASK_BIT] = (u32)script_op_word_adapter_5dcb60,
    [SCR_OP_SET_RENDER_MASK_BIT] = (u32)script_op_word_adapter_5dcb90,
    [SCR_OP_SET_ROOM_COUNTER] = (u32)Scr_SetCounterByDifficulty,
    [243] = (u32)Script_SetDoorValueBySub,
    [SCR_OP_SET_FLAG_ROW_BIT] = (u32)script_op_set_strided_halfword_bank,
    [SCR_OP_CLEAR_FLAG_ROW_BIT] = (u32)Script_ClearRowBit,
    [246] = (u32)Script_EnableZoneD,
    [247] = (u32)script_op_store_global_halfword_49f788,
    [248] = NOP, NOP, NOP, NOP, NOP, NOP, NOP, NOP,   /* 248-255: unused */
    [SCR_OP_MAKE_CHARACTER_REACT] = (u32)script_op_queue_selected_actor_request,
    [SCR_OP_ENABLE_ZONES] = (u32)Script_EnableZoneByIds,
    [258] = (u32)Script_SetSharedControlByte,
    [259] = (u32)script_op_store_actor_byte54d,
    [SCR_OP_ARM_ZONES_OF_KIND] = (u32)script_op_enable_typed_linked_records,
    [SCR_OP_DISARM_ZONES_OF_KIND] = (u32)script_op_disable_typed_linked_records,
    [SCR_OP_SET_DOOR_STAND_POINT] = (u32)script_op_set_actor_target_transform,
    [263] = (u32)Script_SetZone4Value,
    [SCR_OP_CLOSE_MENUS] = (u32)script_op_set_selected_actor_flag400,
    [265] = (u32)script_op_queue_selected_actor_parameter,
    [266] = (u32)script_op_set_global_byte_4bae89_bit1,
    [267] = (u32)script_op_set_bounded_actor_flag80000,
    [268] = NOP, NOP, NOP, NOP,   /* 268-271: unused */
    [SCR_OP_SET_VAR] = (u32)Scr_SetVar,
    [SCR_OP_ADD_COUNTER] = (u32)script_op_add_counter_four,
    [SCR_OP_SUBTRACT_COUNTER] = (u32)script_op_subtract_counter_four,
    [SCR_OP_IF_COUNTER] = (u32)script_op_if_counter_unsigned_compare,
    [SCR_OP_CLEAR_VARS] = (u32)Scr_ClearVars,
    [277] = NOP, NOP, NOP, NOP, NOP, NOP, NOP, NOP,   /* 277-284: unused */
    [285] = NOP, NOP, NOP,   /* 285-287: unused */
    [SCR_OP_TIMER_ON] = (u32)Scr_TimerOn,
    [SCR_OP_TIMER_OFF] = (u32)Scr_TimerOff,
    [290] = (u32)script_op_change_global_byte,
    [291] = NOP, NOP, NOP, NOP, NOP, NOP, NOP, NOP,   /* 291-298: unused */
    [299] = NOP, NOP, NOP, NOP, NOP,   /* 299-303: unused */
    [304] = (u32)Scr_ArmZoneSlot,
    [305] = (u32)Scr_ArmZoneEffect,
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
    [SCR_OP_IF_NOBODY_OUT] = (u32)script_op_if_any_player_out_of_game,
    [SCR_OP_IF_PLAYER_COUNT] = (u32)Scr_IfPlayerCountInRoom,
    [340] = NOP,   /* 340: unused */
    [SCR_OP_IF_OUR_CHARACTER] = (u32)Scr_IfOurKind,
    [SCR_OP_IF_PLAYER_TEST] = (u32)Scr_IfPlayerTest,
    [SCR_OP_SET_FLAG_WHEN_IN_ZONE] = (u32)Scr_SetFlagWhenInZone,
    [344] = (u32)Scr_IfRoomOwner,
    [345] = (u32)script_op_condition_selected_actor,
    [346] = NOP, NOP, NOP, NOP, NOP, NOP,   /* 346-351: unused */
    [352] = (u32)Scr_ArmType33Enemies,
    [353] = (u32)script_op_disarm_type33_records,
    [354] = (u32)script_op_set_armed_type33_toggle,
    [355] = (u32)script_op_arm_type35_records,
    [SCR_OP_SET_ENEMY_GROUP_GONE] = (u32)Scr_SetEnemyGroupGone,
    [SCR_OP_BRING_BACK_ENEMY_GROUP] = (u32)Scr_ReleaseEnemyGroup,
    [358] = (u32)script_op_three_byte_adapter_5a8f40,
    [SCR_OP_SET_FLAG_WHEN_ENEMIES_IN_ZONE] = (u32)Scr_SetFlagWhenEnemiesInZone,
    [360] = (u32)script_op_update_record_transform,
    [361] = (u32)ScriptOp_MoveEnemySetToPlayer,
    [362] = NOP, NOP, NOP, NOP, NOP, NOP,   /* 362-367: unused */
    [SCR_OP_SET_ITEM_COUNT] = (u32)script_op_set_item_count_capped,
    [369] = (u32)script_op_resource_signed_byte_adapter,
    [SCR_OP_FLAG_IF_HOLDING_ITEM] = (u32)Scr_SetFlagIfHasItem,
    [371] = (u32)Scr_GiveCindyExtraItems,
    [372] = (u32)Script_PutBackItem,
    [373] = NOP, NOP, NOP, NOP, NOP, NOP, NOP, NOP,   /* 373-380: unused */
    [381] = NOP, NOP, NOP,   /* 381-383: unused */
    [SCR_OP_IF_PLAY_MODE] = (u32)Scr_IfOffline,
    [385] = NOP, NOP, NOP, NOP, NOP, NOP, NOP, NOP,   /* 385-392: unused */
    [393] = NOP, NOP, NOP, NOP, NOP, NOP, NOP,   /* 393-399: unused */
    [400] = (u32)script_op_file1_return_only,
    [401] = (u32)script_op_call_1b3c40,
    [402] = (u32)script_op_secondary_noop_192,
    [403] = (u32)Script_InvalidateRegistryOwnership,
    [404] = NOP, NOP, NOP, NOP, NOP, NOP, NOP, NOP,   /* 404-411: unused */
    [412] = NOP, NOP, NOP, NOP, NOP, NOP, NOP, NOP,   /* 412-419: unused */
    [420] = NOP, NOP, NOP, NOP, NOP, NOP, NOP, NOP,   /* 420-427: unused */
    [428] = NOP, NOP, NOP, NOP,   /* 428-431: unused */
};

void (*D_006E57F0[4])() = {
    Grid_UpdateActor, Grid_UpdateActor, Grid_UpdateActor, Grid_UpdateActor,
};

u32 D_006E72E0[12] = {
    (u32)D_006E6EF0, (u32)D_006E6F40, (u32)D_006E6F90, (u32)D_006E6FE0, (u32)D_006E7030, (u32)D_006E7080,
    (u32)D_006E70D0, (u32)D_006E7120, (u32)D_006E7170, (u32)D_006E71C0, 0x00000000U, 0x00000000U,
};

u32 D_006E7690[12] = {
    (u32)D_006E7310, (u32)D_006E7360, (u32)D_006E73B0, (u32)D_006E7400, (u32)D_006E7450, (u32)D_006E74A0,
    (u32)D_006E74F0, (u32)D_006E7540, (u32)D_006E7590, (u32)D_006E75E0, 0x00000000U, 0x00000000U,
};

u32 D_006E7C30[8] = {
    (u32)D_006D8820, (u32)D_006D68D0, (u32)D_006D6990, (u32)D_006D6A50, (u32)D_006D6B10, (u32)D_006D8A30,
    (u32)D_006D6BD0, (u32)D_006D6C90,
};

u32 D_006E7C50[8] = {
    (u32)D_006D87F0, (u32)D_006D87F0, (u32)D_006D87F0, (u32)D_006D87F0, (u32)D_006D87F0, (u32)D_006D8A00,
    (u32)D_006D8A00, (u32)D_006D8A00,
};

u32 D_006E7C70[8] = {
    (u32)D_006D86C0, (u32)D_006D68C0, (u32)D_006D6980, (u32)D_006D6A40, (u32)D_006D6B00, (u32)D_006D88D0,
    (u32)D_006D6BC0, (u32)D_006D6C80,
};

u32 D_006EEE60[128] = {
    (u32)D_006EEDA0, (u32)D_006EEDA0, (u32)D_006EEDB0, (u32)D_006EEDB0, 0x00000000U, 0x00000000U,
    (u32)D_006EEE30, (u32)D_006EEE20, (u32)D_006EEDC0, (u32)D_006EEE10, (u32)D_006EEDD0, (u32)D_006EEDF0,
    (u32)D_006EEDA0, (u32)D_006EEDA0, (u32)D_006EEE60, 0x0023AF70U, 0x0023AF78U, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000021U, 0x3DE10300U, 0x00000022U, 0x3EDAD8C3U,
    0x00000023U, 0x3F6F4470U, 0x00000024U, 0x3FCE847BU, 0x00000025U, 0x401C868CU, 0x00000026U, 0x405A7629U,
    0x00000027U, 0x408FF492U, 0x00000028U, 0x40B5DBD1U, 0x00000029U, 0x40DE5CD7U, 0x0000002AU, 0x411A6E38U,
    0x0000002CU, 0x4173D198U, 0x00000030U, 0x41848A82U, 0x00000031U, 0x418EAAC3U, 0x00000032U, 0x41982494U,
    0x00000033U, 0x41A0D2F2U, 0x00000034U, 0x41A890E5U, 0x00000035U, 0x41AF3972U, 0x00000036U, 0x41B4A796U,
    0x00000037U, 0x41B8B655U, 0x00000038U, 0x41BB40B8U, 0x00000039U, 0x41BC21B6U, 0x0000003AU, 0x00000000U,
    0xFFFFFFFFU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000021U, 0x3DE10300U, 0x00000022U, 0x3EDAD8C3U,
    0x00000023U, 0x3F6F4470U, 0x00000024U, 0x3FCE847BU, 0x00000025U, 0x401C868CU, 0x00000026U, 0x405A7629U,
    0x00000027U, 0x408FF492U, 0x00000028U, 0x40B5DBD1U, 0x00000029U, 0x40DE5CD7U, 0x0000002AU, 0x411A6E38U,
    0x0000002CU, 0x4173D198U, 0x00000030U, 0x41848A82U, 0x00000031U, 0x418EAAC3U, 0x00000032U, 0x41982494U,
    0x00000033U, 0x41A0D2F2U, 0x00000034U, 0x41A890E5U, 0x00000035U, 0x41AF3972U, 0x00000036U, 0x41B4A796U,
    0x00000037U, 0x41B8B655U, 0x00000038U, 0x41BB40B8U, 0x00000039U, 0x41BC21B6U, 0x0000003AU, 0x00000000U,
    0xFFFFFFFFU, 0x0000000DU, 0x00000028U, 0x00000000U, 0xFFFFFFFFU, 0x00000052U, 0x00000028U, 0x00000000U,
    0xFFFFFFFFU, 0x00000054U, 0x00000028U, 0x00000000U, 0xFFFFFFFFU,
};

u32 D_006EF7D0[12] = {
    0x0048003CU, 0x001E0010U, 0x005C0048U, 0x002A001EU, (u32)D_0070005C, 0x0036002AU, 0x00860070U,
    0x00440036U, 0x008C0086U, 0x00200010U, 0x00000000U, 0x00000000U,
};

u32 D_006EF880[12] = {
    0x00400030U, 0x0022001AU, (u32)func_00540040, 0x00360030U, 0x005C0054U, 0x00380034U, 0x006C005CU,
    0x003A0036U, 0x0080006CU, 0x0046003AU, 0x00000000U, 0x00000000U,
};

u32 D_006EF8F0[16] = {
    (u32)D_006EF7D0, 0x0000000AU, (u32)D_006EF800, 0x0000000AU, (u32)D_006EF830, 0x00000008U,
    (u32)D_006EF850, 0x0000000AU, (u32)D_006EF880, 0x0000000AU, (u32)D_006EF8B0, 0x00000008U,
    (u32)D_006EF8D0, 0x00000008U, 0x00000000U, 0x00000000U,
};

u32 D_006EF930[8] = {
    0x001E0010U, 0x0048003CU, 0x002A001EU, 0x005C0048U, 0x0036002AU, (u32)D_0070005C, 0x00440036U,
    0x00860070U,
};

u32 D_006EF9B0[12] = {
    0x0022001AU, 0x00400030U, 0x00360030U, (u32)func_00540040, 0x00380034U, 0x005C0054U, 0x003A0036U,
    0x006C005CU, 0x0046003AU, 0x0080006CU, 0x00000000U, 0x00000000U,
};

u32 D_006EFA20[16] = {
    (u32)D_006EF930, 0x00000008U, (u32)D_006EF950, 0x00000008U, (u32)D_006EF970, 0x00000008U,
    (u32)D_006EF990, 0x00000008U, (u32)D_006EF9B0, 0x0000000AU, (u32)D_006EF9E0, 0x00000008U,
    (u32)D_006EFA00, 0x00000006U, 0x00000000U, 0x00000000U,
};

u32 D_006EFA60[16] = {
    0x00000000U, (u32)D_006EF8F0, 0x00000000U, 0x00000000U, (u32)D_006EFA20, 0x00000000U, 0x00000000U,
    0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U,
    0x00000000U,
};

u32 D_006F1980[4] = {
    (u32)D_006F1990, (u32)D_006F1D40, (u32)D_006F2110, (u32)D_006F21B0,
};

u32 D_006FD420[12] = {
    0x06050A05U, 0x08050705U, 0x000000FFU, 0x00000000U, 0x0023B0F8U, 0x0023B100U, (u32)D_006FD420,
    0x0023B108U, 0x0023B110U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006FD530[12] = {
    (u32)D_006FD4E0, (u32)D_006FD4F8, 0x0023B158U, (u32)D_006FD508, (u32)D_006FD518, 0x0023B160U,
    0x3A363836U, 0x37363A39U, 0x000000FFU, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_006FD560[4] = {
    0x00000000U, 0x0023B150U, (u32)D_006FD530, 0x0023B170U,
};

u32 D_006FD570[44] = {
    (u32)D_007204B0, 0x0023B118U, (u32)D_007204B0, (u32)D_007204B0, (u32)D_007204B0, (u32)D_007204B0,
    (u32)D_006FD450, (u32)D_007204B0, (u32)D_007204B0, (u32)D_007204B0, (u32)D_007204B0, (u32)D_007204B0,
    (u32)D_007204B0, (u32)D_007204B0, (u32)D_007204B0, (u32)D_007204B0, (u32)D_007204B0, (u32)D_007204B0,
    (u32)D_007204B0, (u32)D_007204B0, (u32)D_007204B0, (u32)D_007204B0, (u32)D_007204B0, (u32)D_007204B0,
    (u32)D_007204B0, (u32)D_007204B0, (u32)D_007204B0, (u32)D_007204B0, (u32)D_007204B0, (u32)D_007204B0,
    (u32)D_007204B0, (u32)D_007204B0, (u32)D_007204B0, (u32)D_007204B0, (u32)D_007204B0, (u32)D_006FD4A0,
    (u32)D_007204B0, (u32)D_007204B0, (u32)D_007204B0, (u32)D_007204B0, (u32)D_007204B0, (u32)D_006FD560,
    (u32)D_007204B0, (u32)D_007204B0,
};

u32 D_006FF060[60] = {
    0x0000007EU, (u32)D_00700078, 0x00180018U, 0x0100007EU, (u32)D_007001F0, 0x00180018U, 0x0000007FU,
    0x01480078U, 0x00180018U, 0x0100007FU, 0x014801F0U, 0x00180018U, 0x00000080U, 0x00730090U, 0x00EA0160U,
    0x00000080U, 0x0088007DU, 0x00C00013U, 0x00000080U, 0x008801F0U, 0x00C00013U, 0x00000079U,
    (u32)D_00700078, 0x00180018U, 0x01000079U, (u32)D_007001F0, 0x00180018U, 0x0000007AU, 0x01480078U,
    0x00180018U, 0x0100007AU, 0x014801F0U, 0x00180018U, 0x0000007CU, (u32)D_00700090, 0x00080160U,
    0x0000007BU, 0x00880078U, 0x00400008U, 0x0000007BU, 0x00C80078U, 0x00400008U, 0x0000007BU, 0x01080078U,
    0x00400008U, 0x0100007BU, 0x00880200U, 0x00400008U, 0x0100007BU, 0x00C80200U, 0x00400008U, 0x0100007BU,
    0x01080200U, 0x00400008U, 0x0000007DU, 0x01580090U, 0x00080160U, 0x0000FFFFU, 0x00000000U, 0x00000000U,
};

u32 D_006FF4D0[8] = {
    (u32)D_0070D8A0, (u32)D_0070D8B8, (u32)D_0070D8D0, (u32)D_0070D8E8, (u32)D_0070D900, (u32)D_0070D910,
    (u32)D_0070D910, (u32)D_0070D920,
};

u32 D_006FF530[4] = {
    (u32)D_0070D928, (u32)D_0070D940, (u32)D_0070D958, 0x00000000U,
};

u32 D_006FFE90[8] = {
    (u32)D_0070DE10, (u32)D_0070DE30, (u32)D_0070DE50, (u32)D_0070DE70, (u32)D_0070DE90, 0x00000000U,
    0x00000000U, 0x00000000U,
};

u32 D_006FFEB0[8] = {
    (u32)func_005C2370,
    (u32)Char_StartItemStep2F,
    (u32)handle_selected_resource_self_or_near_actor_use_with_slot_cleanup_candidate,
    (u32)Char_DrawItemForUse,
    (u32)handle_selected_resource_pair_immediate_recipe_or_deferred_action_and_cleanup_candidate,
    (u32)ItemAction_ShowText,
    (u32)sequence_selected_resource_disassociation_request_reply_and_action_two_five_candidate, 0x00000000U,
};

u32 D_00707E80[4] = {
    (u32)D_00707E50, (u32)D_00707E60, (u32)D_00707E70, 0x00000000U,
};

/* The same table for the per-player run (single play: Script_RunForAllPlayers runs thread 1 once as each player): each
   row is a handler and the NetOp skip flags, which say for which run the instruction is skipped (SKIP_OTHERS:
   running as another player; SKIP_GUESTS: players 2 and up; SKIP_SELF: running as ourselves). */
u32 gScriptOpHandlersPerPlayer[864] = {
    ROW(SCR_OP_NOP, NOP, 0),
    ROW(SCR_OP_LOOP_START, (u32)Scr_LoopStart, 0),
    ROW(SCR_OP_LOOP_BACK, (u32)Scr_LoopBack, 0),
    ROW(SCR_OP_SKIP, (u32)Scr_Skip, 0),
    ROW(SCR_OP_SLEEP, (u32)Scr_Sleep, 0),
    ROW(SCR_OP_START_TIMER, NOP, 0),
    ROW(SCR_OP_STOP_TIMER, NOP, 0),
    ROW(SCR_OP_NEXT_ROUTINE, (u32)Scr_NextRoutine, 0),
    ROW(SCR_OP_IF_EVENT_FLAG, (u32)Scr_IfEventFlag, 0),
    ROW(9, NOP, 0),
    ROW(SCR_OP_LOOP_BACK_AND_YIELD, (u32)Scr_LoopBackAndYield, 0),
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
    ROW(22, (u32)Scr_CameraView, SKIP_ALL),
    ROW(SCR_OP_IF_CAMERA, (u32)Scr_IfCamera, SKIP_OTHERS | SKIP_SELF),
    ROW(24, NOP, 0),
    ROW(25, NOP, 0),
    ROW(26, NOP, 0),
    ROW(27, NOP, 0),
    ROW(28, NOP, 0),
    ROW(29, NOP, 0),
    ROW(30, NOP, 0),
    ROW(31, NOP, 0),
    ROW(SCR_OP_SELECT_LIGHT_SET, (u32)Scr_SelectLightSet, SKIP_ALL),
    ROW(33, NOP, 0),
    ROW(34, NOP, 0),
    ROW(SCR_OP_LIGHT_ON, (u32)Scr_LightOn, SKIP_ALL),
    ROW(SCR_OP_LIGHT_OFF, (u32)Scr_LightOff, SKIP_ALL),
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
    ROW(SCR_OP_RESTORE_ITEM, (u32)Scr_RestoreItem, SKIP_ALL),
    ROW(SCR_OP_TAKE_ITEM, (u32)Scr_TakeItem, SKIP_ALL),
    ROW(SCR_OP_SHOW_ITEM, (u32)Scr_ShowItem, SKIP_ALL),
    ROW(SCR_OP_MAKE_ITEM_AREA, (u32)Scr_PlaceItemAgain, SKIP_ALL),
    ROW(SCR_OP_IF_ITEM_TAKEN, (u32)Scr_IfItemTaken, SKIP_ALL),
    ROW(SCR_OP_TAKE_ITEM_FROM_HOLDER, (u32)Scr_ItemTakeFromHolder, SKIP_ALL),
    ROW(SCR_OP_IF_ITEM_COUNT, (u32)Scr_IfItemCount, SKIP_ALL),
    ROW(SCR_OP_SET_ITEM_GLINT, (u32)Scr_ItemPlaceGlint, SKIP_ALL),
    ROW(SCR_OP_GIVE_ITEM_TO_PLAYER, (u32)Scr_GiveCharExtraItem, SKIP_ALL),
    ROW(SCR_OP_GIVE_ITEM_TO_CHARACTER, (u32)Scr_GiveKindExtraItem, SKIP_ALL),
    ROW(SCR_OP_GIVE_ITEM_TO_NPC, (u32)Scr_GiveEnemyExtraItem, SKIP_ALL),
    ROW(SCR_OP_SELECT_ITEM_BY_ID, (u32)Scr_SelectItemById, SKIP_ALL),
    ROW(SCR_OP_SELECT_ITEM_BY_TYPE, (u32)Scr_SelectItemByType, SKIP_ALL),
    ROW(SCR_OP_NPC_HOLD_ITEM, (u32)script_op_select_npc_item, SKIP_ALL),
    ROW(62, (u32)script_op_set_matching_resource_triplet, SKIP_ALL),
    ROW(63, (u32)script_op_set_matching_resource_two, SKIP_ALL),
    ROW(SCR_OP_FLAG_WORD_SET, (u32)Scr_FlagWordSet, SKIP_GUESTS),
    ROW(SCR_OP_FLAG_WORD_CLEAR, (u32)Scr_FlagWordClear, SKIP_GUESTS),
    ROW(SCR_OP_FLAG_WORD_SET_TOLD, (u32)Scr_FlagWordSetTold, SKIP_GUESTS),
    ROW(SCR_OP_FLAG_WORD_CLEAR_TOLD, (u32)Scr_FlagWordClearTold, SKIP_GUESTS),
    ROW(68, (u32)script_op_flag_value_adapter, SKIP_GUESTS),
    ROW(SCR_OP_SET_OPTION, (u32)Scr_SetOption, SKIP_ALL),
    ROW(SCR_OP_CLAIM_REQUEST_OR_RELEASE, (u32)Script_ClaimRequestOrRelease, SKIP_ALL),
    ROW(71, (u32)script_op_condition_predicate_nonzero, SKIP_ALL),
    ROW(72, (u32)script_op_condition_predicate_equals_one, SKIP_ALL),
    ROW(73, (u32)script_op_condition_byte_flag_bank, SKIP_ALL),
    ROW(SCR_OP_SET_ZONE_FLAGS, (u32)Scr_SetZoneFlags, SKIP_ALL),
    ROW(75, (u32)script_op_set_type_one_packed_parameter, SKIP_ALL),
    ROW(SCR_OP_SHOW_MAP_LEVEL, (u32)Script_ShowMapLevel, SKIP_GUESTS),
    ROW(77, (u32)Script_IfGlobalMaskBit, SKIP_GUESTS),
    ROW(78, NOP, 0),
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
    ROW(SCR_OP_END_SCENARIO, (u32)script_op_publish_terminal_actor, SKIP_GUESTS),
    ROW(SCR_OP_KILL_PLAYER, (u32)Script_ForcePlayerDead, SKIP_GUESTS),
    ROW(SCR_OP_MESSAGE, (u32)Scr_Message, SKIP_GUESTS),
    ROW(99, (u32)script_op_select_paired_control_action, SKIP_GUESTS),
    ROW(100, (u32)script_op_set_all_actor_byte54d, SKIP_GUESTS),
    ROW(101, (u32)script_op_store_global_byte_4b9d17, SKIP_GUESTS),
    ROW(102, NOP, 0),
    ROW(103, NOP, 0),
    ROW(104, (u32)script_op_queue_actor_type_control, SKIP_GUESTS),
    ROW(SCR_OP_BOOK_START_POINT, (u32)script_op_queue_actor_control, SKIP_GUESTS),
    ROW(SCR_OP_CLEAR_START_POINTS, (u32)Scr_ClearSceneSlots, SKIP_GUESTS),
    ROW(107, (u32)script_op_raise_global_request_4bae30, SKIP_GUESTS),
    ROW(SCR_OP_BOOK_START_POINT_AND_REACT, (u32)script_op_queue_actor_control_with_mode, SKIP_ALL),
    ROW(109, NOP, 0),
    ROW(110, NOP, 0),
    ROW(111, NOP, 0),
    ROW(SCR_OP_PLAY_MUSIC, (u32)Scr_PlayMusic, SKIP_ALL),
    ROW(SCR_OP_STOP_STREAM, (u32)script_op_call_1ae190_zero, SKIP_ALL),
    ROW(114, (u32)Script_EnableZone9, SKIP_ALL),
    ROW(SCR_OP_PLAY_SOUND, (u32)script_op_sound_with_optional_position, SKIP_ALL),
    ROW(SCR_OP_START_POSITIONAL_SOUND, (u32)Script_PlaySoundAtPosition, SKIP_ALL),
    ROW(117, NOP, 0),
    ROW(118, NOP, 0),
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
    ROW(131, (u32)script_op_store_indexed_byte_4b9da0, SKIP_ALL),
    ROW(SCR_OP_REMAP_ABSENT_CHARACTERS, (u32)Scr_RemapAbsentChars, SKIP_ALL),
    ROW(SCR_OP_ADD_ROOM_NPC, (u32)Scr_AddRoomPair, SKIP_ALL),
    ROW(SCR_OP_REMOVE_NPC_MODEL_ALL_SCENARIOS, (u32)script_op_remove_object_pairs_all_rows, SKIP_ALL),
    ROW(SCR_OP_REMOVE_NPC_MODEL, (u32)script_op_remove_object_pairs_row, SKIP_ALL),
    ROW(SCR_OP_PLACE_NPC, (u32)Scr_PlaceNpc, SKIP_ALL),
    ROW(137, (u32)Scr_SetNpcPosition, SKIP_ALL),
    ROW(138, (u32)Scr_NpcFindA, SKIP_ALL),
    ROW(139, (u32)Scr_NpcFindB, SKIP_ALL),
    ROW(140, (u32)Scr_NpcFindC, SKIP_ALL),
    ROW(141, NOP, 0),
    ROW(142, NOP, 0),
    ROW(143, NOP, 0),
    ROW(144, (u32)Script_StartColorFade, SKIP_ALL),
    ROW(145, (u32)script_op_store_global_word_49f784, SKIP_ALL),
    ROW(146, (u32)script_op_create_actor_callback_task, SKIP_ALL),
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
    ROW(SCR_OP_SET_EXTENDED_FLAG_BIT, (u32)script_op_set_extended_flag_bit, SKIP_ALL),
    ROW(SCR_OP_CLEAR_EXTENDED_FLAG_BIT, (u32)script_op_clear_extended_flag_bit, SKIP_ALL),
    ROW(SCR_OP_START_EFFECT, (u32)script_op_call_scene_parameter_577ab0, SKIP_ALL),
    ROW(167, (u32)script_op_call_scene_parameter_577b00, SKIP_ALL),
    ROW(168, (u32)script_op_set_scaled_parameters, SKIP_ALL),
    ROW(169, NOP, 0),
    ROW(170, NOP, 0),
    ROW(171, NOP, 0),
    ROW(172, NOP, 0),
    ROW(173, NOP, 0),
    ROW(174, NOP, 0),
    ROW(175, NOP, 0),
    ROW(SCR_OP_SHOW_ROOM_PART, (u32)script_op_clear_actor_mapping_flag80, SKIP_ALL),
    ROW(SCR_OP_HIDE_ROOM_PART, (u32)Scr_HideRoomPart, SKIP_ALL),
    ROW(178, (u32)script_op_clear_alternate_actor_mapping, SKIP_ALL),
    ROW(179, (u32)script_op_set_alternate_actor_mapping, SKIP_ALL),
    ROW(180, (u32)script_op_adjust_actor_matrix, SKIP_ALL),
    ROW(181, (u32)Scr_SetZoneSwitchValue, SKIP_ALL),
    ROW(182, NOP, 0),
    ROW(183, (u32)script_op_condition_strided_plus4, SKIP_ALL),
    ROW(SCR_OP_IF_FLAG_WORD, (u32)script_op_condition_strided_halfword, SKIP_ALL),
    ROW(185, NOP, 0),
    ROW(186, NOP, 0),
    ROW(187, NOP, 0),
    ROW(188, NOP, 0),
    ROW(189, NOP, 0),
    ROW(190, NOP, 0),
    ROW(191, NOP, 0),
    ROW(SCR_OP_ENABLE_GRID_PART, (u32)Script_EnableGrid, SKIP_ALL),
    ROW(SCR_OP_DISABLE_GRID_PART, (u32)Script_DisableGrid, SKIP_ALL),
    ROW(SCR_OP_IF_ROOM_PART, (u32)script_op_condition_mapped_resource_type, SKIP_ALL),
    ROW(195, (u32)script_op_if_mapped_item_present, SKIP_ALL),
    ROW(SCR_OP_MOVE_GRID_PART, (u32)script_op_set_grid_object_pos, SKIP_ALL),
    ROW(SCR_OP_SET_ROOM_OBJECT_FLAG_10, (u32)script_op_set_resource_flag10, SKIP_ALL),
    ROW(SCR_OP_CLEAR_ROOM_OBJECT_FLAG_10, (u32)script_op_clear_resource_flag10, SKIP_ALL),
    ROW(SCR_OP_SET_ROOM_OBJECT_FLAG_20, (u32)script_op_set_resource_flag20, SKIP_ALL),
    ROW(200, NOP, 0),
    ROW(201, NOP, 0),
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
    ROW(SCR_OP_END_IF, (u32)Scr_EndIf, 0),
    ROW(SCR_OP_IF_GLOBAL_FLAG, (u32)Scr_IfFlagB, 0),
    ROW(SCR_OP_SET_FLAG_BY_ZONE, (u32)Scr_SetFlagByZone, SKIP_OTHERS | SKIP_SELF),
    ROW(SCR_OP_SET_PLAYER_COUNTER, (u32)script_op_store_session_counter, 0),
    ROW(233, (u32)script_op_condition_use_counter, 0),
    ROW(SCR_OP_IF_CHARACTER_IN_GAME, (u32)Scr_IfKindInGame, 0),
    ROW(SCR_OP_FLAG_IF_CHARACTER_IN, (u32)script_op_set_flag_on_actor_pair_match, 0),
    ROW(SCR_OP_IF_EVENT_FLAG_ONLY, (u32)Scr_IfFlagAB, 0),
    ROW(SCR_OP_IF_FLAG_PAIR, (u32)script_op_ed_condition_first_flag, 0),
    ROW(SCR_OP_IF_DIFFICULTY, (u32)Scr_IfDifficulty, 0),
    ROW(239, (u32)script_op_ef_condition_second_context, 0),
    ROW(SCR_OP_CLEAR_RENDER_MASK_BIT, (u32)script_op_f0_clear_room_mask_byte, SKIP_GUESTS),
    ROW(SCR_OP_SET_RENDER_MASK_BIT, (u32)script_op_f1_set_room_mask_byte, SKIP_GUESTS),
    ROW(SCR_OP_SET_ROOM_COUNTER, (u32)Scr_SetCounterByDifficulty, SKIP_GUESTS),
    ROW(243, (u32)script_op_f3_set_scene_half_66, SKIP_GUESTS),
    ROW(SCR_OP_SET_FLAG_ROW_BIT, (u32)script_op_set_strided_halfword_bank, SKIP_GUESTS),
    ROW(SCR_OP_CLEAR_FLAG_ROW_BIT, (u32)Script_ClearRowBit, SKIP_GUESTS),
    ROW(246, (u32)script_op_f6_activate_category_d_scene, SKIP_GUESTS),
    ROW(247, (u32)script_op_store_global_halfword_49f788, SKIP_ALL),
    ROW(248, NOP, 0),
    ROW(249, NOP, 0),
    ROW(250, NOP, 0),
    ROW(251, NOP, 0),
    ROW(252, NOP, 0),
    ROW(253, NOP, 0),
    ROW(254, NOP, 0),
    ROW(255, NOP, 0),
    ROW(SCR_OP_MAKE_CHARACTER_REACT, (u32)script_op_queue_selected_actor_request, SKIP_OTHERS | SKIP_SELF),
    ROW(SCR_OP_ENABLE_ZONES, (u32)Script_EnableZoneByIds, SKIP_ALL),
    ROW(258, (u32)Script_SetSharedControlByte, SKIP_ALL),
    ROW(259, (u32)script_op_store_actor_byte54d, SKIP_ALL),
    ROW(SCR_OP_ARM_ZONES_OF_KIND, (u32)ScrOnline_ArmZones, SKIP_GUESTS),
    ROW(SCR_OP_DISARM_ZONES_OF_KIND, (u32)ScrOnline_DisarmZones, SKIP_GUESTS),
    ROW(SCR_OP_SET_DOOR_STAND_POINT, (u32)script_op_set_actor_target_transform, 0),
    ROW(263, (u32)Script_SetZone4Value, SKIP_ALL),
    ROW(SCR_OP_CLOSE_MENUS, (u32)script_op_set_selected_actor_flag400, SKIP_ALL),
    ROW(265, (u32)script_op_queue_selected_actor_parameter, SKIP_OTHERS | SKIP_SELF),
    ROW(266, (u32)script_op_set_global_byte_4bae89_bit1, SKIP_ALL),
    ROW(267, (u32)script_op_set_bounded_actor_flag80000, 0),
    ROW(268, NOP, 0),
    ROW(269, NOP, 0),
    ROW(270, NOP, 0),
    ROW(271, NOP, 0),
    ROW(SCR_OP_SET_VAR, (u32)Scr_SetVar, SKIP_GUESTS),
    ROW(SCR_OP_ADD_COUNTER, (u32)script_op_add_counter_four, SKIP_GUESTS),
    ROW(SCR_OP_SUBTRACT_COUNTER, (u32)script_op_subtract_counter_four, SKIP_GUESTS),
    ROW(SCR_OP_IF_COUNTER, (u32)script_op_if_counter_unsigned_compare, SKIP_GUESTS),
    ROW(SCR_OP_CLEAR_VARS, (u32)Scr_ClearVars, SKIP_GUESTS),
    ROW(277, NOP, 0),
    ROW(278, NOP, 0),
    ROW(279, NOP, 0),
    ROW(280, NOP, 0),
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
    ROW(291, NOP, 0),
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
    ROW(305, (u32)Scr_ArmZoneEffect, SKIP_ALL),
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
    ROW(SCR_OP_IF_NOBODY_OUT, (u32)script_op_if_any_player_out_of_game, SKIP_GUESTS),
    ROW(SCR_OP_IF_PLAYER_COUNT, (u32)Scr_IfPlayerCountInRoom, SKIP_GUESTS),
    ROW(340, NOP, 0),
    ROW(SCR_OP_IF_OUR_CHARACTER, (u32)Scr_IfOurKind, SKIP_GUESTS),
    ROW(SCR_OP_IF_PLAYER_TEST, (u32)Scr_IfPlayerTest, 0),
    ROW(SCR_OP_SET_FLAG_WHEN_IN_ZONE, (u32)Scr_SetFlagWhenInZone, SKIP_ALL),
    ROW(344, (u32)Scr_IfRoomOwner, SKIP_GUESTS),
    ROW(345, (u32)script_op_condition_selected_actor, SKIP_GUESTS),
    ROW(346, NOP, 0),
    ROW(347, NOP, 0),
    ROW(348, NOP, 0),
    ROW(349, NOP, 0),
    ROW(350, NOP, 0),
    ROW(351, NOP, 0),
    ROW(352, (u32)Scr_ArmType33Enemies, SKIP_ALL),
    ROW(353, (u32)script_op_disarm_type33_records, SKIP_ALL),
    ROW(354, (u32)script_op_set_armed_type33_toggle, SKIP_ALL),
    ROW(355, (u32)script_op_arm_type35_records, SKIP_ALL),
    ROW(SCR_OP_SET_ENEMY_GROUP_GONE, (u32)Scr_SetEnemyGroupGone, SKIP_ALL),
    ROW(SCR_OP_BRING_BACK_ENEMY_GROUP, (u32)Scr_ReleaseEnemyGroup, SKIP_ALL),
    ROW(358, (u32)script_op_three_byte_adapter_5a8f40, SKIP_ALL),
    ROW(SCR_OP_SET_FLAG_WHEN_ENEMIES_IN_ZONE, (u32)Scr_SetFlagWhenEnemiesInZone, SKIP_ALL),
    ROW(360, (u32)script_op_update_record_transform, SKIP_ALL),
    ROW(361, (u32)ScriptOp_MoveEnemySetToPlayer, SKIP_ALL),
    ROW(362, NOP, 0),
    ROW(363, NOP, 0),
    ROW(364, NOP, 0),
    ROW(365, NOP, 0),
    ROW(366, NOP, 0),
    ROW(367, NOP, 0),
    ROW(SCR_OP_SET_ITEM_COUNT, (u32)script_op_set_item_count_capped, SKIP_GUESTS | SKIP_SELF),
    ROW(369, (u32)script_op_resource_signed_byte_adapter, SKIP_GUESTS | SKIP_SELF),
    ROW(SCR_OP_FLAG_IF_HOLDING_ITEM, (u32)Scr_SetFlagIfHasItem, SKIP_ALL),
    ROW(371, (u32)Scr_GiveCindyExtraItems, SKIP_GUESTS | SKIP_SELF),
    ROW(372, (u32)Script_PutBackItem, SKIP_GUESTS | SKIP_SELF),
    ROW(373, (u32)script_op_give_slot_partner_item, SKIP_GUESTS | SKIP_SELF),
    ROW(374, (u32)script_op_give_partner_item, SKIP_GUESTS | SKIP_SELF),
    ROW(375, NOP, 0),
    ROW(376, NOP, 0),
    ROW(377, NOP, 0),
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
    ROW(400, (u32)script_op_file1_return_only, SKIP_GUESTS),
    ROW(401, (u32)script_op_call_1b3c40, SKIP_GUESTS),
    ROW(402, (u32)script_op_secondary_noop_192, SKIP_GUESTS),
    ROW(403, (u32)Script_InvalidateRegistryOwnership, SKIP_GUESTS),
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
    ROW(417, (u32)script_op_1a1_set_single_actor_weight, SKIP_ALL),
    ROW(418, (u32)script_op_warp_partner_to_room, SKIP_ALL),
    ROW(419, (u32)script_op_set_partner_action, SKIP_ALL),
    ROW(420, (u32)script_op_1a4_set_active_single_actor, SKIP_ALL),
    ROW(421, (u32)script_op_1a5_set_eight_active_single, 0),
    ROW(422, (u32)script_op_1a6_set_single_actor, 0),
    ROW(423, (u32)script_op_1a7_clear_single_actor, 0),
    ROW(424, (u32)script_op_1a8_set_eight_active_single, 0),
    ROW(425, (u32)script_op_1a9_deactivate_single_actor, SKIP_ALL),
    ROW(426, (u32)script_op_1aa_condition_single_actor, 0),
    ROW(427, (u32)script_op_1ab_deactivate_selected_single, SKIP_SELF),
    ROW(428, (u32)script_op_condition_flag_bank, 0),
    ROW(429, (u32)Scr_SetPlayerStatusBit, 0),
    ROW(430, NOP, 0),
    ROW(431, NOP, 0),
};

void (*D_00709230[4])() = {
    func_006D03B0, func_006D0C00, Enemy_StepTurnToPoint, func_006D0D40,
};

void (*D_00709240[4])() = {
    func_006D11C0, func_006D11C0, func_006D11C0, NULL,
};

void (*D_00709250[8])() = {
    func_006D1360, func_006D1360, Scr_MotionStepSpawningFloorEffects, func_006D2C90,
     func_006D1880,
    NULL, NULL, NULL,
};

void (*D_00709270[4])() = {
    Enemy_StepHitReaction, Enemy_StepHitReaction, Enemy_StepHitReaction, Enemy_StepHitReaction,
};

u32 D_00709600[8] = {
    0x00544CB8U, 0x00544D48U, 0x00544DB8U, 0x00544DD8U, 0x00544FB4U, 0x00544FB4U, 0x00544F98U, 0x00000000U,
};

u32 D_00709650[12] = {
    0x00546288U, 0x0054640CU, 0x00546894U, 0x00546474U, 0x00546654U, 0x00546754U, 0x0054684CU, 0x00546964U,
    0x00546880U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00709680[8] = {
    0x00550980U, 0x005509F4U, 0x00550A78U, 0x00550B20U, 0x00550A78U, 0x00550B20U, 0x00550BC8U, 0x00550980U,
};

u32 D_007097E0[12] = {
    0x00560114U, 0x00560140U, 0x0056016CU, 0x00560198U, 0x00560228U, 0x005602B8U, 0x00560348U, 0x00560374U,
    0x005603A0U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00709980[8] = {
    0x00565E18U, 0x00565F48U, 0x00565FA0U, 0x00565F8CU, 0x00565FB0U, 0x00565FF4U, 0x00565F68U, 0x00000000U,
};

u32 D_00709A90[12] = {
    0x00575EB4U, 0x00576548U, 0x00575EF4U, 0x00575FACU, 0x0057607CU, 0x00576114U, 0x005761D4U, 0x0057626CU,
    0x00576338U, 0x0057641CU, 0x00000000U, 0x00000000U,
};

u32 D_00709AC0[8] = {
    0x0057AA54U, 0x0057AAE0U, 0x0057AB08U, 0x0057AB60U, 0x0057AD1CU, 0x0057AD58U, 0x00000000U, 0x00000000U,
};

u32 D_00709BA0[8] = {
    0x00584E4CU, 0x00584EDCU, 0x00584F6CU, 0x00585034U, 0x005850F4U, 0x005851B4U, 0x005851C8U, 0x00585258U,
};

u32 D_00709BE0[8] = {
    0x00586270U, 0x005862A0U, 0x00586424U, 0x00586424U, 0x00586288U, 0x005862B8U, 0x005862D0U, 0x005862E8U,
};

u32 D_00709C60[12] = {
    0x00589414U, 0x0058944CU, 0x00589498U, 0x00589528U, 0x00589558U, 0x00589590U, 0x00589648U, 0x005896C8U,
    0x00589708U, 0x00589694U, 0x00000000U, 0x00000000U,
};

u32 D_00709C90[8] = {
    0x0058980CU, 0x00589844U, 0x005898BCU, 0x00589944U, 0x00589A40U, 0x00589A24U, 0x005899F0U, 0x00000000U,
};

u32 D_00709D20[8] = {
    0x0058CA98U, 0x0058CAA0U, 0x0058CB7CU, 0x0058CBD4U, 0x0058CC08U, 0x0058CC34U, 0x0058CC50U, 0x0058CC90U,
};

u32 D_00709E90[16] = {
    0x00590E80U, 0x00590EECU, 0x00590F38U, 0x00590FA0U, 0x00590FB0U, 0x00590FC0U, 0x00590FD0U, 0x00590FF8U,
    0x00591090U, 0x005910B4U, 0x00591098U, 0x005910B0U, 0x005910B0U, 0x005910B0U, 0x00000000U, 0x00000000U,
};

u32 D_00709ED0[12] = {
    0x00592308U, 0x00592364U, 0x005923C0U, 0x00592420U, 0x005923C0U, 0x00592420U, 0x0059247CU, 0x0059230CU,
    0x00592338U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_00709F00[8] = {
    0x00592684U, 0x00592574U, 0x00592590U, 0x005925C4U, 0x005925F8U, 0x00592614U, 0x00592648U, 0x00000000U,
};

u32 D_00709F50[8] = {
    0x00599134U, 0x005993C0U, 0x00599480U, 0x005996A0U, 0x00599810U, 0x005998A4U, 0x00000000U, 0x00000000U,
};

u32 D_0070A090[16] = {
    0x005AC6B4U, 0x005AC418U, 0x005AC440U, 0x005AC480U, 0x005AC498U, 0x005AC4C0U, 0x005AC4F0U, 0x005AC508U,
    0x005AC518U, 0x005AC6B4U, 0x005AC5A8U, 0x005AC694U, 0x005AC5B8U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_0070A0D0[12] = {
    0x005AC94CU, 0x005AC958U, 0x005AC960U, 0x005AC968U, 0x005ACA14U, 0x005AC938U, 0x005AC990U, 0x005AC97CU,
    0x005ACA1CU, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_0070A100[8] = {
    0x005B2064U, 0x005B20B4U, 0x005B216CU, 0x005B2288U, 0x005B246CU, 0x005B252CU, 0x00000000U, 0x00000000U,
};

u32 D_0070A120[8] = {
    0x005B2624U, 0x005B2674U, 0x005B272CU, 0x005B284CU, 0x005B29B8U, 0x005B2A88U, 0x00000000U, 0x00000000U,
};

u32 D_0070A310[8] = {
    0x005C366CU, 0x005C36B8U, 0x005C36D4U, 0x005C374CU, 0x005C37CCU, 0x005C389CU, 0x00000000U, 0x00000000U,
};

u32 D_0070A810[20] = {
    0x005CECFCU, 0x005CEDB0U, 0x005CEDD8U, 0x005CEE00U, 0x005CEE24U, 0x005CEE70U, 0x005CEED0U, 0x005CEEF4U,
    0x005CEF38U, 0x005CEFA4U, 0x005CEFF0U, 0x005CF018U, 0x005CF060U, 0x005CF0A0U, 0x005CF110U, 0x005CF154U,
    0x005CF19CU, 0x005CF1DCU, 0x00000000U, 0x00000000U,
};

u32 D_0070A860[28] = {
    0x005CF290U, 0x005CF368U, 0x005CF390U, 0x005CF3B8U, 0x005CF414U, 0x005CF460U, 0x005CF4C4U, 0x005CF4E8U,
    0x005CF52CU, 0x005CF590U, 0x005CF5F8U, 0x005CF63CU, 0x005CF684U, 0x005CF6E4U, 0x005CF710U, 0x005CF758U,
    0x005CF798U, 0x005CF808U, 0x005CF850U, 0x005CF88CU, 0x005CF8CCU, 0x00000000U, 0x55534552U, 0x4F50544CU,
    0x00544E49U, 0x00000000U, 0x54504D45U, 0x00000059U,
};

u32 D_0070AB70[8] = {
    0x005D1088U, 0x005D1114U, 0x005D112CU, 0x005D1150U, 0x005D11A4U, 0x005D11C8U, 0x00643325U, 0x00000000U,
};

u32 D_0070AF30[12] = {
    0x005D5C80U, 0x005D5CB8U, 0x005D5F24U, 0x005D5F30U, 0x005D5F68U, 0x005D5F8CU, 0x005D6044U, 0x005D6044U,
    0x005D6044U, 0x005D6044U, 0x005D5FD4U, 0x005D5FF0U,
};


u32 D_0070B080[8] = {
    0x005E239CU, 0x005E25D8U, 0x005E2614U, 0x005E26D0U, 0x005E2724U, 0x005E2808U, 0x005E285CU, 0x00000000U,
};

u32 D_0070B0A0[8] = {
    0x005E2A44U, 0x005E2D68U, 0x005E2DA4U, 0x005E2E60U, 0x005E2EB4U, 0x005E2FDCU, 0x005E3030U, 0x00000000U,
};

u32 D_0070B1E0[12] = {
    0x005F6D90U, 0x005F6D90U, 0x005F6D90U, 0x005F6D90U, 0x005F6D90U, 0x005F6D90U, 0x005F6D90U, 0x005F6D90U,
    0x005F6D90U, 0x005F6D90U, 0x005F6D90U, 0x00000000U,
};

u32 D_0070B240[12] = {
    0x005FC4B4U, 0x005FC4C4U, 0x005FC4D4U, 0x005FC4E4U, 0x005FC4ECU, 0x005FC4F4U, 0x005FC4FCU, 0x005FC50CU,
    0x005FC51CU, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_0070B270[12] = {
    0x005FC38CU, 0x005FC398U, 0x005FC3A4U, 0x005FC3B0U, 0x005FC3BCU, 0x005FC3C8U, 0x005FC3D4U, 0x005FC3E0U,
    0x005FC3ECU, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_0070B2A0[12] = {
    0x005FC2E0U, 0x005FC2E0U, 0x005FC2E0U, 0x005FC2E0U, 0x005FC2E0U, 0x005FC2E0U, 0x005FC2E0U, 0x005FC2E0U,
    0x005FC2E0U, 0x005FC2E0U, 0x005FC0DCU, 0x00000000U,
};

u32 D_0070B2D0[12] = {
    0x005FCBE8U, 0x005FCBE8U, 0x005FCBE8U, 0x005FCBE8U, 0x005FCBE8U, 0x005FCBE8U, 0x005FCBE8U, 0x005FCBE8U,
    0x005FCBE8U, 0x005FCBE8U, 0x005FCB00U, 0x00000000U,
};

u32 D_0070B360[12] = {
    0x0060185CU, 0x00601770U, 0x006017A0U, 0x0060185CU, 0x006017D0U, 0x006017F0U, 0x0060185CU, 0x00601810U,
    0x00601838U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_0070B390[12] = {
    0x0060185CU, 0x00601644U, 0x00601674U, 0x0060185CU, 0x006016A4U, 0x006016CCU, 0x0060185CU, 0x006016F4U,
    0x0060171CU, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_0070B3C0[8] = {
    0x0060D11CU, 0x0060D124U, 0x0060D12CU, 0x0060D134U, 0x0060D13CU, 0x0060D144U, 0x00000000U, 0x00000000U,
};

u32 D_0070B3E0[8] = {
    0x0060CE74U, 0x0060CE7CU, 0x0060CE84U, 0x0060CE8CU, 0x0060CE94U, 0x0060CE9CU, 0x00000000U, 0x00000000U,
};

u32 D_0070B400[92] = {
    0x00609614U, 0x006098B4U, 0x00609AFCU, 0x0060D628U, 0x0060D628U, 0x0060D628U, 0x00609CF0U, 0x00609F34U,
    0x0060A178U, 0x0060A1B4U, 0x0060A1F4U, 0x0060D628U, 0x0060D628U, 0x0060D628U, 0x0060A31CU, 0x0060D628U,
    0x0060D628U, 0x0060A4A0U, 0x0060A5C0U, 0x0060A658U, 0x0060A7DCU, 0x0060D628U, 0x0060D628U, 0x0060D628U,
    0x0060A830U, 0x0060A8C0U, 0x0060D628U, 0x0060D628U, 0x0060A9CCU, 0x0060AA08U, 0x0060AAB8U, 0x0060AAF4U,
    0x0060AC2CU, 0x0060AD54U, 0x0060ADF8U, 0x0060AEB0U, 0x0060D628U, 0x0060D628U, 0x0060D628U, 0x0060D628U,
    0x0060AF5CU, 0x0060B2A0U, 0x0060B690U, 0x0060B178U, 0x0060B518U, 0x0060B8DCU, 0x0060BAA4U, 0x0060BBB4U,
    0x0060D628U, 0x0060D628U, 0x0060BC70U, 0x0060BC94U, 0x0060BD30U, 0x0060BD3CU, 0x0060BD74U, 0x0060BDB0U,
    0x0060BE88U, 0x0060BEACU, 0x0060BEB8U, 0x0060BF5CU, 0x0060C0B8U, 0x0060C160U, 0x0060C294U, 0x0060C380U,
    0x0060C3E4U, 0x0060C564U, 0x0060C628U, 0x0060C684U, 0x0060C7A0U, 0x0060C7D4U, 0x0060C838U, 0x0060C8C8U,
    0x0060C9F0U, 0x0060CA1CU, 0x0060CA38U, 0x0060D628U, 0x0060CAD8U, 0x0060CB14U, 0x0060CB80U, 0x0060CBCCU,
    0x0060CC10U, 0x0060CCCCU, 0x0060CDE4U, 0x0060D0BCU, 0x0060D330U, 0x0060D398U, 0x0060D628U, 0x0060D460U,
    0x0060D540U, 0x0060D598U, 0x00000000U, 0x00000000U,
};

u32 D_0070B590[8] = {
    0x00623288U, 0x006231F0U, 0x00623200U, 0x0062320CU, 0x00623224U, 0x00623230U, 0x00623274U, 0x00000000U,
};

u32 D_0070B5B0[8] = {
    0x00622FA4U, 0x0062301CU, 0x0062333CU, 0x00623500U, 0x00623358U, 0x006233DCU, 0x0062344CU, 0x00000000U,
};

u32 D_0070B5D0[12] = {
    0x006268D0U, 0x0062697CU, 0x006269ECU, 0x00626B54U, 0x00626BA0U, 0x00626BE4U, 0x00626C6CU, 0x00626C6CU,
    0x00626C6CU, 0x00626C6CU, 0x00626C0CU, 0x00626C24U,
};

u32 D_0070B6B0[8] = {
    0x0062FB2CU, 0x0062FC68U, 0x00630190U, 0x006307A8U, 0x006302B4U, 0x006304DCU, 0x006305D0U, 0x00000000U,
};

u32 D_0070B6D0[12] = {
    0x00632824U, 0x00632824U, 0x00632824U, 0x00632824U, 0x00632824U, 0x00632824U, 0x00632824U, 0x00632824U,
    0x00632824U, 0x00632824U, 0x00632824U, 0x00632824U,
};

u32 D_0070B700[12] = {
    0x006324FCU, 0x006324FCU, 0x006324FCU, 0x006324FCU, 0x006324FCU, 0x006324FCU, 0x006324FCU, 0x006324FCU,
    0x006324FCU, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_0070B750[8] = {
    0x00634CECU, 0x00634DA0U, 0x00634D88U, 0x00634DC4U, 0x00634CF8U, 0x00634E24U, 0x00634EACU, 0x00000000U,
};

u32 D_0070B770[8] = {
    0x006395D8U, 0x006395B8U, 0x006395D8U, 0x006395D8U, 0x006395A8U, 0x006395D8U, 0x00639638U, 0x00639638U,
};

u32 D_0070B7F0[8] = {
    0x0063B638U, 0x0063B6B0U, 0x0063B6BCU, 0x0063B774U, 0x0063B854U, 0x0063BA5CU, 0x0063BBB0U, 0x0063BC24U,
};

u32 D_0070B830[8] = {
    0x0063F0ECU, 0x0063F148U, 0x0063F18CU, 0x0063F1ECU, 0x0063F354U, 0x0063F3B4U, 0x0063F538U, 0x00000000U,
};

u32 D_0070B850[8] = {
    0x0063F88CU, 0x0063F970U, 0x0063F9C8U, 0x0063FA48U, 0x0063FA74U, 0x0063FAB8U, 0x0063FB18U, 0x0063FBB8U,
};

u32 D_0070B890[12] = {
    0x00644AB4U, 0x00643DE0U, 0x00644AB4U, 0x00643DE0U, 0x00644AB4U, 0x00643DE0U, 0x00643DE0U, 0x00643DE0U,
    0x00643DE0U, 0x00643DE0U, 0x00000000U, 0x00000000U,
};

u32 D_0070B8E0[12] = {
    0x00645C7CU, 0x00645D28U, 0x00645D50U, 0x00645DE4U, 0x00645E54U, 0x00645EB4U, 0x00645F88U, 0x00645FE8U,
    0x006460BCU, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_0070B9B0[12] = {
    0x0064C178U, 0x0064C1C0U, 0x0064C218U, 0x0064C320U, 0x0064C3FCU, 0x0064C438U, 0x0064C458U, 0x0064C480U,
    0x0064C524U, 0x0064C498U, 0x0064C4B4U, 0x00000000U,
};

u32 D_0070B9E0[16] = {
    0x0064C700U, 0x0064C708U, 0x0064C83CU, 0x0064C8B8U, 0x0064C8F8U, 0x0064C930U, 0x0064CA54U, 0x0064CA88U,
    0x0064CC7CU, 0x0064CD48U, 0x0064CDACU, 0x0064CDE4U, 0x0064CE58U, 0x0064CE80U, 0x0064CE88U, 0x0064CEACU,
};

u32 D_0070BA20[16] = {
    0x0064D228U, 0x0064D230U, 0x0064D544U, 0x0064D6E4U, 0x0064D710U, 0x0064D734U, 0x0064D92CU, 0x0064D950U,
    0x0064E008U, 0x0064E0B4U, 0x0064E108U, 0x0064E130U, 0x0064E18CU, 0x0064E1A4U, 0x0064E1B8U, 0x0064E1CCU,
};

u32 D_0070BA80[24] = {
    0x006501F0U, 0x006501F0U, 0x006501F0U, 0x006501F0U, 0x006501F0U, 0x006501F0U, 0x006501F0U, 0x006501F0U,
    0x006501F0U, 0x006501F0U, 0x00650198U, 0x006501F0U, 0x006501F0U, 0x006501F0U, 0x006501F0U, 0x006501F0U,
    0x006501F0U, 0x006501F0U, 0x006501F0U, 0x006501F0U, 0x006501F0U, 0x006501C0U, 0x00000000U, 0x00000000U,
};


u32 D_0070BCF0[8] = {
    0x00671004U, 0x006711DCU, 0x00671244U, 0x00671280U, 0x006712E0U, 0x0067131CU, 0x00671360U, 0x006713A4U,
};

u32 D_0070DBD0[8] = {
    0x006AC5CCU, 0x006AC6DCU, 0x006AC78CU, 0x006AC7B4U, 0x006AC79CU, 0x006AC7ACU, 0x00000000U, 0x00000000U,
};

u32 D_0070DC80[8] = {
    0x006AE55CU, 0x006AE640U, 0x006AE6F4U, 0x006AE71CU, 0x006AE7FCU, 0x006AE890U, 0x00000000U, 0x00000000U,
};

u32 D_0070DCA0[12] = {
    0x006B013CU, 0x006B013CU, 0x006B0194U, 0x006B014CU, 0x006B0164U, 0x006B01ECU, 0x006B0208U, 0x006B0228U,
    0x006B0220U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_0070DCD0[12] = {
    0x006AFFBCU, 0x006AFFE0U, 0x006B0280U, 0x006B075CU, 0x006B07ACU, 0x006B080CU, 0x006B0830U, 0x006B08D0U,
    0x006B08DCU, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_0070DD00[12] = {
    0x006B0E18U, 0x006B0E18U, 0x006B0E68U, 0x006B0E28U, 0x006B0E40U, 0x006B0F18U, 0x006B0F34U, 0x006B0FFCU,
    0x006B0F4CU, 0x006B0F78U, 0x006B0FD4U, 0x00000000U,
};

u32 D_0070DD30[12] = {
    0x006B0AE8U, 0x006B0B44U, 0x006B1060U, 0x006B130CU, 0x006B1360U, 0x006B13A8U, 0x006B13C8U, 0x006B1514U,
    0x006B1528U, 0x006B1724U, 0x006B1A90U, 0x00000000U,
};

u32 D_0070E020[8] = {
    0x006BF2C8U, 0x006BF3B0U, 0x006BF400U, 0x006BF4F8U, 0x006BF598U, 0x006BF638U, 0x006BF654U, 0x006BF698U,
};


u32 D_0070E080[8] = {
    0x006C5CF8U, 0x006C5D6CU, 0x006C5DF0U, 0x006C5E98U, 0x006C5DF0U, 0x006C5E98U, 0x006C5F40U, 0x006C5CF8U,
};

u32 D_0070E0D0[12] = {
    0x006C7BD4U, 0x006C7D64U, 0x006C81F4U, 0x006C7DCCU, 0x006C7FB4U, 0x006C80B4U, 0x006C81ACU, 0x006C82C4U,
    0x006C81E0U, 0x00000000U, 0x00000000U, 0x00000000U,
};

u32 D_0070E140[8] = {
    0x006C95D8U, 0x006C9660U, 0x006C96FCU, 0x006C9720U, 0x006C9744U, 0x006C9828U, 0x006C9844U, 0x006C9844U,
};

u32 D_0070E160[12] = {
    0x006C9CDCU, 0x006CA0ECU, 0x006CA458U, 0x006CA478U, 0x006CA4E0U, 0x006CA514U, 0x006CA540U, 0x006CA734U,
    0x006CA7A0U, 0x006CA800U, 0x006CA800U, 0x00000000U,
};

u32 D_0070E190[16] = {
    0x006CAA3CU, 0x006CAB1CU, 0x006CB400U, 0x006CAB54U, 0x006CAD2CU, 0x006CAD4CU, 0x006CAFC4U, 0x006CAFE8U,
    0x006CB030U, 0x006CB074U, 0x006CB150U, 0x006CB1C0U, 0x006CB1F4U, 0x006CB2BCU, 0x006CB36CU, 0x00000000U,
};

u32 D_0070E1D0[12] = {
    0x006CB4BCU, 0x006CB534U, 0x006CB9FCU, 0x006CB548U, 0x006CB9FCU, 0x006CB570U, 0x006CB758U, 0x006CB7ACU,
    0x006CB7F4U, 0x006CB840U, 0x006CB9BCU, 0x00000000U,
};

u32 D_0070E200[8] = {
    0x006CBB50U, 0x006CBC14U, 0x006CBC40U, 0x006CBC9CU, 0x006CBD1CU, 0x006CBD64U, 0x006CBDA8U, 0x006CBDD8U,
};
