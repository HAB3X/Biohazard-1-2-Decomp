/* BOTH GAMES | game > game flow > game setup > game_setup_from_select.c */
/* The yes/no questions (the prompt words, showing a question, the choice and its cursor box), a route-list lookup
   and an enemy set release.
   Games: Both games.
   Versions: Japanese. */
#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "gamedecl.h"
#include "netwk_lobby_screens.h"
#include "engine_sound_decls.h"
#include "game_talk_speech_decls.h"
#include "engine_drawing_decls.h"
#include "game_setup_from_select_decls.h"
#include "ctrl.h"
#include "enemy.h"
#include "world_state.h"


/* A job as Prompt_StartChoice sees it. */
typedef struct {
    u8 unk0[4];
    s8 result;          /* 0x04 */
    u8 unk5[0xC - 0x5];
    s16 side;           /* 0x0C */
    u8 unkE[2];
    s16 timer;          /* 0x10 */
} SideJob;

typedef struct {
    s16 x0, y0, x1, y1;
    u32 color;
} SpriteBox;

extern s32 gJobHooks[];        /* (the job hooks: hook 0's first word) */
void display_at_most_two_indexed_resource(s32 msg, u16 color, s32 mode);
void display_two_cached_confirmation_strings(u16 color);
void create_text_message_unless_suppressed(s32 a, s32 x, s32 y, s32 color, s32 size, u8 *text);
void draw_choice_cursor();
void Job_Hook(s32 a, SideJob *j, void (*fn)(SideJob *j));
void route_six_byte_type_six_two_argument(u8 i, s8 v);
#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
#define PROMPT_SIZE 0x40
#else
#define PROMPT_SIZE 0x28
#endif

/* Finds which route list an enemy set in room room uses. It looks through the groups of enemy sets loaded for the
   scenario (two in File 1, three in File 2; their kinds are in gWorldState.type) for the first of kind type, and
   answers that group's number for the room (from the rows of gWorldState.area, starting at row 2 in File 1 and row 1
   in File 2); 0xFFFF when no group matches. EnemySet_FindRouteList (rooms_route_lists.c) calls it, so the enemies
   walk the routes their room gives them. The name is a fan's machine-like label.
   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: File 1 looks at two sets from area row 2; File 2 at three from row 1.
   Games: Both games.
   Versions: Japanese. */
u16 lookup_halfword_from_one_two_matching(s8 type, s16 room) {
    s8 i;

    for (i = 0; i < VER(2, 3); i++) {
        if (type == gWorldState.type[i]) {
            return gWorldState.area[VER(2, 1) + i][room];
        }
    }
    return 0xFFFF;
}

/* Copies the yes/no prompt words (Yes, No and the like) into their own slots, each cut to 38 characters, when a
   scenario loads; the questions show them later.
   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: File 1 copies 10 strings, File 2 11.
   Games: Both games.
   Versions: Japanese. */
void Prompt_CachePromptStrings(void) {
#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
    s32 j;    /* match: the PAL and US registers come out with j and n the other way round */
    s32 i;
    char *src;
    s32 n;
#else
    s32 n;
    s32 i;
    char *src;
    s32 j;
#endif
    char *dst;

    for (i = 0; i < VER(10, 0xB); i++) {
        src = get_interaction_prompt_string(D_006D5F20[i]);
        n = strlen(src);
        if (n >= 0x27) {
            n = 0x26;
        }
        dst = D_0070E2B0[i];
        gPromptStrings[i] = dst;
        for (j = 0; j < n; j++) {
            *dst++ = *src++;
        }
        *dst = 0;
    }
}

