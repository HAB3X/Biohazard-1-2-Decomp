/* BOTH GAMES | game > talk > conditions > pack_actor_health_bands.c */
/* GAME.BIN: the health codes File 1's talk conditions 0x28 to 0x2A compare (one number packing a counter's range, a
   health step and bleeding or poison), and talk condition 0x09 (a non-player character out of the game).
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "effect.h"
#include "item.h"
#include "thing.h"
#include "options.h"
#include "game.h"

/* Gives back the number it is handed; TalkCond_NpcOutOfGame reads c->not through it so the code rebuilds the same.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static inline s32 Identity_S32(s32 v) { return v; }

/* Adds a health step to a health code: nothing below 2% of full health, 3 below 20%, 6 below 50%, 9 above. The
   packers below use it.
   Name: worked out from what it does.
   Written this way so it rebuilds the original exactly; the game plays the same. match: the early returns give the
   original's branch layout.
   Games: File 1 only.
   Versions: Japanese. */
static inline s32 AddHealthBand(s32 code, s32 pct) {
    if (pct < 2) {
        return code;
    }
    if (pct < 20) {
        return code + 3;
    }
    if (pct < 50) {
        return code + 6;
    }
    return code + 9;
}

/* Makes the second health code for talk condition 0x28: 0x100 plus 0, 1 or 2 for the number the character keeps at
   0xD14 (below 400, below 600, above; no code we have sets it yet, so what it is in the game is not known), plus 3, 6
   or 9 for its health (from 2%, 20% and 50% of full health; nothing below 2%), plus 0x10 when it is bleeding (the value
   1 in its status) or else 0x20 when poisoned (the value 2).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 pack_actor_health_d14_and_hundred(DrawObjFull *o) {
    s32 code;
    s32 pct;

    pct = 100.0f * ((f32)o->hp / (f32)o->maxHp);
    if (FIELD(o, u16, CHR(0xD14)) < 400) {
        code = 0x100;
    } else if (FIELD(o, u16, CHR(0xD14)) < 600) {
        code = 0x101;
    } else {
        code = 0x102;
    }
    code = AddHealthBand(code, pct);
    if (o->status & 1) {
        code |= 0x10;
    } else if (o->status & 2) {
        code |= 0x20;
    }
    return code;
}

/* Makes the third health code for talk condition 0x29: 0x200 plus 0, 1 or 2 for the number at 0xD14 (below 200,
   below 800, above), plus 3, 6 or 9 for its health (from 2%, 20% and 50% of full health; nothing below 2%), plus
   0x10 when it is bleeding (the value 1 in its status) or else 0x20 when poisoned (the value 2).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 pack_actor_health_d14_hundred(DrawObjFull *o) {
    s32 code;
    s32 pct;

    pct = 100.0f * ((f32)o->hp / (f32)o->maxHp);
    if (FIELD(o, u16, CHR(0xD14)) < 200) {
        code = 0x200;
    } else if (FIELD(o, u16, CHR(0xD14)) < 800) {
        code = 0x201;
    } else {
        code = 0x202;
    }
    code = AddHealthBand(code, pct);
    if (o->status & 1) {
        code |= 0x10;
    } else if (o->status & 2) {
        code |= 0x20;
    }
    return code;
}

/* Makes the fourth health code for talk condition 0x2A: 0x300 plus 0, 1 or 2 for the number at 0xD14 (below 400,
   below 800, above), plus 3, 6 or 9 for its health (from 2%, 20% and 50% of full health; nothing below 2%), plus
   0x10 when it is bleeding (the value 1 in its status) or else 0x20 when poisoned (the value 2).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 pack_actor_health_hundred(DrawObjFull *o) {
    s32 code;
    s32 pct;

    pct = 100.0f * ((f32)o->hp / (f32)o->maxHp);
    if (FIELD(o, u16, CHR(0xD14)) < 400) {
        code = 0x300;
    } else if (FIELD(o, u16, CHR(0xD14)) < 800) {
        code = 0x301;
    } else {
        code = 0x302;
    }
    code = AddHealthBand(code, pct);
    if (o->status & 1) {
        code |= 0x10;
    } else if (o->status & 2) {
        code |= 0x20;
    }
    return code;
}

#include "talkcond.h"
#include "batch_gameplay_step.h"
extern DrawObjFull *gNpcList;

/* Talk condition 0x09: finds the non-player character with model c->arg and answers 1 when it is out of the game
   (c->not 1) or still in it (c->not 0); 0 when there is no such character.
   Name: worked out from what it does.
   Written this way so it rebuilds the original exactly; the game plays the same. match: the second test reads c->not
   through an identity inline (Identity_S32): that gives the original's way of testing it against 0 and its two
   exits.
   Games: Both games.
   Versions: Japanese. */
s32 TalkCond_NpcOutOfGame(TalkCond *c) {
    DrawObjFull *p;

    for (p = gNpcList; p != NULL; p = p->next) {
        if (p->active != 0 && p->npcModel == c->arg) {
            if (Char_IsOutOfGame(p, 0)) {
                return c->not == 1;
            }
            return Identity_S32(c->not) == 0;
        }
    }
    return 0;
}
