/* BOTH GAMES | game > enemies > zombie > zombie_enter_down.c */
/* Zombie (type 1), both games: Zombie_EnterDown puts the zombie into its down action (action 4) at the step its kind
   and its health decide.

   When the game runs them: each step and piece function here runs every frame the enemy is in that step or piece.
   Timers count game frames (60 a second; gFrameStep halves the count at 30). Distances are game units.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "zombie_f1.h"
#include "enums/act_zombie.h"


/* File 2 has this function at 0x688010. */
#ifdef VERSION_F2
#define Zombie_IsDeadToRespawn Zombie_IsDeadToRespawnB
#endif


/* Puts the zombie into its down action (action 4) at the step its kind and whether it has health left decide.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Zombie_EnterDown(Thing *t) {
    u8 kind;

    t->act[0] = ZOMBIE_ACT_DOWNED;
    t->act[2] = 0;
    t->act[3] = 0;
    kind = t->unk4;
    if (kind == 6) {
        t->act[1] = 8;
        return;
    }
    if (kind == 9) {
        t->act[1] = 9;
        return;
    }
    if (t->posture == 1) {
        if (t->hp <= 0) {
            if (Zombie_IsDeadToRespawn(t) != 0) {
                t->act[1] = 0xB;
                return;
            }
        }
        t->act[1] = 2;
        return;
    }
    if (t->hp <= 0 && gEnemySets[t->set].respawn == 1) {
        t->act[1] = 0xA;
        return;
    }
    t->act[1] = 0;
}
