/* FILE 2 ONLY | include > title_f2_decls.h */
#ifndef TITLE_F2_DECLS_H
#define TITLE_F2_DECLS_H

#include "common.h"
#include "menus_title_screen_types.h"
#include "ctrl.h"

void func_00551840(void *w);
void run_select_state_machineF2(TitleWork *w);
void run_scenario_stepF2(TitleWork *w, SelectWork *s);
void build_select_listsF2(TitleWork *w);
void SelectScreen_Leave(void *w);
void run_character_stepF2(TitleWork *w, SelectWork *s);
void run_partner_stepF2(TitleWork *w, SelectWork *s);
void SelectScreen_RunDifficultyStepF2(ModeListTask *list, SelectWork *w);
void func_00558430(ModeListTask *list, SelectWork *w);
void func_00558970(ModeListTask *list, SelectWork *w);
void run_select_step_15F2(TitleWork *w, SelectWork *s);
void Title_ClearScreenWork();
void func_0055BC70();
void Movie_StartOptionsLoop(void);
void Movie_StartSelectLoop(void);
void Movie_Destroy(void);
/* match: the callers here were compiled with an int answer (no mask after the call); the function returns a byte */
s32 Movie_GetState(void);
s32 request_stream_or_prior_transition(s32 a, s32 b, s32 c);
void configure_stream_channel_level_ramp(s32 a, s32 b, s32 frames);
extern s32 gMenuPadHeld[];    /* menu controls: held */
extern s32 gMenuPadRepeat[];    /* repeating (title_decls.h reads its low half) */
extern u8 gBootInfoTitleCursor[];
extern u32 gOptionsWorkMemory[];
extern u8 gSaveJustLoaded[];

#endif
