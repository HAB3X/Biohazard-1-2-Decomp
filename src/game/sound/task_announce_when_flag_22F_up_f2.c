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

/* Waits for event flag 0x22F (word 17 of flag bank 6, bit 0x8000). When it is up, plays sound 0x29, shows message
   0x21 for one second (60 frames) if it was not shown before (flags[3] bit 0x800 remembers that), and ends the task.

   When the game runs it: once a frame while the task lives. In: task, the task. Out: nothing.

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
