/* BOTH GAMES | include > engine_not_sorted_yet_f2_decls.h */
#ifndef ENGINE_NOT_SORTED_YET_F2_DECLS_H
#define ENGINE_NOT_SORTED_YET_F2_DECLS_H

#include "common.h"
#include "drawlist.h"
#include "options.h"
#include "recordlog.h"
#include "model.h"
#include "object.h"

/* The same table as WorldState.area, reached by its own address (the original does both, as File 1 does with
   D_0048B7B0 and WorldState.area[2]). */
extern u16 D_00490810[4][0x80];
extern u8 D_0024AF3C[3];    /* by group - 1: 1 when the group's area changed */
s8 Enemy_IsTypeAllowed(s32 id);
extern char D_0035F850[];
void start_timed_text(s32 n);
extern s32 Ingame_RenderFrameF2[];
void Camera_SetDefaults(void);
void clear_shadow_queue(void);
void Movie_SetFullScreenVram(void);
s32 func_1D30E0();
extern u8 D_003137B2[];
extern s32 D_0024B000;
extern f32 D_003134D0[3];
void compute_shadow_normals(void *obj);
/* Whether o is the character id names: model (id & 0xFFF) - 1, or without one the kind (id >> 12). */
extern SavedRecord D_00866EC0[];
extern u8 D_00490109[]; /* facts collected */
extern f32 f2_D_0035B6D0[]; /* per gGame.unkBA % 4 */
extern f32 f2_D_0035B6B0[]; /* per flags: unk44 and unk45 still clear */
extern f32 D_002492C0;
extern u8 D_0049010C[]; /* per player */
extern u8 D_00308095[]; /* a last factor in tenths (0: none) */
extern f32 f2_D_0035B6C0[]; /* per gGame.unkBA % 4 */
extern f32 f2_D_0035B6E0[]; /* per players down */
extern f32 f2_D_0035B6A0[]; /* per flags: unk44 and unk45 still clear */
extern DrawObjFull D_0047CE30[];
extern DrawObjFull D_0047DF30[];
extern u8 D_003896A7[]; /* the time band reached */
extern s32 *f2_D_0035BD00[]; /* per gGame.unkBA % 4: rows of six band times (mode 1) */
extern s32 *D_0035C2D0[]; /* (the other modes) */
extern s32 *D_0035C8A0[]; /* (the other modes, while gFilesFromHddOption) */
/* per kind, each entry's steps (0xFF in the low byte ends; the next its argument) */
extern u32 **D_0035DA40[];
extern u16 *D_0035DAE0[];       /* description lists, each ended by 0xFFFF */
extern u8 D_0035DB00[][2]; /* kind 1's entries below 0x16: the byte of the record from 0x8 on ... */
extern u8 D_0035DB01[][2]; /* ... and its bit (the same table, addressed by its own symbol) */
extern u8 D_0035DB30[][5]; /* and from 0x16 on: up to five unlock files each (0xFF none) */
extern u16 D_0038AE28[];
s32 Score_CalcTotalF2(u8 k);
s32 Score_CalcScenarioF2(u8 k);
s32 can_show_player(DrawObjFull *p);
f32 Player_GetVirusPercent(void);
void MatchPlayer_SetStateByCode(s32 state, u16 code, s32 id);
void set_session_time_clamped(s32 t);
void clamp_time_value(u32 t);
void func_7D4ED0(s8 *kind, s8 *num);
extern s32 D_0021C0B0[];
extern s32 D_0021CC40[];
extern s32 D_0024AD34;
extern s32 D_0024AD48;
extern s32 D_00281E10[];
extern s32 D_002F8894[];
extern s32 D_003130D8[];
extern s32 D_003130EC[];
extern s32 D_00313100[];
extern s32 D_00318334[];
extern s32 D_00325930[];
extern s32 D_490C24[];
void f2_func_001B2B50(u8 group);
#include "capcom/render_state.h" /* flSetRenderState */
void set_frame_wait(s32);
void flSndAllStop(void);
void stop_three_stream_channels(void);
void clear_heap_checkpoints(void);
void set_blend_mode(s32 a, s32 b);
void merge_save_flags_into_game_state(s32);
void release_cached_models(void);
void release_all_motion_cache_tokens(void);
void release_all_motion_resources(void);
void apply_saved_options(void);
void reset_update_patch_pointers(void);
s32 Profile_DecodeInPlace();
void TexCache_FreeAll(void);
s32 func_344AD0();
s32 func_5BE900();
s32 func_5BF7B0(s32, s32);
void release_list_channels_and_flush(void);
s32 rescache_lookup_current(s32);
extern s32 gUpdatePatchWork[];
void restore_saved_options_from_block(s32);
void copy_game_state_from_block(s32);
extern u8 sbuff[]; /* the sound driver's send buffer (ended by 0xFF) */
extern u8 gOptionsLanguage[]; /* (Options) the language */
extern char ***D_0021EC60[]; /* per language: each text is a list of lines */
extern char *D_0021F0A0[];
void set_text_no_shadow(s32 a);
s32 flPS2SendRenderState_ALPHA(u32 state, u32 context);
extern char gExtraSaveBlock[];
extern s32 D_0024AE18;
extern s32 D_00249564;
extern u8 D_00325921[];
void mcsls_set_status(s32 status);
extern s8 D_0024AEF4;
extern s8 D_0024AEF0;
extern s8 D_0024AEEC;
extern s8 D_0024AEE8;
extern char D_002479B8[];
extern u8 D_003181D6[];
extern u8 gLastNetOverlay[];
extern s8 D_73DED1[]; /* (GAME.BIN) */
extern s8 D_73E000[]; /* (GAME.BIN) */
u16 RoomSound_FindAtPoint(f32 *pos); /* (GAME.BIN) */
u16 func_005445D0(f32 *pos); /* RoomSound_FindAtPoint, as main's code names it (main links without the game's list) */
extern s32 *D_0021E9F0[];
extern s32 D_0021EA20[];
extern char D_0023DDB0[];
extern u8 D_48C001[];
s32 query_stream_channel(s32 a, s32 b);
extern u8 D_0021BFE0[];
extern u8 D_0021C020[];
extern u8 D_0021C060[];
extern u8 D_0021C0A0[];
extern u32 D_0021C100[];
extern u8 D_002493E0[4];
extern u8 D_002493E8[8];
extern u8 D_0021C110[]; /* 16 groups of 5 item ids, 0xFF ending a short one */
extern u8 D_002493F0[8];
extern u32 D_0021C0E0[4];
extern u32 D_0021C0F0[4];
extern u8 D_00311D53[]; /* unlock flags */
extern u8 *D_0031383C[];
void copy_saved_option_bytes(void *dst);
void SystemSave_CopyTo();
extern s32 D_003130BC[];
extern u8 D_00311D51[];
extern u8 D_00311D54[];
extern u8 D_0021BF00[];
void set_starting_flag_bits(void);
s32 func_34E4B0();
char *get_default_character_name_unchecked(s32 n);
char *get_alternate_character_name(s32 n);
void forward_analog_select_switch(s32 on);
u8 is_known_pad_in_port0(void);
extern s32 D_00316094[];
extern s32 D_00308E18[];
extern s32 D_00308DA4[];
extern s32 D_00308D84[];
extern s32 D_00308D94[];
extern s32 D_00308E1C[];
extern char D_00308DC4[];
extern char gCardPathFmt[];
extern char D_00316010[];
extern s32 D_0031607C[];
extern char D_00247948[];
s32 func_5895C0(u8 a);
void func_6905D0();
extern u16 D_490910[]; /* (GAME.BIN) */
extern u16 D_490A10[]; /* (GAME.BIN) */
extern u16 D_490B10[]; /* (GAME.BIN) */
extern u16 D_490C10[]; /* the three stage kinds that group rooms (GAME.BIN) */
extern char D_00247988[];
extern char D_00247998[];
extern char D_002479A8[];
s32 blend_layer_pose(FlBone *n, f32 t, f32 inv, s32 id);
extern char D_002478B0[];
extern char D_00247810[];
extern s32 D_0021FAD0[4]; /* the four pictures' offsets in the unpacked file */
extern char D_00247840[];
extern char D_00247868[];
extern char D_00247880[];
extern char D_002478A0[];
void func_543780(void *p);
extern u8 D_4747E0[];
extern u8 D_47BD25[];
extern s32 gSoundFalloffTables[];
extern s8 D_00249429;
extern s8 D_00247710[];
extern char D_00247720[];
s32 lookup_font_codepoint(DrawList *dl, u32 c);
s32 is_glyph_in_range(DrawList *dl, u32 glyph);
extern char D_00231CB8[];
extern char D_00231CC0[];
s32 strcmp();
extern s16 D_47BF12[];
s32 request_stream_or_prior_transition();
s32 set_stream_channel_level(s32 n, s32 vol);
extern char D_002474D0[];
extern char D_00247500[];
extern s32 D_00313868[];
extern char **gCostumeNames[];
extern char **gCharacterProfileTexts[];
extern s32 gOptionsMenuTexts[];
extern char **gButtonActionNames[];
extern char ***gButtonLayoutLists[];
extern char **gBrightnessScreenTexts[];
extern s32 gScreenAdjustTexts[];
extern s32 gHddSettingsTexts[];
extern char **gDifficultyNames[]; /* per language: the difficulty names */
extern char **gExtraRuleNames[]; /* per language: the extra rule names */
extern char **gQuitConfirmTexts[];
extern char **gButtonHintTexts[];
extern char **gInGameOptionsTexts[];
extern char **gSaveConfirmTexts[];
extern char **gAchievementListTexts[];
extern char **gCharacterLogBasicTexts[];
extern s32 gCharacterLogScenarioTexts[];
extern s32 gCharacterLogAchievementTexts[];
extern char **gCharacterLogSpItemTexts[];
extern s32 gCharacterLogMenuTexts[];
extern char **gCharacterLogTabTexts[];
extern char **gViolenceWarningTexts[];
extern s32 D_00281E08[];
extern char **gSoundSettingsTexts[];
extern s32 gSaveLoadSettingsTexts[];
extern s32 gCharacterLogBattleTexts[];
extern u8 D_00307FD0[];
s32 SoundBank_ServiceQueueF2();
extern u32 D_00389698[]; /* events done */
s32 flPS2ReleaseSystemMemory(s32);

#endif
