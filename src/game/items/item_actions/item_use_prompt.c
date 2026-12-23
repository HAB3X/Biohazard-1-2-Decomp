/* BOTH GAMES | game > items > item actions > item_use_prompt.c */
/* GAME.BIN: the yes-or-no prompt shown before an item is used on something in the room. */
#include "common.h"
#include "ver.h"
#include "object.h"
#include "game.h"
#include "actor_motion_step.h"
#include "engine_text_decls.h"
#include "game_flow_flags_and_messages_decls.h"
#include "menus_inventory_map_and_files_decls.h"
#include "caterpillar_init_f1.h"
#include "gamedecl.h"
#include "game_partner_ai_decls.h"
#include "game_talk_speech_decls.h"

#ifdef VERSION_F2
/* File 2's twin, unnamed there */
#define Job_StepStoryFlagQuestion func_0058F690
#endif

/* The prompt's job: its step, and what it was asked to do at 0x60. */
typedef struct PromptJob {
    u8 pad0[3];
    s8 unk3;                    /* 0x03 */
    s8 step;                    /* 0x04 */
    u8 pad5[0x60 - 5];
    s32 args[2];                /* 0x60: the story flag to set on yes, the question */
} PromptJob;

void Job_WaitIfPlayerBusy(PromptJob *j, s32 phase, s32 mode);
void Prompt_StartChoice(PromptJob *j, s8 side);
s8 Prompt_StepChoice(PromptJob *j, s8 yes, s8 no);
void display_two_cached_confirmation_strings(u16 color);
void create_text_message_unless_suppressed(s32 a, s32 x, s32 y, s32 color, s32 size, char *text);
void Job_Clear(PromptJob *j);

/* Shows the question until the player answers: yes sets the story flag, no shows the "nothing happened" line; either
   way our player is released.
   Both games. */
void Job_StepStoryFlagQuestion(PromptJob *j) {
    s32 *args = j->args;
    DrawObjFull *player;

    Job_WaitIfPlayerBusy(j, 4, 1);
    if (D_0048C01D[0] != 0) {
        j->step = 4;
    }
    j->unk3 = 4;
    player = &gPlayers[gGamePlayerNo[0]];
    switch (j->step) {
    case 0:
        j->step = 1;
        Prompt_StartChoice(j, 1);
        break;
    case 1:
        Prompt_StepChoice(j, 2, 3);
        display_two_cached_confirmation_strings(1);
        create_resource_message_lines(args[1]);
        create_text_message_unless_suppressed(0, 0x50, 0x198, 1, 0x18, get_interaction_prompt_string(0x1A));
        Actor_QueueReaction(&gPlayers[gGamePlayerNo[0]], 5);
        gPlayers[gGamePlayerNo[0]].reactionPending = 2;
        break;
    case 2:
        j->step = 4;
        show_obtained_file(args[0]);
        FlagBank_Set(args[0]);
        break;
    case 3:
        j->step = 4;
        TimedText_ShowMode2WithPriority(0x18, 0x3C, 2);
        break;
    case 4:
        Actor_QueueReaction(player, 0);
        Job_Clear(j);
        break;
    }
}
