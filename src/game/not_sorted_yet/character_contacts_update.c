/* BOTH GAMES | game > not sorted yet > character_contacts_update.c */
/* Once a frame, each player, NPC and enemy clears what it touched, lists its body shape for the hit tests and moves
   its contact spheres; in File 1, players and NPCs are first moved along the floor.
   Games: Both games.
   Versions: Japanese. */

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
/* Moves all 8 player places (gPlayers has 8 places) and then every computer-run
   person along the floor for this frame (Char_StepMove). While they move, the room grid (the room's solid parts kept
   in a grid of squares for quick tests) also counts its floors (gGridHasFloors 1). Then it puts the enemies back on
   the floor. Game_UpdateFrame calls it every frame.
   Name: worked out from what it does.
   How the games differ: File 2's copy is in not_sorted_yet_f2.c.
   Games: File 1 only.
   Versions: Japanese. */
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

/* For each of the 8 player slots in use: clears what it touched last frame, puts its body shape on the list for the
   hit tests, and moves its contact spheres (the invisible balls that test touching) to where its body is now.
   Game_UpdateFrame calls it every frame.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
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

/* The same for every NPC: clears what it touched, lists its body shape and moves its contact spheres.
   Game_UpdateFrame calls it every frame.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Npcs_UpdateContacts(void) {
    Npc *n;

    for (n = gNpcList; n != NULL; n = n->next) {
        Actor_ClearContactsAndQueueShape(n);
        Char_UpdateContactSpheres(n);
    }
}

/* The same for every enemy; an enemy whose enemy flag 2 is set (one of the yes/no marks in its enemy record; what
   it stands for is not named yet) moves its contact spheres its own way (Actor_UpdateContactSpheres).
   Game_UpdateFrame calls it every frame.
   Name: worked out from what it does.
   How the games differ: the enemy flags sit at a different place in the enemy record in each game (File 2's record
   is longer), so the code reads them by place: 0xC94 in File 1, 0xCB0 in File 2.
   Games: Both games.
   Versions: Japanese. */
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
