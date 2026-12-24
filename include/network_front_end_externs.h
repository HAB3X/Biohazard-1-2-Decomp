/* BOTH GAMES | include > network_front_end_externs.h */
#ifndef NETWORK_FRONT_END_EXTERNS_H
#define NETWORK_FRONT_END_EXTERNS_H

#include "common.h"
#include "boot_info.h"

void Fade_ResetAll(void);
extern s16 gMenuPadHeld[];
extern u8 CNFile[];
extern s32 gOptionsWorkMemory[];
void Browser_SetWorkArea();
extern char gBrowserStartUrl[];
extern s8 gBrowserKeepAccount;
extern u8 gBrowserTopMode;
s32 Lobby_RunFrame(void);
void AreaFade_Start(s32);
void McActInit(s32 layout);
void McActMain(void);
int McActResult();
void McActFormatSet(s32 port);
void load_font_and_start_text_list(u32);
void load_named_assets_pair(void);
void Lobby_InitKeyboard(void);
s32 load_lobby_dictionary_into_workspace(void);
extern u8 Lobby_ClearFrameCallbacks[];
extern s32 D_0023C270;
extern u8 gAccountList[];
s32 rescache_lookup_current(s32);
s32 get_selected_room_field(s32);
void clear_frame_callbacks(void);
void Movie_PlaySmallLoop(void);
extern u8 gNetCommonStep[], gNetCommonSub[];
extern s16 D_0031F866[], D_0031F868[];
extern u8 D_0068C5FC[], D_0068C600[], D_0068C602[];
extern u8 D_005F80E0[], D_0035C580[];
extern u8 D_002F88B2[], D_002F88B3[], D_002F88B6[], D_002F88B8[], D_002F88BC[];
extern s32 (*D_005E6AC0[])(void); /* the network menus' tasks, one for each mode of net_common_w */
extern s8 D_0035EEEE[];
extern u8 D_0068C5FE[], gNetReadyFlag[];
extern s16 gNetCommonCursor[];
void Net_work_move();
s32 request_stream_or_prior_transition(s32 n, s32 bgm, s32 c);
void configure_stream_channel_level_ramp(s32 n, s32 a, s32 b);
void stop_three_stream_channels(void);
#ifdef VERSION_F2
s32 func_34E4F0(s32);
void apply_option_flags(void);
#endif

#endif
