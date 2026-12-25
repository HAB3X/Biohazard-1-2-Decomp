/* BOTH GAMES | include > files_and_map_3_decls.h */
#ifndef FILES_AND_MAP_3_DECLS_H
#define FILES_AND_MAP_3_DECLS_H

#include "common.h"
#include "thing.h"

/* The suspend question's state, in the menu state at gMenu. */
typedef struct {
    u8 step;               /* 0x0: 0 set-up, 1 asking, 2 saving, 3 done */
    u8 choice;             /* 0x1: the answer under the cursor, 0 yes and 1 no */
    u8 unk2[0x33C1 - 2];
    u8 autosave;           /* 0x33C1: gAutosaveOn when the save started */
} SuspendMenu;

extern u8 gHasSuspendedGame[];

extern char D_0070DFF0[];   /* "YES/" */
extern char D_0070DFF8[];   /* "NO" */
void capture_game_state(void); /* submain capture_game_state; game code reaches it by address */
void Card_SetUpScreen(s32 a, s32 b);

extern char D_0070DFF8[];   /* "NO" */
void capture_game_state(void); /* submain capture_game_state; game code reaches it by address */
void Card_SetUpScreen(s32 a, s32 b);

extern u8 gAutosaveOn[];

extern char *D_0023B238[2]; /* the two lines of the question */
extern char D_0070DFE0[];   /* "YES" */
extern char D_0070DFE8[];   /* "/NO" */
extern char D_0070DFF0[];   /* "YES/" */
extern char D_0070DFF8[];   /* "NO" */
void capture_game_state(void); /* submain capture_game_state; game code reaches it by address */
void Card_SetUpScreen(s32 a, s32 b);

extern char D_0070DFE0[];   /* "YES" */
extern char D_0070DFE8[];   /* "/NO" */
extern char D_0070DFF0[];   /* "YES/" */
extern char D_0070DFF8[];   /* "NO" */
void capture_game_state(void); /* submain capture_game_state; game code reaches it by address */
void Card_SetUpScreen(s32 a, s32 b);

extern char D_0070DFE8[];   /* "/NO" */
extern char D_0070DFF0[];   /* "YES/" */
extern char D_0070DFF8[];   /* "NO" */
void capture_game_state(void); /* submain capture_game_state; game code reaches it by address */
void Card_SetUpScreen(s32 a, s32 b);

s32 SaveScreen_Run(void);

s32 McActResult();

extern s8 gMenuPlayerHealth[];     /* per player: the health level */
extern s8 gMenuPlayerVirus[];     /* per player: the virus level */

s32 Player_GetHealthLevel(s32 i);

extern u8 gMenuPlayerIcon[];     /* per player: the pose icon */
extern s8 gMenuPlayerHealth[];     /* per player: the health level */
extern s8 gMenuPlayerVirus[];     /* per player: the virus level */

s32 Player_GetHealthLevel(s32 i);

extern u16 gOptionsRoom[];

s32 Player_GetVirusLevel(s32 player);

#ifdef VERSION_F2
s32 SaveScreen_RunF2(void);
void Card_SetUpScreenF2(s32 a, s32 b);
void SuspendedGame_Clear(void);
void clear_extra_save_block(void);
void EnemySet_StepCounter(s32 n);
void register_unique_render_callback_up(void (*draw)());
void unregister_render_callback(void (*draw)());
void draw_yes_no_question();
void build_save_summary_text(void);
#endif

#endif
