/* FILE 2 ONLY | engine > not sorted yet > stubs_f2.c */
/* File 2's own small functions (no File 1 twin): empty ones, ones returning a constant, ones that only
   pass their arguments on to another function, and global getters and setters. Most get_ functions hand back the
   text of a screen in the language the player chose.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "options.h"
#include "engine_not_sorted_yet_decls.h"
#include "engine_sound_decls.h"
#include "engine_not_sorted_yet_f2_decls.h"

extern s32 gClays;
s32 f2_func_001AD420();
s32 Boot_SequenceStep();

/* Stores how many v-blanks (the TV's 60 pictures a second) each frame lasts beyond one, D_00281E08 (the swap code's
   nextSwapWait): 0 for 60 frames a second, 1 for 30. File 2's flSetFPS; Options_SetFrameWait calls it.
   Runs at start-up, and when File 2's COLLECTION opens (0) and closes (1).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void set_frame_wait(s32 x) {
    D_00281E08[0] = x;
}

/* Sets gClays, the address of the table of model parts ready to draw (a "clay" is Capcom's word for a model part made
   ready for the graphics chip; mesh_packets.c keeps up to 640 of them).
   Runs when the game's memory is set up and when a new game starts.
   Games: File 2 only.
   Versions: Japanese. */
void func_001A0990(s32 x) {
    gClays = x;
}

/* Returns 1.
   Called when the game's memory is set up and when a new game starts.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_001A8A90(void) {
    return 1;
}

/* Returns 0.
   Nothing in the C or the asm calls it by name.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_001AC0A0(void) {
    return 0;
}

/* Empty function.
   Called when a network game message is handled.
   Games: File 2 only.
   Versions: Japanese. */
void func_001AC0B0(void) {
}

/* Empty function.
   Called when the game's memory is set up and when a new game starts.
   Games: File 2 only.
   Versions: Japanese. */
void func_001AC0C0(void) {
}

/* Empty function.
   Nothing in the C or the asm calls it by name.
   Games: File 2 only.
   Versions: Japanese. */
void func_001AC0D0(void) {
}

/* Empty function.
   Called every frame (Frame_RunSystemFrames, draw_frame).
   Games: File 2 only.
   Versions: Japanese. */
void func_001AC0E0(void) {
}

/* Empty function.
   Nothing in the C or the asm calls it by name.
   Games: File 2 only.
   Versions: Japanese. */
void func_001AC0F0(void) {
}

/* Sends the queued sound commands to the sound driver (the program on the sound chip's own processor that plays the
   sounds; it only calls SdrSendReq). Runs at each picture swap (flmwFlip) and from the sound code's v-blank job
   (service_adx_vblank, once every TV picture).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Sound_SendRequests(s32 arg0) {
    return SdrSendReq(arg0);
}

/* Runs one step of the sound bank load queue (SoundBank_ServiceQueueF2: it loads the next sound bank waiting to be
   loaded) and returns its result. Runs once a frame, after the frame's work (service_after_frame).
   Games: File 2 only.
   Versions: Japanese. */
s32 func_001AC9C0(void) {
    return SoundBank_ServiceQueueF2();
}

/* Clears the option byte gOptions.unkD (13 bytes in; what the setting is is not known yet).
   Runs when the hard disk install screen opens or closes (HddInstall_RunScreen).
   Games: File 2 only.
   Versions: Japanese. */
void func_001AEDF0(void) {
    gOptions.unkD = 0;
}

/* Empty function.
   Called when the game's memory is set up and when a new game starts.
   Games: File 2 only.
   Versions: Japanese. */
void func_001AF180(void) {
}

/* Returns the option byte gOptions.unkB (11 bytes in). The total score multiplies in an extra factor (D_002492C0) when
   it is not 0; what the setting is is not known yet.
   Called when the score is added up at the end of a game (Score_CalcTotalF2).
   Games: File 2 only.
   Versions: Japanese. */
u8 func_001B0420(void) {
    return gOptions.unkB;
}

/* Empty function.
   Called every frame (Frame_RunSystemFrames, draw_frame).
   Games: File 2 only.
   Versions: Japanese. */
void func_001B3450(void) {
}

/* Empty function.
   Called by two functions in the network code (func_00674190, func_00674360).
   Games: File 2 only.
   Versions: Japanese. */
void func_001B3800(void) {
}

/* Empty function.
   Called by two functions in the network code (func_00674360, func_00674380).
   Games: File 2 only.
   Versions: Japanese. */
