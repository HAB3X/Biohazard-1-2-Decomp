/* BOTH GAMES | game > scripts > enemy_zone.c */
/* GAME.BIN: room script op 0x167 (359), a flag set when enemies are in a zone of kind 12 (a box in the room).
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "script_args.h"
#include "enemy_zone.h"

/* Room script instruction 0x167 (359): sets a flag when enemies are inside a zone. A zone is a box drawn in the room;
   kind 12 is the kind this instruction uses. It also switches that zone on.
   The script gives five numbers: the zone's number; 0 for an event flag or 1 for a scene flag; the flag; the
   enemies' group number (each enemy has one); and a mode. Mode 0 needs any one of those enemies inside; mode 1 needs
   every one of them inside. The room's script runs it, for example to open a way once the enemies are in a place.
   Returns 0 (the script goes on). Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_SetFlagWhenEnemiesInZone(u32 *args) {
    s32 id;
    u32 flag;
    s32 scene;
    s32 group;
    s32 all;
    Zone *z;
    Enemy *enemy;
    s32 found;

    id = SCR_NEXT(args, 0);
    scene = SCR_NEXT(args, 1);
    flag = SCR_NEXT(args, 2);
    group = SCR_NEXT(args, 3);
    all = SCR_NEXT(args, 4);

    /* no zones in the room at all */
    if (gFreeZoneCount == 0x80) {
        return 0;
    }
    for (z = gZoneList; z != NULL; z = z->next) {
        if (z->kind == 12 && z->u.id == 0 && z->unk44 == id) {
            z->on = 1;
            /* match: (kept this way to rebuild the original exactly) found is set to 0 only here, once the zone is
               found, as in the original: the script must name a zone of this room, or found is read with no value. */
            found = 0;
            for (enemy = gEnemyList; enemy != NULL; enemy = enemy->next) {
                if (enemy->active && enemy->group == group) {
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
