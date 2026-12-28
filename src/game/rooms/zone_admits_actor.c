// cc: mwcps2-3.0b38-030307 -O3 -str readonly
/* BOTH GAMES | game > rooms > zone_admits_actor.c */
/* Whom a zone of the room is for.

   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "game.h"
#include "zone_admits_actor.h"
#include "enums/actor_type.h"

/* Whether a zone of kind 1 takes the player, NPC or enemy that touches it. A zone that waits for an item to be used
   on it (forWhom 2) or is switched off (mode 6) takes nobody. Otherwise the zone's `who` decides (ZONE_FOR_ values):
   an NPC is taken only by a zone for all, an enemy by one for all or for enemies, and a player by one for all or for
   players like it, and only on the console that player plays on.
   Name: worked out from what it does.
   How the games differ: File 2 has one more kind of zone, for one character whoever plays it.

   Games: Both games.
   Versions: Japanese. */
s32 Zone_AdmitsActor(Zone *zone, DrawObjFull *o) {
    AudienceZone *z = (AudienceZone *)zone;

    if (z->forWhom == 2) {
        return 0;
    }
    if (z->mode == 6) {
        return 0;
    }
    switch (o->type) {
    case ACTOR_TYPE_PLAYER: {
        /* match: a copy through void *, which the compiler keeps apart from o; without it, 1 instruction fewer. */
        DrawObjFull *p = (DrawObjFull *)(void *)o;

        switch (z->who) {
        case ZONE_FOR_ALL:
            break;
        case ZONE_FOR_PLAYER:
            if (is_locally_controlled_actor(p) != 1) {
                return 0;
            }
            break;
        case ZONE_FOR_PLAYER_CHARACTER:
            if (is_locally_controlled_actor(p) != 1) {
                return 0;
            }
            if (p->character != z->whoId) {
                return 0;
            }
            break;
        case ZONE_FOR_PLAYER_NUMBER:
            if (is_locally_controlled_actor(p) != 1) {
                return 0;
            }
            if (p->kind != z->whoId) {
                return 0;
            }
            break;
        case ZONE_FOR_PARTNER:
            if (is_secondary_actor_in_mode_zero(p) != 1) {
                return 0;
            }
            break;
        case ZONE_FOR_PARTNER_CHARACTER:
            if (is_secondary_actor_in_mode_zero(p) != 1) {
                return 0;
            }
            if (p->character != z->whoId) {
                return 0;
            }
            break;
        case ZONE_FOR_PARTNER_NUMBER:
            if (is_secondary_actor_in_mode_zero(p) != 1) {
                return 0;
            }
            if (p->kind != z->whoId) {
                return 0;
            }
            break;
#ifdef VERSION_F2
        case ZONE_FOR_CHARACTER:
            if (p->character != z->whoId) {
                return 0;
            }
            break;
#endif
        default:
            return 0;
        }
        if (p->kind != gGame.playerNo) {
            return 0;
        }
        break;
    }
    case ACTOR_TYPE_NPC:
        if (z->who != ZONE_FOR_ALL) {
            return 0;
        }
        break;
    case ACTOR_TYPE_ENEMY:
        switch (z->who) {
        case ZONE_FOR_ALL:
        case ZONE_FOR_ENEMIES:
            break;
        case ZONE_FOR_ENEMY_TYPE:
            if (z->whoId != o->kind) {
                return 0;
            }
            break;
        default:
            return 0;
        }
        break;
    }
    return 1;
}
