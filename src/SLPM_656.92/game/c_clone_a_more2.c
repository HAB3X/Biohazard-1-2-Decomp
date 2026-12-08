#include "common.h"
#include "object.h"
#include "item.h"
#include "game.h"

void Job_Clear(void *j);
void PlayerFlag_Put(s32 id, s32 on, u8 player);
void publish_actor_pending_interaction_code_candidate(void *o, u8 code);
void func_005719B0(u8 *j, void *a);

/* Ends a job: tells the actor it is done when the job's flag is clear, clears the player flags it set and clears
   the job. */
void func_005719B0(u8 *j, void *a) {
    if ((s8)j[6] == 0) {
        publish_actor_pending_interaction_code_candidate(a, 0);
    }
    PlayerFlag_Put(*(s32 *)(j + 0x60), 0, j[0x100]);
    PlayerFlag_Put(*(s32 *)(j + 0x64), 0, j[0x100]);
    Job_Clear(j);
}
