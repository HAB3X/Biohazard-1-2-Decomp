/* BOTH GAMES | include > menus_results_decls.h */
#ifndef MENUS_RESULTS_DECLS_H
#define MENUS_RESULTS_DECLS_H

#include "common.h"
#include "sgltext.h"
#include "menus_results_types.h"

extern SglSprite D_0083A8B0[];
extern SglSprite D_0083ABB8[];
void ResultsScreen_Draw(void);
void draw_animated_cursor(void);
void draw_results_note(void);
void draw_single_item_list_page(void);
void draw_single_item_list_page_f2(void);
void draw_single_sprites(SglSprite *s, s32 n, u32 color, s32 opaque);
void draw_single_stats_page_f2(void);
u16 find_single_picture_index(u16 id);
char * get_results_chapter_line(s32 chapter, s32 line);
s32 has_single_script(void);

void draw_menu_backdrop_and_border(void);
#ifndef VERSION_F2
void Results_AddToSystemSave(u8 file);
#endif
char *get_mode_and_difficulty_label(s32 a);
extern u32 D_0023B9A0;
extern u32 D_0023B9A4;
extern u8 D_0048C00D[];
extern SglSprite D_0083A898[];
extern SglSprite D_0083AC30[];
extern SglSprite D_0083AC48[];
extern SglSprite D_0083AEA0[];          /* the arrow up */
extern SglSprite D_0083AEAC[];          /* and down */
extern SglPos D_0083AEC0[];             /* text places: the item share, five items, six facts */
extern SglSprite D_0083AF0C[];
#ifdef VERSION_F1
extern char *D_0023B998;                /* the last line's text */
extern StatsCopy D_0023B9A8;
extern s32 D_00389654[];
extern u8 D_003896A5[];
extern u8 D_003896A6[];
extern u8 D_003896A7[];
extern u16 D_00477984[];
extern u32 D_0083A830[];
extern u32 D_0083A834[];
extern u32 D_0083A838[];
extern u32 D_0083A83C[];
extern SglSprite D_0083A840[];          /* per chapter, its title */
extern SglSprite D_0083AB40[];
extern SglSprite D_0083AB4C[];
extern SglSprite D_0083AB58[];
extern SglSprite D_0083AB9C[];
extern SglSprite D_0083ABA8[];
extern char D_0083B6B8[];
extern char D_0083B6C0[];
extern char D_0083B6F8[];
extern char D_0083B710[];
#endif

#ifdef VERSION_F2
s32 Sprite2D_DrawRectGame();
void func_001DAC80(void);
void Results_AddToSystemSave(u8 block);
s8 func_003505D0(void);
u8 func_00350C40(void);
s32 func_34E4B0(u16 stage);
extern u32 D_0024AB30;
extern u32 D_0024AB34;
extern SglPos gStatsTitlePlace;
extern u32 gStatsTitleColour;
extern StatsCopy gResultsRankLetters;
extern s32 gResultsPointsTotal[];
extern u8 D_0038AE15[];
extern u8 gResultsPointsMarked[];
extern u8 gResultsTimeMarked[];
extern u8 gResultsRankNo[];
extern u8 D_0047C8E0[];
extern u16 D_0047C8F8[];
extern u8 D_00490109[];                 /* facts collected */
extern s32 D_004912B8[];                /* the play time in frames */
extern s8 D_00491347[];
extern u32 gResultsColours[];
extern u32 gResultsHeadingColour[];
extern u32 gResultsMarkedColour[];
extern u32 gResultsGreyColour[];
extern SglSprite gStatsFrameSprites[];
extern SglSprite gStatsPageSprites[];          /* the stats page's pictures, one at a time */
extern SglSprite D_007EEAC0[];
extern SglSprite D_007EEACC[];
extern SglSprite gStatsFixedSprites[];
extern SglSprite gStatsTimeMarkSprite[];
extern SglSprite gStatsPointsMarkSprite[];
extern SglSprite D_007EEBB0[];
extern SglSprite D_007EEBC8[];
extern SglSprite D_007EEE20[];          /* the arrow up */
extern SglSprite D_007EEE2C[];          /* and down */
extern SglPos D_007EEE40[];             /* text places: the item share, five items, six facts, ... */
extern char D_007F26D8[];
extern char gChapterTextPath[];
extern char gNotesPath[];
extern char gResultTexturePath[];
extern char gResultsNamePercentFmt[];
extern char gResultsNamePercentFullWidthFmt[]; /* "%s    %3d％": full-width percent sign */
extern char gResultsNumberFmt[];
extern char gResultsNumberPaddedFmt[];
extern char gResultsNumberSpaceFmt[];
extern char gResultsPeopleFmt[];               /* "    %1d人": the kanji is "people" */
extern char gResultsPercentFmt[];
extern char gResultsPercentFullWidthFmt[];     /* "%d％": the percent sign is the full-width Japanese one */
extern char gResultsPointsFmt[];
extern char gResultsSlashStr[];
extern char gResultsSpaceStr[];
extern char gResultsTimeFmt[];
#endif
void load_item_message_files(s32 a);
extern u32 gScoreRecords[];
char * get_scenario_name(s32 n);
char * get_alternate_character_name(s32 n);
extern u8 D_0048C02A[];
extern u8 D_0048AEA9[]; /* facts collected */

#ifdef VERSION_F2
extern SglSprite D_0083AC90[];
extern s32 D_0083B010[];
extern char D_0083B600[];
extern char D_0083B630[];
extern char D_0083B660[];
extern char D_0083B690[];
extern char D_0083B760[];
#endif

#endif
