/* BOTH GAMES | include > results_players.h */
#ifndef RESULTS_PLAYERS_H
#define RESULTS_PLAYERS_H

/* The results screen of an online game: the page with our result and the list of the other players. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "result_work.h"
#include "src/game/game_flow/room_change/game_phases.h"

typedef struct {
    s16 x;
    s16 y;
} TextPos;

typedef struct {
    char v[7];
} RankLetters;

/* What the results show of a finished game. */
typedef struct {
    u8 pad0[4];
    s32 points;             /* 0x04 */
    u8 pad8[0x48 - 0x8];
    u32 events[2];          /* 0x48: a bit per event seen */
    u8 pad50[5];
    u8 bestPoints;          /* 0x55: the points are a new record */
    u8 bestTime;            /* 0x56: and the time */
    u8 rank;                /* 0x57: the time's row of the rank letters */
    u16 notes;              /* 0x58: (File 2) a bit per note to show */
} GameScore;

extern GameScore gScoreRecords;
extern ResultWork *gResultWork;
extern Character gPlayers[];
extern s32 gMenuPad[];
extern s32 gMenuPadRepeat[];

extern u32 gResultHeadingColor[];
extern u32 gResultTextColor[];
extern u32 gResultRecordColor[];
extern ScreenSprite gPlayersModePageRows[];
extern ScreenSprite gPlayersModePageBoxes[];
extern ScreenSprite gPlayersModePageTimeRecord[];
extern ScreenSprite gPlayersModePagePointsRecord[];
extern ScreenSprite gPlayersPageMarkOn[];
extern ScreenSprite gPlayersPageMarkOff[];
extern ScreenSprite gPlayersPageLabels[];
extern ScreenSprite gPlayersPageButton[];
extern ScreenSprite gPlayersListRows[];
extern ScreenSprite gPlayersListHeading[];
extern ScreenSprite gPlayersListBoxes[];
extern TextPos gPlayersModePageTextPos[];
extern TextPos gPlayersListTextPos[];
extern RankLetters gPlayersModePageRanks;
extern s16 gPlayersListRoomX;
extern s16 gPlayersListRoomY;
extern char gPlayersPagePercentFmt[];
extern char gPlayersPageTimeFmt[];
extern char gPlayersPageNumberFmt[];
extern char gPlayersModePagePointsFmt[];
extern char gPlayersListRoomFmt[];
#ifdef VERSION_F2
extern char gPlayersPagePercentWideFmt[];
#else
extern ScreenSprite gPlayersPageRows[];
extern ScreenSprite gPlayersPageBoxes[];
extern ScreenSprite gPlayersPageTimeRecord[];
extern ScreenSprite gPlayersPagePointsRecord[];
extern TextPos gPlayersPageTextPos[];
extern RankLetters gPlayersPageRanks;
extern char *gPlayersPagePointsLabel;
extern char *gPlayersListNobody;
extern s32 gResultPageScenarios[];
extern char gPlayersPageStrFmt[];
extern char gPlayersPageBlank[];
extern char gPlayersPagePointsFmt[];
extern char gPlayersListFullText[];
extern char gPlayersListShownText[];
extern char gPlayersListHiddenText[];
extern char gPlayersListMarkedText[];
extern char gPlayersListState0Text[];
extern char gPlayersListState1Text[];
extern char gPlayersListState2Text[];
#endif

void ResultScreen_DrawFrame(void);
void ResultScreen_DrawPictureCursor(u16 n);
void ResultScreen_CountEntries(void);
u16 NpcRecord_FindIndex(u16 id);
char *get_alternate_character_name(s32 n);
char *get_scenario_name(s32 n);
char *get_mode_and_difficulty_label(s32 a);
char **get_results_heading_group(s32 n);
s32 can_show_player(DrawObjFull *o);
void MatchPlayer_SetFlag(s32 character);
s32 count_free_name_rows(void);
s32 lookup_session_name(char *id, char *handle);
void request_bank_twelve_sound_by_event(s32 n);
void configure_stream_channel_level_ramp(s32 channel, s32 level, s32 frames);
void stop_three_stream_channels(void);
void release_assets_by_key_range(s32 key, s32 n);
#ifdef VERSION_F2
char *strchr(const char *s, s32 c);
char *strcat(char *to, const char *from);
u8 Score_GetEventsFoundPercent(void);
s32 Score_FindResultPage(s32 scenario);
char **get_result_page_words(s32 n);
s32 MatchPlayer_GetNamesByCode(s32 character, s32 npcModel, void *id, void *handle);
s32 request_stream_or_prior_transition(s32 channel, s32 stream, s32 a);
void register_unique_render_callback_up(void (*fn)(void));
void unregister_render_callback(void (*fn)(void));
void ResultScreen_Update(void);
#else
s32 MatchPlayer_GetNames(s8 character, void *id, void *handle);
s32 start_ADXT_archive_member(s32 channel, s32 file, s32 a);
void ResultScreen_DrawPlayersPage(void);
void ResultScreen_DrawPlayersDifficulty(void);
void ResultScreen_DrawStatsPage(void);
void ResultScreen_DrawEventList(void);
#endif

#endif
