/* BOTH GAMES | include > menus_title_screen_decls.h */
#ifndef MENUS_TITLE_SCREEN_DECLS_H
#define MENUS_TITLE_SCREEN_DECLS_H

#include "common.h"
#include "collection.h"
#include "sprite2d.h"
#include "demoui.h"
#include "object.h"
#include "menus_title_screen_types.h"
#include "options.h"

void Collection_SetFlag(s32 row, s32 n, s32 on);
void Shop_DrawTitle(void);
void draw_filled_rectangle(Rect2D *r, s32 z);
void draw_scrolling_menu_background(void);
void draw_scrolling_menu_background_part(void);
void draw_shaded_boxes(MenuText2 *t, s32 unused, s32 n, u32 c0, u32 c1, u32 c2, u32 c3);
void Shop_GoToState4(ShopWork *w);
void Shop_GoToState5(ShopWork *w);
void Shop_BackToState2(ShopWork *w);
void Collection_BuffersReadyHook(void);
void CollectionScreen4_Leave(void);
s32 CollectionScreen4_Run(void);
void CollectionScreen5_Leave(void);
s32 CollectionScreen5_Run(void);
void CollectionScreen6_Leave(void);
s32 CollectionScreen6_Run(void);
void Viewer_Start(s32 all);
void Viewer_UpdateCamera(void);
void Viewer_DrawCharacters(void);
s32 DemoCut_Start(s32 n);
void Title_StopDemoMusicAndMovie(void);
void Title_SaveDemoOptions(void);
void Title_ApplyDemoOptions(void);
s32 Title_MoveListCursor(u16 pad, s32 cur, s32 n, s32 step);
s32 Title_MoveListCursorWrap(u16 pad, s32 cur, s32 n, s32 step);
void Title_DrawColourGrid(void);
void Puzzle_Draw(void);
void Collection_UnlockEntry(u32 n);
void Title_DrawPictureB(void);
void Render_EmptyCallbackF2(void);
s32 Title_GetSecondUnlockBit(s32 n);
void Title_ClearScreenWork(void);
void Lists_StopMusicAndMovie(void);
s32 Title_MoveListCursorF2(u16 pad, s32 cur, s32 n, s32 step);
s32 Cursor_MoveClamped(u16 pad, s32 cur, s32 n, s32 step);
void Lists_StopAudioAndFont(void);
s32 is_demo_cutscene_done(void);
s32 is_demo_stream_ready(void);
s32 is_hdd_option_disabled(void);
void publish_secondary_scene_color(void);

void Fade_ResetAll(void);
void Loading_DrawPictureThrice(void);
void Movie_PlayDemo(s32 which);  /* SUBMAIN: an attract movie */
void Movie_PlayTitle(void);   /* SUBMAIN: start the movie */
void Movie_StartMenuLoop(void);   /* SUBMAIN: the menu's background movie */
s32 Sprite2D_DrawTexTriScreen(Tri2D *t);
void abort_hdd_install();
void adxm_lock_counted(void);
void adxm_unlock_counted(void);
void apply_saved_options(void);
u32 convert_color_to_half_intensity(u32 c, s32 alphaOnly);
char **get_scenario_description_lines(s32 file);                        /* a file's description lines */
void go_to_network_screens(void);       /* start the game (network) */
void init_hdd_install_job();
void load_scenario_movie_archive(void);
extern f32 kGpTwoPi;          /* pi * 2 (gp) */
extern f32 kWheelTwoPi;          /* 2 pi */
extern f32 kPointTwo;          /* 0.2: how fast the pictures come in */
extern s16 D_0023A438[2];       /* where the costume name goes */
extern char *D_0023A440[2];     /* the partner choices' names */
extern s16 D_0023A458[4];       /* the corner frame: x, y, w, h */
extern s32 gDemoMusicPart;          /* which part of the demo's music is playing */
extern s16 D_002F88CC[];
extern u8 gBootInfoTitleCursor[];
extern u8 D_00301D7F[];
extern u8 D_003065C2[];         /* (Options) */
extern u8 D_003065C3[];     /* (Options) */
extern u8 D_0030665B[];         /* (Options) */
extern u8 gTitleTexIds[];
extern u8 D_00558073[];
extern u8 D_0055807D[];
extern u8 *D_00558300[];        /* per scenario: for each player character, the two partners the game gives */
extern char *D_00558318[];      /* costume names */
extern char *D_00558330[];      /* profile text, five lines per character */
extern s16 D_005583F0[5][3];    /* the profile lines: x, y, font size */
extern char *D_00558410[];      /* debug: file names */
extern UiDef D_00558494;        /* an empty file */
extern UiDef D_005584A8[];      /* the select screen's pictures */
extern UiDef D_00558B28[];     /* the character selection pictures after D_005589C0's (select_layout_f1.c) */
extern s16 gCharWheelPlaces[][2];     /* the character wheel's places */
extern s16 D_005594F2[][2];   /* gCharWheelPlaces[][1] through its own symbol */
extern s16 D_00559520[2][5];    /* the costume arrows' places */
extern Sprite2D D_005595B0;     /* the save data picture */
extern char *D_005595D0[4];     /* the question's lines */
extern char *D_005595F0[];      /* debug menu texts */
extern char *D_00559620[];      /* the difficulty names */
extern char *D_00559630[];      /* debug: names for gBootInfo[2], the difficulty */
extern u8 D_0055A400[];        /* the puzzle window's frame (MenuText_DrawList's items) */
extern char D_0055FC70[];       /* "demo/battle.adx" */
extern char D_0055FC80[];       /* "demo/hint.adx" */
extern char D_00560130[];           /* "%s%s" */
extern char D_00560140[];           /* "data\rom\tex\etc\prize\" */
extern char D_00560580[];           /* "data\rom\scene\pit_tex\save.tm2" */
extern char D_005606A0[], D_005606A8[], D_005606B0[], D_005606B8[];   /* yes / no, highlighted or not */
extern char D_00560720[];       /* no items */
extern char D_00560740[];       /* "%3d%%" (found) */
extern char D_00560810[], D_00560828[], D_00560830[], D_00560848[], D_00560850[], D_00560860[],
    D_00560868[], D_00560870[], D_00560880[], D_00560890[], D_00560898[], D_005608A0[], D_005608D0[],
    D_005608E0[];
