/* FILE 2 ONLY | game > enemies > zombie > zombie_moves_and_grab_f2.c */
/* File 2's zombie: its one-time event to the other players, moving and idling, the slope walks (nothing in File 2),
   the chase and the grab.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "model.h"
#include "effect.h"
#include "thing.h"
#include "game.h"
#include "gamedecl.h"
#include "item.h"
#include "options.h"
#include "job.h"
#include "actor_f2.h"
#include "motion.h"
#include "motionm.h"
#include "talkcond.h"
#include "zone.h"
#include "vu0.h"
#include "task.h"
#include "ver.h"
#include "actord.h"
#include "enemy.h"
#include "gamecond.h"
#include "collection_f2.h"
#include "effect_pool.h"
#include "enemy_update.h"
#include "partner_ai_file2.h"
#include "game_effects_decls.h"
#include "game_effects_pool_decls.h"
#include "game_flow_flags_and_messages_decls.h"
#include "game_items_inventory_decls.h"
#include "shared_decls.h"
#include "game_not_sorted_yet_types.h"
#include "actor_motion_step.h"
#include "room_model_turn.h"
#include "engine_not_sorted_yet_f2_decls.h"
#include "game_talk_speech_decls.h"
#include "menus_inventory_map_and_files_decls.h"
#include "and_scripted_play_motion_f1_decls.h"
#include "game_enemies_scissortail_decls.h"
#include "game_player_decls.h"
#include "game_partner_ai_decls.h"
#include "game_items_item_actions_decls.h"
#include "game_not_sorted_yet_decls.h"
#include "enemy_frames_and_small_tasks_f2_decls.h"

extern void (*gZombieGrabSteps[])(ActorF2 *);
void Enemy_SendScenarioMessageOnce(ActorF2 *a, s32 mode);
extern void (*gZombieMoveByKind[])(ActorF2 *a);
s32 Enemy_PickTarget(ActorF2 *a, s32 range);
void Enemy_UpdatePlayerInterest(ActorF2 *a, f32 x, f32 y, s32 n, u8 m);
extern void (*gZombieIdlePieces[])(Thing *t);
extern void (*gZombieChasePieces[])(Thing *t);

/* Tells the other players about the zombie once, with an event number that depends on its type.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_SendEventOnceF2(ActorF2 *a) {
    if (a->unk4 == 0 || a->unk4 == 8) {
        if (a->unkBBF != 0) {
            Enemy_SendScenarioMessageOnce(a, 2);
            return;
        }
    }
    Enemy_SendScenarioMessageOnce(a, 0);
}

/* Action 1 of the zombie, moving: looks for a target (unless its flag says not to), shows the zombie and runs the
   handler for its kind.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_Move(ActorF2 *a) {
    if (a->unkBB4 != 1) {
        Enemy_UpdatePlayerInterest(a, a->unkBE4, a->unkBE8, a->unkCA8, a->unkD6D);
    }
    a->visible = 1; /* drawn */
    Enemy_PickTarget(a, 0xFA0);
    gZombieMoveByKind[a->unk4](a);
}

/* Action 1, step 0 (idling): runs the function of its current piece. Steps 0x15 and 0x16 use it as well.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_Idle(Thing *t) {
    gZombieIdlePieces[t->act[2]](t);
}

/* Action 1, step 2 (walking up a slope): File 2 does nothing here.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_WalkSlopePlus(void) {
}

/* Action 1, step 3 (walking down a slope): File 2 does nothing here.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_WalkSlopeMinus(void) {
}

/* Action 1, step 4 (chasing its target): runs the function of its current piece.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_Chase(Thing *t) {
    gZombieChasePieces[t->act[2]](t);
}

/* Action 2 of the zombie, grabbing: shows the zombie and runs the handler for its step, but only for step 11 or
   when it has a target.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_RunGrab(ActorF2 *a) {
    u8 state;
    void *target = a->target;

    a->visible = 1; /* drawn */
    state = a->act[1];
    if (state == 0xB || target != NULL) {
        gZombieGrabSteps[state](a);
    }
}
