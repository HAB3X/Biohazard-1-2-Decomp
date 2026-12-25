/* FILE 2 ONLY | engine > not sorted yet > stubs_f2.c */
/* File 2's own small functions (no File 1 twin): empty ones, ones returning a constant, ones that only
   pass their arguments on to another function, and global getters and setters. */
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
   File 2 only. */
void set_frame_wait(s32 x) {
    D_00281E08[0] = x;
}

/* Stores a value in a graphics state word.
   File 2 only. */
void func_001A0990(s32 x) {
    gClays = x;
}

/* Returns 1.
   File 2 only. */
s32 func_001A8A90(void) {
    return 1;
}

/* Returns 0.
   File 2 only. */
s32 func_001AC0A0(void) {
    return 0;
}

/* Empty function.
   File 2 only. */
void func_001AC0B0(void) {
}

/* Empty function.
   File 2 only. */
void func_001AC0C0(void) {
}

/* Empty function.
   File 2 only. */
void func_001AC0D0(void) {
}

/* Empty function.
   File 2 only. */
void func_001AC0E0(void) {
}

/* Empty function.
   File 2 only. */
void func_001AC0F0(void) {
}

/* Sends the queued sound commands to the driver (calls SdrSendReq).
   File 2 only. */
s32 Sound_SendRequests(s32 arg0) {
    return SdrSendReq(arg0);
}

/* Calls SoundBank_ServiceQueueF2 and returns its result.
   File 2 only. */
s32 func_001AC9C0(void) {
    return SoundBank_ServiceQueueF2();
}

/* Clears byte 0xD of the options.
   File 2 only. */
void func_001AEDF0(void) {
    gOptions.unkD = 0;
}

/* Empty function.
   File 2 only. */
void func_001AF180(void) {
}

/* Returns byte 0xB of the options.
   File 2 only. */
u8 func_001B0420(void) {
    return gOptions.unkB;
}

/* Empty function.
   File 2 only. */
void func_001B3450(void) {
}

/* Empty function.
   File 2 only. */
void func_001B3800(void) {
}

/* Empty function.
   File 2 only. */
void func_001B3810(void) {
}

/* Returns 0.
   File 2 only. */
s32 func_001B3820(void) {
    return 0;
}

/* Empty function.
   File 2 only. */
void func_001B7A80(void) {
}

/* Calls File 2's stop_stream_channel with the same arguments.
   File 2 only. */
s32 func_001B98E0(s32 arg0, s32 arg1, s32 arg2) {
    return f2_func_001AD420(arg0, arg1, arg2);
}

/* Empty function.
   File 2 only. */
void func_001BA950(void) {
}

/* Returns a boot state byte.
   File 2 only. */
u8 func_001BBD90(void) {
    return D_00307FD0[0];
}

/* Calls reset_data_check_state.
   File 2 only. */
void DataCheck_Reset(void) {
    reset_data_check_state();
}

/* Runs one step of the boot sequence.
   File 2 only. */
s32 Boot_RunStep(s32 arg0) {
    return Boot_SequenceStep(arg0);
}

/* Empty function.
   File 2 only. */
void func_001BFBE0(void) {
}

/* Returns the current language's entry of gOptionsMenuTexts.
   File 2 only. */
s32 get_options_menu_text(void) {
    return gOptionsMenuTexts[gOptions.language];
}

/* Returns the current language's list of the controller settings' action names (appeal shift, reload, move/select
   ...) (read from the disc).
   File 2 only. */
char **get_button_action_names(void) {
    return gButtonActionNames[gOptions.language];
}

/* Returns the current language's list of six lists of three button actions in different orders (read from the disc).
   File 2 only. */
char ***get_button_layout_lists(void) {
    return gButtonLayoutLists[gOptions.language];
}

/* Returns the current language's entry of gBrightnessScreenTexts.
   File 2 only. */
char **get_brightness_screen_text(void) {
    return gBrightnessScreenTexts[gOptions.language];
}

/* Returns the current language's entry of gScreenAdjustTexts.
   File 2 only. */
s32 get_screen_adjust_text(void) {
    return gScreenAdjustTexts[gOptions.language];
}

/* Returns the current language's entry of gSoundSettingsTexts.
   File 2 only. */
char **get_sound_settings_text(void) {
    return gSoundSettingsTexts[gOptions.language];
}

/* Returns the current language's entry of gSaveLoadSettingsTexts.
   File 2 only. */