void func_001B3810(void) {
}

/* Returns 0.
   Nothing in the C or the asm calls it by name.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_001B3820(void) {
    return 0;
}

/* Empty function.
   Called when a game session's options are set (start_session_options).
   Games: File 2 only.
   Versions: Japanese. */
void func_001B7A80(void) {
}

/* Starts music or speech: passes its three values (n, the stream; fid, the file in the archive; ptid, the archive
   part) to f2_func_001AD420, File 2's start_ADXT_archive_member, which starts stream n playing that file. (File 1's
   name at that place is stop_stream_channel; in File 2 the function there starts a stream: own2_f2.c and own3_f2.c
   use it to play streams.) The music code (request_stream_or_prior_transition in options.c) calls it under the name
   start_ADXT_archive_member.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_001B98E0(s32 arg0, s32 arg1, s32 arg2) {
    return f2_func_001AD420(arg0, arg1, arg2);
}

/* Empty function.
   Called every frame (Frame_RunSystemFrames, draw_frame).
   Games: File 2 only.
   Versions: Japanese. */
void func_001BA950(void) {
}

/* Returns the byte D_00307FD0, which the start-up code keeps (which of its states it holds is not known yet).
   Nothing in the C or the asm calls it by name.
   Games: File 2 only.
   Versions: Japanese. */
u8 func_001BBD90(void) {
    return D_00307FD0[0];
}

/* Gets ready to check the update patch again (it only calls reset_data_check_state). Runs during start-up
   (Boot_SequenceStep).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void DataCheck_Reset(void) {
    reset_data_check_state();
}

/* Runs one step of the start-up sequence (it only calls Boot_SequenceStep). No code we have calls it by name yet.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Boot_RunStep(s32 arg0) {
    return Boot_SequenceStep(arg0);
}

/* Empty function.
   Called by the memory card steps (mc_act_jmp).
   Games: File 2 only.
   Versions: Japanese. */
void func_001BFBE0(void) {
}

