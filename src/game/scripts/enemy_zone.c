/* BOTH GAMES | game > scripts > enemy_zone.c */
/* GAME.BIN: room script op 0x167, a flag set when enemies are in a kind 12 zone.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "enemy_zone.h"

/* Room script op 0x167: sets a flag when enemies are in a kind 12 zone (args: zone number, 0 event flag or 1 scene
   flag, the flag, the enemies' scene flag, mode). Mode 0 needs any one of those enemies inside; mode 1 needs every one
   of them inside. The room's script runs it, for example to open a way once the enemies are in a place.
   Returns 0 (the script goes on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_SetFlagWhenEnemiesInZone(u32 *args) {
    s32 id;
    u32 flag;
    s32 scene;
    s32 sceneFlag;
    s32 all;
    Zone *z;
    Enemy *enemy;
    s32 found;

    id = args[0];
    scene = args[1];
    flag = args[2];
    sceneFlag = args[3];
    all = args[4];

    /* no zones in the room at all */
    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    for (z = gZoneList; z != NULL; z = z->next) {
        if (z->kind == 12 && z->u.id == 0 && z->unk44 == id) {
            z->on = 1;
            /* Written this way so it rebuilds the original exactly; the game plays the same. match: the script must
               name a zone in this room. Only that zone initializes found. */
            found = 0;
            for (enemy = gEnemyList; enemy != NULL; enemy = enemy->next) {
                if (enemy->active && enemy->sceneFlag == sceneFlag) {
                    if (Zone_Contains(z, enemy->pos) == 1) {
                        if (all == 0) {
                            found = 1;
                            break;
                        }
                        found = 1;
                    } else if (all == 1) {
                        return 0;
                    }
                }
            }
            break;
        }
    }
    /* set the event flag, or the scene flag in gWorldState */
    if (found == 1) {
        if (scene == 0) {
            EvFlag_PutAsOurs(flag, 1);
        } else {
            gWorldState.flags[flag >> 5] |= 1 << (flag & 0x1F);
        }
    }
    return 0;
}