/* Shows question msg in color, without the yes/no words. The code locks call it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void Prompt_ShowMessage(s32 msg, u16 color) {
    display_at_most_two_indexed_resource(msg, color, 0);
}

/* Shows question msg in color with the yes/no words under it. Every yes/no job calls it each frame while its
   question is up.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void Prompt_ShowMessageAndConfirm(s32 msg, u16 color) {
    display_at_most_two_indexed_resource(msg, color, 0);
    display_two_cached_confirmation_strings(color);
}

/* Draws the first one or two of n text lines at x, y in color, the second 0x16 (22) pixels lower. The code locks
   call it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void Prompt_DrawLines(u8 **lines, u16 color, u8 n, s32 x, s32 y) {
    if (n--) {
        create_text_message_unless_suppressed(0, x, y, color, 0x18, lines[0]);
        if (n) {
            create_text_message_unless_suppressed(0, x, y + 0x16, color, 0x18, lines[1]);
        }
    }
}

/* Starts a yes/no choice for job j with side side picked (0 yes, 1 no): the first 15 frames (half a second at 30 a
   second) take no answer. It sets the colour byte (the third character) of both words to 0x37, and asks the job to
   draw the choice cursor each frame (Job_Hook).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void Prompt_StartChoice(SideJob *j, s8 side) {
    j->side = side;
    j->timer = 0xF;
    gPromptStrings[side][2] = 0x37;
    gPromptStrings[side ^ 1][2] = 0x37;
    Job_Hook(0, j, draw_choice_cursor);
}

/* Each frame of a yes/no choice: after its first 15 frames, left (menu bit 4, CTRL_MENU_LEFT) picks yes and right
   (bit 8) or the back button (bit 0x10) picks no, with a sound; the action button (bit 0x20) takes the answer, so the
   result becomes yes or no (the step numbers the job gives). Answers the result, which stays as it was until then. It
   marks hook 0 in use (gJobHooks[0] = 1) and keeps the cursor drawn.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s8 Prompt_StepChoice(SideJob *j, s8 yes, s8 no) {
    u8 old;

    if (j->timer != 0) {
        j->timer--;
        return j->result;
    }
    old = j->side;
    if (*(s32 *)gGame.unkC0 & 0x20) {
        if (j->side == 0) {
            j->result = yes;
        } else {
            j->result = no;
        }
        play_bank_sound_default(0xC, 0);
    } else {
        if (*(s32 *)gGame.unkC0 & 0x10) {
            j->side = 1;
        } else if (gMenuPad.pressed & 8) {
            j->side = 1;
        } else if (gMenuPad.pressed & 4) {
            j->side = 0;
        }
        if (j->side != old) {
            play_bank_sound_default(0xB, 0);
        }
    }
    gJobHooks[0] = 1;
    Job_Hook(0, j, draw_choice_cursor);
    return j->result;
}

/* Lets waiting enemies come in (v 1) or holds them (v 0): finds the first enemy set of group group with number sub,
   sets its "may start" mark (released, byte 0x2E of the set's record, hence "record2e" in the fan's name) to v and
   tells the other players. A room script command calls it; you see the zombies of that set start to move.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void set_first_matching_record2e_and_emit(u8 group, u8 sub, s8 v) {
    s16 i;
    EnemySet *s = gEnemySets;

    for (i = 0; i < gGame.enemySetCount; i++, s++) {
        if (s->flag == group && s->groupNumber == sub) {
            s->released = v;
            route_six_byte_type_six_two_argument(i, v);
            return;
        }
    }
}

/* Draws the yes and no words side by side at (392, 408) and (464, 408) on screen, in color. The item text tasks call
   it (update_item_text_task, Item_RunTextTask) while a yes/no question about an item is up. The name is a fan's
   label.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void display_two_cached_confirmation_strings(u16 color) {
    create_text_message_unless_suppressed(0, 0x188, 0x198, color, 0x18, (u8 *)gPromptStrings[0]);
    create_text_message_unless_suppressed(0, 0x1D0, 0x198, color, 0x18, (u8 *)gPromptStrings[1]);
}
#if defined(VERSION_F1_PAL) || defined(VERSION_F1_US)
#define GRID_CELL_WIDTH 12
#else
#define GRID_CELL_WIDTH 24
#endif

/* Draws a box in color round w by h cells of 24 pixels at x, y. The choice cursor is drawn with it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void Prompt_DrawBox(s16 x, s16 y, s16 w, s16 h, u32 color) {
    SpriteBox b;

    b.x0 = x - 3;
    b.y0 = y - 1;
    b.x1 = x + w * GRID_CELL_WIDTH + 5;
    b.y1 = y + h * 24 + 3;
    b.color = color;
    Sprite2D_DrawRectScreen(&b);
}