/* Returns the current language's entry of gOptionsMenuTexts.
   Called every frame while the options menu is drawn.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 get_options_menu_text(void) {
    return gOptionsMenuTexts[gOptions.language];
}

/* Returns the current language's list of the controller settings' action names (appeal shift, reload, move/select
   ...) (read from the disc).
   Called every frame while the controller settings screen is drawn.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
char **get_button_action_names(void) {
    return gButtonActionNames[gOptions.language];
}

/* Returns the current language's list of six lists of three button actions in different orders (read from the disc).
   Called every frame while the controller settings screen is drawn.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
char ***get_button_layout_lists(void) {
    return gButtonLayoutLists[gOptions.language];
}

/* Returns the current language's entry of gBrightnessScreenTexts.
   Called every frame of the BRIGHTNESS ADJUST screen.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
char **get_brightness_screen_text(void) {
    return gBrightnessScreenTexts[gOptions.language];
}

/* Returns the current language's entry of gScreenAdjustTexts.
   Called every frame of the screen position screen.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 get_screen_adjust_text(void) {
    return gScreenAdjustTexts[gOptions.language];
}

/* Returns the current language's entry of gSoundSettingsTexts.
   Called every frame of the sound settings screen.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
char **get_sound_settings_text(void) {
    return gSoundSettingsTexts[gOptions.language];
}

/* Returns the current language's entry of gSaveLoadSettingsTexts.
   Called every frame of the save and load screen.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 get_save_load_settings_text(void) {
    return gSaveLoadSettingsTexts[gOptions.language];
}

/* Returns the current language's entry of gHddSettingsTexts.
   Called every frame of the hard disk settings, the file source question and the quit question.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 get_hdd_settings_text(void) {
    return gHddSettingsTexts[gOptions.language];
}

/* Returns the current language's list of NORMAL, TYPE-B ... TYPE-F (read from the disc).
   Called every frame of the select screen's character step.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
char **get_costume_names(void) {
    return gCostumeNames[gOptions.language];
}

/* Returns the current language's list of a character's profile (name, job, age, height and weight) (read from the
   disc).
   Called every frame of the select screen's character step.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
char **get_character_profile_text(void) {
    return gCharacterProfileTexts[gOptions.language];
}

/* Returns the difficulty names in the current language (the save summary shows the saved one).
   Called when a save's summary or a difficulty list is drawn.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
char **get_difficulty_names(void) {
    return gDifficultyNames[gOptions.language];
}

/* Returns the extra rule names (default, no partner, infinity, nightmare) in the current language.
   Called when a save's summary is drawn.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
char **get_extra_rule_names(void) {
    return gExtraRuleNames[gOptions.language];
}

/* Returns the current language's entry of gQuitConfirmTexts.
   Called every frame of the in-game options screen and the memory card message box.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
char **QuitConfirm_GetText(void) {
    return gQuitConfirmTexts[gOptions.language];
}

/* Returns the current language's entry of gButtonHintTexts.
   Called every frame of the in-game options screen.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
char **get_button_hint_text(void) {
    return gButtonHintTexts[gOptions.language];
}

/* Returns the current language's entry of gInGameOptionsTexts.
   Called every frame of the in-game options screen.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
char **get_in_game_options_text(void) {
    return gInGameOptionsTexts[gOptions.language];
}

/* Returns the current language's entry of gSaveConfirmTexts.
   Called when a yes/no question about saving is drawn, and by the COLLECTION.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
char **SaveConfirm_GetText(void) {
    return gSaveConfirmTexts[gOptions.language];
}

/* Returns the current language's list of achieved items and obtained SP items, CHARACTER, DIFFICULTY, PLAY TIME
   (read from the disc).
   Called every frame of the select screen's scenario and character steps.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
char **get_achievement_list_text(void) {
    return gAchievementListTexts[gOptions.language];
}

/* Returns the current language's list of basic data: play time, result points, moved distance, survival rate (read
   from the disc).
   Called when the records' basic page is built.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
char **get_character_log_basic_text(void) {
    return gCharacterLogBasicTexts[gOptions.language];
}

/* Returns the current language's entry of gCharacterLogScenarioTexts.
   Called when the records' scenario pages are built.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 get_character_log_scenario_text(void) {
    return gCharacterLogScenarioTexts[gOptions.language];
}

/* Returns the current language's entry of gCharacterLogBattleTexts.
   Called when the records' battle pages are built.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 get_character_log_battle_text(void) {
    return gCharacterLogBattleTexts[gOptions.language];
}

/* Returns the current language's entry of gCharacterLogAchievementTexts.
   Called when the records' achievement pages are built.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 get_character_log_achievement_text(void) {
    return gCharacterLogAchievementTexts[gOptions.language];
}

/* Returns the current language's entry of gCharacterLogSpItemTexts.
   Called when the records' SP item page is built.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
char **get_character_log_sp_item_text(void) {
    return gCharacterLogSpItemTexts[gOptions.language];
}

/* Returns the current language's entry of gCharacterLogMenuTexts.
   Called every frame of the records menu.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 get_character_log_menu_text(void) {
    return gCharacterLogMenuTexts[gOptions.language];
}

/* Returns the current language's list of tab names: basic, battle and cooperation, scenario (read from the disc).
   Called every frame of a records page.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
char **get_character_log_tab_text(void) {
    return gCharacterLogTabTexts[gOptions.language];
}

/* Returns the current language's list of 'this game contains violent scenes and grotesque expressions' (read from
   the disc).
   Called every frame of the warning shown at start-up (Boot_DrawNotice).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
char **get_violence_warning_text(void) {
    return gViolenceWarningTexts[gOptions.language];
}

/* Save screen 4 (SaveScreen_RunF2 runs it with the save work): ends at once. Returns 0.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_001C50A0(void *w) {
    return 0;
}

/* Empty function: the step of state 7 in the online session's table of state steps (_jump_tbl, which mcsls_move
   runs each frame). In state 7 nothing happens.
   Games: File 2 only.
   Versions: Japanese. */
void func_001CCB60(void) {
}

/* Empty function: the step of state 8 in the online session's table of state steps (_jump_tbl, which mcsls_move
   runs each frame). In state 8 nothing happens.
   Games: File 2 only.
   Versions: Japanese. */
void func_001CCB70(void) {
}

/* Does nothing (CngExitSession: Cng is the in-game network library; "exit session"; File 2's copy is empty).
   Runs when an online game session ends or starts afresh (CngNetAQSessionExit, CngNetAQSessionInit_online).
   Name: from Monster Hunter 1's decomp (mh1-xbox).
   Games: File 2 only.
   Versions: Japanese. */
void CngExitSession(void) {
}

/* Empty function. helpers_own1_f2.c's func_00344AE0 calls it under its short name func_1D30E0, every frame of play.
   Games: File 2 only.
   Versions: Japanese. */
void func_001D30E0(void) {
}
