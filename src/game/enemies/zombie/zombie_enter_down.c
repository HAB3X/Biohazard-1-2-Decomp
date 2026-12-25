/* BOTH GAMES | game > enemies > zombie > zombie_enter_down.c */
/* Zombie (type 1), both games: Zombie_EnterDown puts the zombie into its down action (action 4) at the step its kind
   and its health decide.

   When the game runs it: Zombie_ReactToHit calls it as a hit puts a zombie down.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "zombie_f1.h"
#include "enums/act_zombie.h"


/* File 2 has this function at address 0x688010, and calls its own copy of Zombie_IsDeadToRespawn. */
#ifdef VERSION_F2
#define Zombie_IsDeadToRespawn Zombie_IsDeadToRespawnB
#endif


/* Puts a zombie down (action 4) at the step that suits it: kind 6 goes to step 8 (Zombie_Reappear) and kind 9 to
   step 9 (Zombie_FadeOutBody). Any other, when it is dead and its set brings it back, fades out to come back
   elsewhere (step 10, or 11 when it fell the other way, posture 1); else it lies where it fell (step 0, or 2 when
   it fell the other way). You see it drop to the floor.
   Called by Zombie_ReactToHit when a hit puts it down.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_EnterDown(Thing *t) {
    u8 kind;

    t->act[0] = ZOMBIE_ACT_DOWNED;
    t->act[2] = 0;
    t->act[3] = 0;
    kind = t->unk4;
    if (kind == 6) { /* kind 6 (stands at its set's place): step 8, Zombie_Reappear */
        t->act[1] = 8;
        return;
    }
    if (kind == 9) { /* kind 9 (lies in wait): step 9, Zombie_FadeOutBody */
        t->act[1] = 9;
        return;
    }
    if (t->posture == 1) { /* it fell the other way (posture 1) */
        if (t->hp <= 0) {
            if (Zombie_IsDeadToRespawn(t) != 0) { /* dead, and its set brings it back: fade out and come back */
                t->act[1] = 0xB; /* step 11, Zombie_RelocateOtherPose */
                return;
            }
        }
        t->act[1] = 2; /* step 2: lie until it may get up */
        return;
    }
    if (t->hp <= 0 && gEnemySets[t->set].respawn == 1) { /* dead, and its set brings it back */
        t->act[1] = 0xA; /* step 10, Zombie_Relocate */
        return;
    }
    t->act[1] = 0; /* step 0: lie where it fell */
}
