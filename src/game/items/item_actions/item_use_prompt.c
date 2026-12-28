/* BOTH GAMES | game > items > item actions > item_use_prompt.c */
/* The yes-or-no question a story item asks before it is used, such as "Use the key?".

   Games: Both games.
   Versions: Japanese. */
#include "common.h"
#include "job.h"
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
void Job_Clear(Job *j);

/* Asks the player a yes-or-no question, and on a yes sets a story flag.

   What the player sees: the game holds the character still and shows the question with Yes and No. Yes shows the new
   file the player got and sets the flag; No shows the "nothing happened" line. Either way the character is free again.
   When the game runs it: once a frame while the question's job runs (from the game's job table, game_ptr_tables_f1.c).
   In: j, the job: args[0] the story flag, args[1] the question's text.

   Steps (j->step):
     0  open the Yes/No choice
     1  wait for the answer, showing the question and holding the character still (reaction 5, queued each frame)
     2  yes: show the file and set the flag
     3  no: show the game's short message 24 (0x18, the "nothing happened" line) for 60 frames (2 seconds at 30 a
        second)
     4  free the character and end the job (also at once whenever the byte D_0048C01D[0] is set; what sets it is not
        worked out yet)
   Name: worked out from what it does.

   Games: Both games.
   Versions: Japanese. */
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
        Job_Clear((Job *)j);
        break;
    }
}
