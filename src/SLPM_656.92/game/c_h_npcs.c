#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "enemy.h"
#include "model.h"
#include "item.h"
#include "gamedecl.h"

void initialize_actor_command_state_one_and_mark_slot_record_candidate(Npc *n);
static s32 classify_actor_command_target_active_and_saved_link_policy_candidate(Npc *n, DrawObjFull *p);
void initialize_actor_command_state_one_and_mark_slot_record_candidate(Npc *n);

/* Returns 1, 2 or 0 for a command target by whether it is active and visible and what its flags say. */
static s32 classify_actor_command_target_active_and_saved_link_policy_candidate(Npc *n, DrawObjFull *p) {
    if (p->active && p->visible) {
        if (n->unkBA0 & 0x8000000) {
            return 1;
        }
        return (p->unkBA0 & 0x1E0) ? 2 : 0;
    }
    return 2;
}

