#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "enemy.h"
#include "model.h"
#include "item.h"
#include "gamedecl.h"

s32 test_registry_entity_owned_by_current_local_actor(s32 a, s32 slot);
void pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(Npc *n, s32 a);
void initialize_actor_command_state_one_and_mark_slot_record_candidate(Npc *n);
static s32 classify_actor_command_target_active_and_saved_link_policy_candidate(Npc *n, DrawObjFull *p);
void initialize_actor_command_state_one_and_mark_slot_record_candidate(Npc *n);
void Npc_StopFollowing(Npc *n);

static s32 classify_actor_command_target_active_and_saved_link_policy_candidate(Npc *n, DrawObjFull *p) {
    if (p->active && p->visible) {
        if (n->unkBA0 & 0x8000000) {
            return 1;
        }
        return (p->unkBA0 & 0x1E0) ? 2 : 0;
    }
    return 2;
}

void Npc_StopFollowing(Npc *n) {
    if (test_registry_entity_owned_by_current_local_actor(1, n->slot)) {
        pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(n, 3);
    }
    FIELD(n, u8, 0x103E) = 0;
    n->unkBA0 &= ~0x8000000;
}
