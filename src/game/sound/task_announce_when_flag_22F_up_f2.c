/* FILE 2 ONLY | game > sound > task_announce_when_flag_22F_up_f2.c */
/* GAME.BIN, File 2: small actor, script op and target functions. */
#include "common.h"
#include "ver.h"
#include "actor_f2.h"
#include "object.h"
#include "gamedecl.h"
#include "game_flow_flags_and_messages_decls.h"
#include "room_model_turn.h"
#include "world_state.h"
void request_bank1_sound_no_owner(f32 *p, s32 a);

/* Once event flag 0x22F is up, plays sound 0x29, shows text 0x21 if it was not shown before, and ends the task with
   Task_Free.
   File 2 only. */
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
