/* FILE 2 ONLY | game > talk > conditions > conditions_4_f2.c */
/* GAME.BIN: three of File 2's talk conditions (how many other players; another player within 800 or 200 game units),
   run by File 2's condition switch whenever a character asks to talk. conditions.c explains conditions.
   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "talkcond.h"
#include "game.h"
#include "item.h"
#include "effect.h"
#include "actor_f2.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"
#include "options.h"
#include "gamecond.h"
#include "rwork.h"
#include "caterpillar_init_f1.h"


/* File 2's talk condition 0x07 (File 1's condition_compare_active_other_actor): compares how many other players are
   in play with c->val, by operator c->not (0 equal, 1 different, 2 less, 3 more, 4 at most, 5 at least).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 TalkCond_CountOthers(TalkCond *c) {
    u8 mine = gGamePlayerNo[0];
    u8 n = 0;
    u8 i;

    for (i = 0; i < 8; i++) {
        if (gPlayers[i].active != 0 && gPlayers[i].kind != mine) {
            n++;
        }
    }
    switch (c->not) {
    case 0:
        return n == c->val;
    case 1:
        return n != c->val;
    case 2:
        return n < c->val;
    case 3:
        return n > c->val;
    case 4:
        return n <= c->val;
    case 5:
        return n >= c->val;
    default:
        return 0;
    }
}

/* File 2's talk condition 0x1F (File 1's condition_other_actor_distance_800): answers 1 when another shown player in
   my room is within 800 game units across the floor (operators 0, 2 and 4) or farther (1, 3 and 5); c->val 0 turns
   the answer round.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 TalkCond_OtherWithin800(TalkCond *c, DrawObjFull *me) {
    DrawObjFull *p;
    s32 i;
    s32 found;
    f32 dx;
    f32 dz;
    f32 d;

    p = gPlayers;
    found = 0;
    for (i = 0; i < 8; i++, p++) {
        if ((p->active & p->visible) && p != me && me->room == p->room) {
            dx = p->pos[0] - me->pos[0];
            dz = p->pos[2] - me->pos[2];
            d = Math_SafeSqrt(dx * dx + dz * dz);
            switch (c->not) {
            case 0:
                if (d <= 800.0f) {
                    found = 1;
                }
                break;
            case 1:
                if (!(d <= 800.0f)) {
                    found = 1;
                }
                break;
            case 2:
                if (d < 800.0f) {
                    found = 1;
                }
                break;
            case 3:
                if (!(d <= 800.0f)) {
                    found = 1;
                }
                break;
            case 4:
                if (d <= 800.0f) {
                    found = 1;
                }
                break;
            case 5:
                if (!(d < 800.0f)) {
                    found = 1;
                }
                break;
            }
        }
    }
    if (c->val == 0) {
        return !found;
    }
    return found != 0;
}

/* File 2's talk condition 0x20: TalkCond_OtherWithin800 with 200 game units.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 TalkCond_OtherWithin200(TalkCond *c, DrawObjFull *me) {
    DrawObjFull *p;
    s32 i;
    s32 found;
    f32 dx;
    f32 dz;
    f32 d;

    p = gPlayers;
    found = 0;
    for (i = 0; i < 8; i++, p++) {
        if ((p->active & p->visible) && p != me && me->room == p->room) {
            dx = p->pos[0] - me->pos[0];
            dz = p->pos[2] - me->pos[2];
            d = Math_SafeSqrt(dx * dx + dz * dz);
            switch (c->not) {
            case 0:
                if (d <= 200.0f) {
                    found = 1;
                }
                break;
            case 1:
                if (!(d <= 200.0f)) {
                    found = 1;
                }
                break;
            case 2:
                if (d < 200.0f) {
                    found = 1;
                }
                break;
            case 3:
                if (!(d <= 200.0f)) {
                    found = 1;
                }
                break;
            case 4:
                if (d <= 200.0f) {
                    found = 1;
                }
                break;
            case 5:
                if (!(d < 200.0f)) {
                    found = 1;
                }
                break;
            }
        }
    }
    if (c->val == 0) {
        return !found;
    }
    return found != 0;
}
