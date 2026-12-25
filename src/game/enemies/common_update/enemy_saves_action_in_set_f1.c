/* FILE 1 ONLY | game > enemies > common update > enemy_saves_action_in_set_f1.c */
/* Enemies, File 1: is an enemy still in the part of an attack where it holds someone?

   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "enemy_update.h"


/* Tells whether an enemy is still in the part of its attack where it holds someone in its grip.

   When the game runs it: every frame a character is held by an enemy (the held and bitten steps ask it); the character
   gets free when the answer is 0.
   In: t, the enemy. Out: 1 when it is attacking (action 2) at one of the steps and pieces listed for its type; 0 when
   not. The Neptune shark (type 26) answers with its own mark instead. The list is by enemy type: for example the
   zombie (type 1) in attack steps 0, 1, 2 and 8.
   Name: worked out from what it does (first given by a fan's label list); action 2 is the attack.

   Games: File 1 only.
   Versions: Japanese. */
s32 Enemy_HasActionTwoFlag(EnemyActionSaveView *t) {
    if (t->e.act[0] != 2) {
        return 0;
    }
    switch (t->e.kind) {
    case 0:
        if (t->e.act[1] == 3 && t->e.act[2] < 3) {
            return 1;
        }
        break;
    case 1:
        if (t->e.act[1] == 0) {
            return 1;
        }
        if (t->e.act[1] == 1) {
            return 1;
        }
        if (t->e.act[1] == 2) {
            return 1;
        }
        if (t->e.act[1] == 8) {
            return 1;
        }
        break;
    case 2:
        if (t->e.act[1] == 2 && t->e.act[2] < 4) {
            return 1;
        }
        break;
    case 0xC:
    case 0x1E:
    case 0x23:
        if (t->e.act[1] == 1 && t->e.act[2] < 3) {
            return 1;
        }
        break;
    case 0x10:
        if (t->e.act[1] == 3 && t->e.act[2] < 4) {
            return 1;
        }
        if (t->e.act[1] == 5 && t->e.act[2] < 4) {
            return 1;
        }
        if (t->e.act[1] == 7 && t->e.act[2] < 4) {
            return 1;
        }
        break;
    case 0x12:
        if (t->e.act[1] == 3 && t->e.act[2] < 4) {
            return 1;
        }
        if (t->e.act[1] == 5 && t->e.act[2] < 6) {
            return 1;
        }
        if (t->e.act[1] == 7 && t->e.act[2] < 5) {
            return 1;
        }
        break;
    case 0x14:
        if (t->e.act[1] == 2 && t->e.act[2] < 3) {
            return 1;
        }
        break;
    case 0x17:
        if (t->e.act[1] == 2 && t->e.act[2] < 4) {
            return 1;
        }
        if (t->e.act[1] == 4 && t->e.act[2] < 5) {
            return 1;
        }
        if (t->e.act[1] == 6 && t->e.act[2] < 5) {
            return 1;
        }
        break;
    case 0x1B:
        if (t->e.act[1] == 2 && t->e.act[2] < 6) {
            return 1;
        }
        if (t->e.act[1] == 3 && t->e.act[2] < 6) {
            return 1;
        }
        break;
    case 0x24:
        if (t->e.act[1] == 3 && t->e.act[2] < 10) {
            return 1;
        }
        break;
    case 5:
        if (t->e.act[1] == 2 && t->e.act[2] < 5) {
            return 1;
        }
        break;
    case 0x3B:
        if (t->e.act[1] == 1) {
            return 1;
        }
        break;
    case 0x1A:
        return t->sharkSaveFlag;
    }
    return 0;
}