s32 get_save_load_settings_text(void) {
    return gSaveLoadSettingsTexts[gOptions.language];
}

/* Returns the current language's entry of gHddSettingsTexts.
   File 2 only. */
s32 get_hdd_settings_text(void) {
    return gHddSettingsTexts[gOptions.language];
}

/* Returns the current language's list of NORMAL, TYPE-B ... TYPE-F (read from the disc).
   File 2 only. */
char **get_costume_names(void) {
    return gCostumeNames[gOptions.language];
}

/* Returns the current language's list of a character's profile (name, job, age, height and weight) (read from the
   disc).
   File 2 only. */
char **get_character_profile_text(void) {
    return gCharacterProfileTexts[gOptions.language];
}

/* Returns the difficulty names in the current language (the save summary shows the saved one).
   File 2 only. */
char **get_difficulty_names(void) {
    return gDifficultyNames[gOptions.language];
}

/* Returns the extra rule names (default, no partner, infinity, nightmare) in the current language.
   File 2 only. */
char **get_extra_rule_names(void) {
    return gExtraRuleNames[gOptions.language];
}

/* Returns the current language's entry of gQuitConfirmTexts.
   File 2 only. */
char **QuitConfirm_GetText(void) {
    return gQuitConfirmTexts[gOptions.language];
}

/* Returns the current language's entry of gButtonHintTexts.
   File 2 only. */
char **get_button_hint_text(void) {
    return gButtonHintTexts[gOptions.language];
}

/* Returns the current language's entry of gInGameOptionsTexts.
   File 2 only. */
char **get_in_game_options_text(void) {
    return gInGameOptionsTexts[gOptions.language];
}

/* Returns the current language's entry of gSaveConfirmTexts.
   File 2 only. */
char **SaveConfirm_GetText(void) {
    return gSaveConfirmTexts[gOptions.language];
}

/* Returns the current language's list of achieved items and obtained SP items, CHARACTER, DIFFICULTY, PLAY TIME
   (read from the disc).
   File 2 only. */
char **get_achievement_list_text(void) {
    return gAchievementListTexts[gOptions.language];
}

/* Returns the current language's list of basic data: play time, result points, moved distance, survival rate (read
   from the disc).
   File 2 only. */
char **get_character_log_basic_text(void) {
    return gCharacterLogBasicTexts[gOptions.language];
}

/* Returns the current language's entry of gCharacterLogScenarioTexts.
   File 2 only. */
s32 get_character_log_scenario_text(void) {
    return gCharacterLogScenarioTexts[gOptions.language];
}

/* Returns the current language's entry of gCharacterLogBattleTexts.
   File 2 only. */
s32 get_character_log_battle_text(void) {
    return gCharacterLogBattleTexts[gOptions.language];
}

/* Returns the current language's entry of gCharacterLogAchievementTexts.
   File 2 only. */
s32 get_character_log_achievement_text(void) {
    return gCharacterLogAchievementTexts[gOptions.language];
}

/* Returns the current language's entry of gCharacterLogSpItemTexts.
   File 2 only. */
char **get_character_log_sp_item_text(void) {
    return gCharacterLogSpItemTexts[gOptions.language];
}

/* Returns the current language's entry of gCharacterLogMenuTexts.
   File 2 only. */
s32 get_character_log_menu_text(void) {
    return gCharacterLogMenuTexts[gOptions.language];
}

/* Returns the current language's list of tab names: basic, battle and cooperation, scenario (read from the disc).
   File 2 only. */
char **get_character_log_tab_text(void) {
    return gCharacterLogTabTexts[gOptions.language];
}

/* Returns the current language's list of 'this game contains violent scenes and grotesque expressions' (read from
   the disc).
   File 2 only. */
char **get_violence_warning_text(void) {
    return gViolenceWarningTexts[gOptions.language];
}

/* Save screen 4 (SaveScreen_RunF2 runs it with the save work): ends at once. Returns 0.
   File 2 only. */
s32 func_001C50A0(void *w) {
    return 0;
}

/* Empty function.
   File 2 only. */
void func_001CCB60(void) {
}

/* Empty function.
   File 2 only. */
void func_001CCB70(void) {
}

/* CngExitSession: in-game network library, exit session.
   Empty function.
   File 2 only. */
void CngExitSession(void) {
}

/* Empty function.
   File 2 only. */
void func_001D30E0(void) {
}
