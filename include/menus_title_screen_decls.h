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
extern s16 gCostumeNamePlace[2];       /* where the costume name goes */
extern char *gPartnerChoiceNames[2];     /* the partner choices' names */
extern s16 gPuzzleGuideFrame[4];       /* the corner frame: x, y, w, h */
extern s32 gDemoMusicPart;          /* which part of the demo's music is playing */
extern s16 D_002F88CC[];
extern u8 gBootInfoTitleCursor[];
extern u8 gSaveUnlockFlags[];
extern u8 D_003065C2[];         /* (Options) */
extern u8 D_003065C3[];     /* (Options) */
extern u8 D_0030665B[];         /* (Options) */
extern u8 gTitleTexIds[];
extern u8 gTitleLogoTexId[];            /* the menu logo's picture: byte 3 of gTitleTexIds, by its own name */
extern u8 gPressStartTexId[];           /* PRESS START's picture: byte 13 of gTitleTexIds, by its own name */
/* per scenario: for each player character, the two partners the game gives */
extern u8 *gScenarioPartnerPairs[];
extern char *gSelectCostumeNames[];      /* costume names */
extern char *gCharacterProfiles[];      /* profile text, five lines per character */
extern s16 gProfileLinePlaces[5][3];    /* the profile lines: x, y, font size */
extern char *gDebugStartRooms[];      /* debug: file names */
extern UiDef gEmptySaveFile;        /* an empty file */
extern UiDef gSelectPictures[];      /* the select screen's pictures */
/* the character selection pictures after the wheel's (select_layout_f1.c) */
extern UiDef gCharacterPicturesAfterWheel[];
extern s16 gCharWheelPlaces[][2];     /* the character wheel's places */
extern s16 gCharWheelPlacesY[][2];   /* gCharWheelPlaces[][1] through its own symbol */
extern s16 gCostumeArrowPlaces[2][5];    /* the costume arrows' places */
extern Sprite2D gSavePictureSprite;     /* the save data picture */
extern char *gSuspendQuestionLines[4];     /* the question's lines */
extern char *gDebugPartnerNames[];      /* debug menu texts */
extern char *gSelectDifficultyNames[];      /* the difficulty names */
extern char *gDebugSelectDifficultyNames[];      /* debug: names for gBootInfo[2], the difficulty */
extern u8 gPuzzleFrameItems[];        /* the puzzle window's frame (MenuText_DrawList's items) */
extern char kBattleMusicFile[];       /* "demo/battle.adx" */
extern char kHintMusicFile[];       /* "demo/hint.adx" */
extern char kTwoStringsFormat[];           /* "%s%s" */
extern char kPrizeFolder[];           /* "data\rom\tex\etc\prize\" */
extern char kSavePictureFile[];           /* "data\rom\scene\pit_tex\save.tm2" */
extern char kYesWord[], kSlashNoWord[], kYesSlashWord[], kNoWord[];   /* yes / no, highlighted or not */
extern char kNoEventsText[];       /* no items */
extern char kFoundPercentFormat[];       /* "%3d%%" (found) */
extern char kPartnerSelectTitle[], kTriangleMark[], kToPartnerSelectText[], kCrossMark[], kToDifficultyText[],
    kNumberFormat[], kNoNumberText[], kGoToDifficultyText[], kOnThisLineText[], kCircleMark[], kPressText[],
    kPartnerDebugHelp[], kBackHelp[], kCursorMark[];
extern char kDifficultySelectTitle[], kDifficultyLabel[], kDifficultyHelp[], kDifficultyButtonsHelp[];
extern char kOpeningMusicFile[];       /* "E3-Bio_Mix.adx" */
extern char kEndingMusicFile[];       /* "demo/s414000a.adx" */
extern char kVoiceFileFormat[];       /* a voice's file name format */
extern char kMusicFileFormat[];       /* a music file's */
extern char kAdxExtension[];       /* its extension */
extern char kInstallSlash[];            /* the install page's "/" between two numbers */
extern char kInstallTimeLeftFormat[];   /* the install page's "time left": minutes and seconds */
extern char kInstallPercentFormat[];    /* the install page's percent done */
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

extern DemoCut gCutScenes[];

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
s8 func_350660(s32 n);          /* Records_GetClearRate */
u8 func_350B80(s32 n);          /* Records_GetAverageVirusPercent */
extern char *gPrizePictureFiles[68];
extern UiDef gSaveFileFrames[5];     /* a save file's frame, per kind */
extern UiDef gWheelPictures[];
extern UiDef gWheelArrowPictures[];
extern UiDef gEventListPictures[];
extern s16 gWheelX[35], gWheelY[35], gWheelWidth[35], gWheelHeight[35];   /* wheel places */
extern s32 gSelectTextureIds[27];
extern u8 gStartChoiceTexIdA[];
extern u8 gStartChoiceTexIdB[];
extern u8 gCollectionChoiceTexIdA[];
extern u8 gCollectionChoiceTexIdB[];
extern Sprite2D gStartChoiceSpriteA;
extern Sprite2D gStartChoiceSpriteB;
extern Sprite2D gCollectionChoiceSpriteA;
extern Sprite2D gCollectionChoiceSpriteB;
extern u16 gButtonCode[5];       /* the code */
extern char kTitleMusicFileF2[];
extern char kAttractMusicFile1F2[];
extern char kAttractMusicFile2F2[];
extern char kOpeningMusicFileF2[];
extern u16 gLastButtons[5];       /* the last five buttons pressed (the newest is the last one) */
extern Sprite2D gTitleSprites[14];
#endif

#endif
