#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "enemy.h"
#include "model.h"
#include "item.h"
#include "gamedecl.h"

void pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(Npc *n, s32 a);

/* A free NPC (keeping its kind), put first in the list (last with back). */
void schedule_actor_transition_messages_by_half_counter_modulo_thirty_and_action_candidate(Npc *n) {
    s32 f = D_0048BF93[0] >> 1;
    u8 k = n->kind;
    s32 t = f % 30;

    if (t == k + 15) {
        pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(n, 3);
        return;
    }
    if (t == k) {
        if (n->unkBA0 & 0x8000000) {
            pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(n, 5);
        } else {
            switch (n->act[0]) {
            case 1:
                switch (n->act[1]) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                case 8:
                case 9:
                case 10:
                case 11:
                    pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(n, 7);
                    break;
                }
                break;
            case 2:
                switch (n->act[1]) {
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                case 10:
                    pack_actor_transition_selector_message_and_update_local_record_mirror_candidate(n, 0);
                    break;
                }
                break;
            }
        }
    }
}
