/* FILE 2 ONLY | game > enemies > zombie > zombie_moves_and_grab_f2.c */
/* File 2's zombie: its one-time event to the other players, moving and idling, the slope walks (nothing in File 2),
   the chase and the grab.

   When the game runs them: each step function here runs every frame the zombie is in that action or step
   (docs/enemies/zombie.md lists them in words). Distances are game units.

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

/* Online, tells the other players once about a zombie their scenario counts (Enemy_SendScenarioMessageOnce): mode
   2 for a kind 0 or 8 zombie whose byte at 0xBBF is set (not known yet), else mode 0. The message number comes from
   the scenario's table (D_006D61E0); what the other players then see is not shown here.
   Called every frame by Zombie_Update; the "once" mark (f2unkC49) stops it repeating.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_SendEventOnceF2(ActorF2 *a) {
    if (a->unk4 == 0 || a->unk4 == 8) { /* kinds 0 and 8 with their byte 0xBBF set (not known yet): mode 2 */
        if (a->unkBBF != 0) {
            Enemy_SendScenarioMessageOnce(a, 2);
            return;
        }
    }
    Enemy_SendScenarioMessageOnce(a, 0);
}

/* Action 1 of a File 2 zombie, moving about. Each frame it updates how interested it is in each player it can see
   (by its sight range and angle) unless it is scripted, which skips only that update; it is drawn; it picks a target
   within 4,000 game units (every frame, scripted or not); then it runs the move function for its kind
   (gZombieMoveByKind). You see it notice you and come your way.
   Runs every frame it is in action 1.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_Move(ActorF2 *a) {
    if (a->unkBB4 != 1) { /* scripted (unkBB4, File 2's scripted byte) zombies skip only this */
        /* by its sight range (unkBE4), sight angle (unkBE8), second range (unkCA8) and notice setting (unkD6D) */
        Enemy_UpdatePlayerInterest(a, a->unkBE4, a->unkBE8, a->unkCA8, a->unkD6D);
    }
    a->visible = 1; /* drawn */
    Enemy_PickTarget(a, 0xFA0); /* within 4,000 units */
    gZombieMoveByKind[a->unk4](a);
}

/* Action 1, step 0, idling: runs its current piece (gZombieIdlePieces: 0 Zombie_StartIdle, 1 Zombie_IdleLoop, 2
   Zombie_WaitThenReact). File 2's table also runs it for steps 21 and 22 (0x15, 0x16), which File 1 uses for walking
   to and acting at a script mark. You see it stand and sway.
   Runs every frame it is in action 1, step 0, 21 or 22.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_Idle(Thing *t) {
    gZombieIdlePieces[t->act[2]](t);
}

/* Action 1, step 2: empty in File 2, which has no uphill walk (File 1 uses step 2 to walk up a slope). The code does
   not show why File 2 left it out.
   Runs every frame it is in action 1, step 2.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_WalkSlopePlus(void) {
}

/* Action 1, step 3: empty in File 2, which has no downhill walk (File 1 uses step 3 to walk down a slope).
   Runs every frame it is in action 1, step 3.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_WalkSlopeMinus(void) {
}

/* Action 1, step 4, chasing its target: runs its current piece (gZombieChasePieces: 0 Zombie_ChaseStart, 1
   Zombie_ChaseSetOff, 2 Zombie_ChaseLoop). You see it walk after you.
   Runs every frame it is in action 1, step 4.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_Chase(Thing *t) {
    gZombieChasePieces[t->act[2]](t);
}

/* Action 2 of a File 2 zombie, grabbing or attacking: it is drawn and runs its current step (gZombieGrabSteps), as
   long as it has a target; step 11, its swipe, plays out even when the target is gone (the other steps would read
   it). You see it grab, bite or swipe at you.
   Runs every frame it is in action 2.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Zombie_RunGrab(ActorF2 *a) {
    u8 state;
    void *target = a->target;

    a->visible = 1; /* drawn */
    state = a->act[1];
    if (state == 0xB || target != NULL) { /* step 11, the swipe, plays out even with no target left */
        gZombieGrabSteps[state](a);
    }
}
