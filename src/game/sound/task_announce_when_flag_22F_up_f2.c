/* FILE 2 ONLY | game > sound > task_announce_when_flag_22F_up_f2.c */
/* A task that waits for event flag 0x22F, File 2.

   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "ver.h"
#include "actor_f2.h"
#include "object.h"
#include "gamedecl.h"
#include "game_flow_flags_and_messages_decls.h"
#include "room_model_turn.h"
#include "world_state.h"
void request_bank1_sound_no_owner(f32 *p, s32 a);

/* A room task of the scenario "Underbelly" (its table D_00750ED0): waits for event flag 0x22F. (Counted on from the
   event flags, bank 6, flag 0x22F runs past that bank's 512 flags into the next one, the game-wide flags: it is
   their flag 0x2F, the value 0x8000 in their second word.) When it is set, the task plays sound 0x29, shows line
   0x21 of the bottom-of-screen text for 60 frames (2 seconds: the text's timer drops by 1 a frame, 30 a second),
   and ends. The line shows only once: flag 0x6B of the world state's flags (the value 0x800 in word 3) remembers
   that it was shown. What sound 0x29 and line 0x21 are has not been checked.

   When the game runs it: once a frame while the task lives. In: task, the task. Out: nothing.

   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void task_announce_when_flag_22F_up(void *task) {
    if (gWorldState.flagBanks[6][17] & 0x8000) {
        request_bank1_sound_no_owner(0, 0x29);
        if (!(gWorldState.flags[3] & 0x800)) {
            gWorldState.flags[3] |= 0x800;
            TimedText_ShowMode0WithPriority(0x21, 0x3C, 1);
        }
        Task_Free(task);
    }
}
