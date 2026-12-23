/* BOTH GAMES | game > not sorted yet > character_contacts_update.c */
/* Once a frame, each player, NPC and enemy clears its contacts, queues its shape and updates its contact spheres;
   players and NPCs that move are stepped along the floor first. */

#include "common.h"
#include "ver.h"
#include "object.h"
#include "item.h"
#include "talkcond.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "job.h"
#include "options.h"
#include "gamedecl.h"
#include "model.h"
#include "doormot.h"
#include "vu0.h"
#include "actor_step.h"
#include "batch_gameplay_step.h"
#include "char_action_steps.h"
#include "effect_pool.h"
#include "enemy_update.h"
#include "hurt_terminal_step.h"
#include "low_detail_zombie.h"
#include "npc_script_f1.h"
#include "player_movement.h"
#include "actor_motion_step.h"
#include "room_change_decls.h"
#include "room_model_task.h"
#include "game_effects_decls.h"
#include "game_effects_pool_decls.h"
#include "game_enemies_common_update_decls.h"
#include "game_items_inventory_decls.h"
#include "game_rooms_decls.h"
#include "game_not_sorted_yet_types.h"
#include "prompt_wait_step.h"
#include "room_model_turn.h"
#include "game_talk_speech_decls.h"
#include "and_scripted_play_motion_f1_decls.h"
#include "character_steps_and_update_lists_decls.h"

extern Npc *gNpcList;
extern DrawObjFull *gEnemyList;
void Actor_ClearContactsAndQueueShape(void *o);
void Char_UpdateContactSpheres(void *o);
void Actor_UpdateContactSpheres(void *o);
void Char_StepMove(void *o);

/* NOT USED BY FILE 2: its own is in game/not_sorted_yet/not_sorted_yet_f2.c. */
/* Steps all 8 players and then every NPC along the floor with the movement flag set, then puts the enemies back on
   the floor.
   File 1 only. */
void Characters_StepMoveAll(void) {
    Npc *n;
    u32 i;

    gGridHasFloors = 1;
    for (i = 0; i < 8; i++) {
        Char_StepMove(&gPlayers[i]);
    }
    for (n = gNpcList; n != NULL; n = n->next) {
        Char_StepMove(n);
    }
    gGridHasFloors = 0;
    Enemy_MoveAllOntoFloor();
}

/* For each of the eight players that is active, clears its contacts and queues its shape, then updates its contact
   spheres.
   Both games. */
void update_active_player_contacts(void) {
    DrawObjFull *p;
    u8 i;

    for (i = 0; i < 8; i++) {
        p = &gPlayers[i];
        if (p->active != 0) {
            Actor_ClearContactsAndQueueShape(p);
            Char_UpdateContactSpheres(p);
        }
    }
}

/* For every NPC, clears its contacts and queues its shape, then updates its contact spheres.
   Both games. */
void Npcs_UpdateContacts(void) {
    Npc *n;

    for (n = gNpcList; n != NULL; n = n->next) {
        Actor_ClearContactsAndQueueShape(n);
        Char_UpdateContactSpheres(n);
    }
}

/* For every enemy, clears its contacts and queues its shape, then updates its contact spheres (by the enemy kind's
   own routine where its flag 2 is set).
   Both games. */
void Enemies_UpdateContacts(void) {
    DrawObjFull *t;

    for (t = gEnemyList; t != NULL; t = t->next) {
        Actor_ClearContactsAndQueueShape(t);
        if (FIELD(t, s32, VER(0xC94, 0xCB0)) & 2) {
            Actor_UpdateContactSpheres(t);
        } else {
            Char_UpdateContactSpheres(t);
        }
    }
}
