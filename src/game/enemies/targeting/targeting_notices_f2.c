// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
/* FILE 2 ONLY | game > enemies > targeting > targeting_notices_f2.c */
/* Enemies choosing a target, File 2: whether an enemy notices someone.

   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "options.h"
#include "game.h"
#include "model.h"
#include "enemy.h"
#include "thing.h"
#include "object.h"
#include "gamedecl.h"
#include "batch_gameplay_step.h"
#include "g_mutant_actions.h"
#include "enums/actor_type.h"

s32 Char2_IsInMotion41(DrawObjFull *o);
u8 Enemy_IsHiddenFromPlayer(Actor *t, s8 p);
f32 Enemy_MeasurePlayerDistance(Thing *t, s8 p);
f32 Enemy_MeasureNpcDistance(Thing *t, s8 n);
s32 Coll_IsBlockedOnGrid0(f32 *from, f32 *to, u32 mask, s32 a, u8 *out);

/* Tells whether an enemy notices a player, a partner or another enemy.

   In: t, the enemy; o, the one it might notice; range, how wide the enemy's view is (0: it notices nobody); b is not
   read; farLimit, how far it can notice. Out: 1 when noticed; 0 when not.
   When the game runs it: from File 2's enemies' target checks (Npc_MayInteractWith and others).

   A player is never noticed when out of the game, when one of two status marks is on (0x400, not known yet, and 8,
   which other code counts as one of the two "dying" marks), while playing animation 0x41 (Char2_IsInMotion41; which
   animation that is
   is not known yet), or when fully see-through. Otherwise o is noticed when within farLimit, inside the view, and:
        a player within 300 game units with status flag 0x800 on: always, hidden or not (File 1 tests status flag
        0x20000000 here; what either flag marks is not known yet)
        any other player: when not hidden from the enemy
        a partner or enemy: when no wall stands between the two
   Name: worked out from what it does.

   How the games differ: File 1's copy is in targeting.c.

   Games: File 2 only.
   Versions: Japanese. */
s8 Enemy_Notices(Thing *t, DrawObjFull *o, s32 range, s32 b, f32 farLimit) {
    f32 dist;
    s32 blocked;

    if (range == 0) {
        return 0;
    }
    if (o->type == ACTOR_TYPE_PLAYER) {
        if (o->status & 0x400) { /* status flag 0x400: not known yet */
            return 0;
        }
        if (Char_IsOutOfGame(o, 0)) {
            return 0;
        }
        if (o->status & 8) { /* status flag 8: one of the two "dying" flags */
            return 0;
        }
        if (Char2_IsInMotion41(o)) {
            return 0;
        }
        if (!(o->fadeColor & 0xFF000000)) { /* the top byte of fadeColor is how solid it is drawn: 0 is invisible */
            return 0;
        }
    }
    /* How far o is: measured for a player or partner; for another enemy, the distance the enemy already keeps. */
    switch (o->type) {
    case ACTOR_TYPE_PLAYER:
        dist = Enemy_MeasurePlayerDistance(t, o->kind);
        break;
    case ACTOR_TYPE_NPC:
        dist = Enemy_MeasureNpcDistance(t, o->kind);
        break;
    default:
        dist = t->targetDist;
        break;
    }
    if (!(farLimit < dist)) {
        if (Enemy_IsInView(&t->actor, o->pos, range)) {
            if (o->type == ACTOR_TYPE_PLAYER && !(300.0f < dist) && (o->status & 0x800)) {
                return 1;
            }
            switch (o->type) {
            case ACTOR_TYPE_PLAYER:
                return Enemy_IsHiddenFromPlayer(&t->actor, o->kind) == 0;
            }
            /* No wall between them: the line test with collision mask 0x4FFFF (which kinds of surface block it; the
               usual mask with one more kind, 0x40000) does not answer 1, "blocked". */
            return Coll_IsBlockedOnGrid0(t->pos, o->pos, 0x4FFFF, 0, (u8 *)&blocked) != 1;
        }
    }
    return 0;
}