extern char D_00560930[], D_00560940[], D_00560950[], D_00560970[];
extern char D_00560A58[];       /* "E3-Bio_Mix.adx" */
extern char D_00560A70[];       /* "demo/s414000a.adx" */
extern char D_00560A88[];       /* a voice's file name format */
extern char D_00560AA0[];       /* a music file's */
extern char D_00560AB8[];       /* its extension */
extern char D_00560F68[];
extern char D_00560F70[];
extern char D_00560F80[];
extern u8 gHasSuspendedGame[];         /* (Options) */
extern u8 gOptionsMovieKind[];
#ifdef VERSION_F2
s32 Sprite2D_DrawGradientRect();
void Viewer_LoadCharacterNbd(s32 file, DrawObjFull *o);
void func_001B5090(char *s);
void func_001DAC60(void);
void func_0034E0C0(void);
void Sprite_DrawScrollStrip(f32 u, Sprite2D *s);
void draw_scenario_stepF2(void);
void func_00557DC0(void);
void return_to_main_menu();
extern f32 D_00249214;
extern f32 D_00249218;
extern s32 gSceneMusicState;                  /* the music's state */
extern u8 D_00311D53[];                 /* unlock flags */
extern f32 D_00313590[];
extern u8 D_00491359[];
extern MenuText2 D_005658CE[];
extern char *D_00568480[];
extern Sprite2D D_00568AB0;
#endif

extern DemoCut D_0055AAC0[];

#ifdef VERSION_F2
void func_0054FE60(TitleWork *w);
#endif
void begin_render_pass_once(void);
void flCompact(void);
void stop_three_stream_channels(void);
void set_blend_mode(s32 a, s32 b);
void set_active_font_palette_index(s32 clut);
extern u8 gOptionsFontLoaded[]; /* (Options) */
void func_001B69B0(void);
void set_callback_slot_cleanup(s16 slot, void (*onKill)(void));
void load_demo_common_textures(s32 *p);
void release_common_ui_keys_1_to_6(void);
void clear_frame_callbacks(void);
void AreaFade_Start(s32 id);
void configure_stream_channel_level_ramp(s32 a, s32 b, s32 frames);
void Movie_Destroy(void); /* SUBMAIN: stop it */
void prepare_stream_channel_afs_start(s32 stream, s32 a, s32 name, s32 b); /* play an ADX file */
void conditionally_release_stream_start_wait(s32 stream); /* stop an ADX stream */
void start_pad0_vibration(s32 a);
void load_selection_textures_key_4200(s32 *offsets, s32 *tex, s32 n);
void set_current_asset_registry_key(s32 base);
void release_assets_by_key_range(s32 base, s32 n);
void clear_collection_menu_context(void);
s32 load_item_message_event_list(u32 addr);
void Movie_StartSelectLoop(void); /* SUBMAIN: the select screen's movie */
void release_selection_textures(s32 n);
s32 func_0034B0C0(s32 i);
u8 Stats_GetItemsFoundPercent(u8 n);
void Vram_DeleteAllTextures(void);
extern s16 D_0023BB98;
void go_to_game(void); /* start the game (single player) */
extern u8 gSavedOptions[];
void Stream_StopChannel(s32 n);
void Movie_PlayEnding(s32 a);
void restart_stream_backend(s32 n);
s32 pause_ADXT_channel(s32 n);
extern s32 gDemoMusicState; /* the demo's music: 0 none, 1 started here, 2 ... */
void load_scenario_env_archive(s32 scenario);
s32 Movie_QueueContinue(void);
s32 Movie_FindMessageMovieId(const char *name);
s32 Movie_IsRunning(void);
s32 query_stream_channel_start_ready(s32 a);
s32 restore_channel_level_and_unpause(s32 a);
void set_session_byte_3243CD(void);

#ifdef VERSION_F2
s8 func_350660(s32 n);          /* get_hits_per_100_shots */
u8 func_350B80(s32 n);          /* get_count_per_shot */
extern char *D_005581A0[68];
extern UiDef D_00558430[5];     /* a save file's frame, per kind */
extern UiDef D_005589C0[];
extern UiDef D_00559120[];
extern UiDef D_00559190[];
extern s16 D_005593B0[35], D_00559400[35], D_00559450[35], D_005594A0[35];   /* wheel places */
extern s32 D_00559540[27];
extern u8 D_0056896A[];
extern u8 D_0056896B[];
extern u8 D_0056896E[];
extern u8 D_0056896F[];
extern Sprite2D D_00568A38;
extern Sprite2D D_00568A4C;
extern Sprite2D D_00568A88;
extern Sprite2D D_00568A9C;
extern u16 D_00568C10[5];       /* the code */
extern char D_0056C070[];
extern char D_0056C0B0[];
extern char D_0056C0D0[];
extern char D_0056C110[];
extern u16 D_0056CA80[5];       /* the last five buttons pressed (the newest is the last one) */
extern Sprite2D gTitleSprites[14];
#endif

#endif
