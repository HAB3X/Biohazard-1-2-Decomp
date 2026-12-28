/* BOTH GAMES | game > talk > conditions > conditions.c */
/* GAME.BIN: talk conditions, the tests that decide whether a character may say an ad-lib line (talk entry) now.
   Each line has up to four conditions; TalkCond_Check (conditions_partner_and_health.c) runs the one whose number
   (c->kind) is given and answers 1 (allowed) or 0; it runs whenever a character asks to talk (Talk_CheckEntry).
   A condition holds c->not (an operator, or 1 to turn the answer round), c->arg (which one, e.g. a flag number)
   and c->val (the value to compare with).
   Operators: 0 equal, 1 different, 2 less than, 3 more than, 4 at most, 5 at least; any other number answers 0.
   Several conditions compare numbers the character keeps whose use in the game is not known yet; they are named by
   where they sit in the character's record (0xD14 and so on).
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "ver.h"
#include "object.h"
#include "talkcond.h"
#include "item.h"
#include "game.h"
#include "effect.h"
#include "thing.h"
#include "zone.h"
#include "job.h"
#include "options.h"
#include "gamedecl.h"
#include "vu0.h"
#include "task.h"
#include "relation.h"
#include "room.h"
#include "camera.h"
#include "savedtarget.h"
#include "batch_gameplay_step.h"
#include "actor_step.h"
#include "caterpillar_init_f1.h"
#include "game_flow_flags_and_messages_decls.h"
#include "game_talk_conditions_decls.h"

extern DrawObjFull *gNpcList;     /* the NPCs in use */

s32 Char_HasItemOfSort(DrawObjFull *o, s8 sel);
extern u8 gCharacterCount;
extern DrawObjFull *gEnemyList;

/* Talk condition 0x03: compares a number the character keeps at 0xD14 (0 to 65535; no code we have sets it for a
   player yet, so what it holds in the game is not known) with c->val, by operator c->not (the file top lists them).
   The health codes below also split this number (at 200 to 800).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 condition_compare_actor_unsigned_d14(TalkCond *c, DrawObjFull *p) {
    switch (c->not) {
    case 0:
        return FIELD(p, u16, CHR(0xD14)) == c->val;
    case 1:
        return FIELD(p, u16, CHR(0xD14)) != c->val;
    case 2:
        return FIELD(p, u16, CHR(0xD14)) < c->val;
    case 3:
        return FIELD(p, u16, CHR(0xD14)) > c->val;
    case 4:
        return FIELD(p, u16, CHR(0xD14)) <= c->val;
    case 5:
        return FIELD(p, u16, CHR(0xD14)) >= c->val;
    default:
        return 0;
    }
}

/* Talk condition 0x04: compares a number the character keeps at 0xD16, just after condition 0x03's (0 to 65535; no
   code we have sets it yet, so what it holds is not known), with c->val, by operator c->not (the file top lists
   them).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 condition_compare_actor_unsigned_d16(TalkCond *c, DrawObjFull *p) {
    switch (c->not) {
    case 0:
        return FIELD(p, u16, CHR(0xD16)) == c->val;
    case 1:
        return FIELD(p, u16, CHR(0xD16)) != c->val;
    case 2:
        return FIELD(p, u16, CHR(0xD16)) < c->val;
    case 3:
        return FIELD(p, u16, CHR(0xD16)) > c->val;
    case 4:
        return FIELD(p, u16, CHR(0xD16)) <= c->val;
    case 5:
        return FIELD(p, u16, CHR(0xD16)) >= c->val;
    default:
        return 0;
    }
}

/* Talk condition 0x05: compares number c->arg of a list of numbers the character keeps at 0xD18 (each 0 to 65535;
   no code we have fills it for a player yet, so what it holds is not known) with c->val, by operator c->not (the
   file top lists them).
   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: the list sits at 0xD18 in File 1 and 0xD1C in File 2.
   Written this way so it rebuilds the original exactly; the game plays the same. match: the field is read into a
   named local for == and !=, which puts the two numbers of the compare in the original's order.
   Games: Both games.
   Versions: Japanese. */
s32 condition_compare_indexed_actor_d18(TalkCond *c, DrawObjFull *p) {
    switch (c->not) {
    case 0: {
        u16 f = ((u16 *)((u8 *)p + VER(0xD18, 0xD1C)))[c->arg];

        return f == c->val;
    }
    case 1: {
        u16 f = ((u16 *)((u8 *)p + VER(0xD18, 0xD1C)))[c->arg];

        return f != c->val;
    }
    case 2:
        return ((u16 *)((u8 *)p + VER(0xD18, 0xD1C)))[c->arg] < c->val;
    case 3:
        return ((u16 *)((u8 *)p + VER(0xD18, 0xD1C)))[c->arg] > c->val;
    case 4:
        return ((u16 *)((u8 *)p + VER(0xD18, 0xD1C)))[c->arg] <= c->val;
    case 5:
        return ((u16 *)((u8 *)p + VER(0xD18, 0xD1C)))[c->arg] >= c->val;
    default:
        return 0;
    }
}

/* Talk condition 0x06: compares how many other shown players are in our player's room with c->val, by operator
   c->not (the file top lists them).
   Name: worked out from what it does (first given by a fan's label list).
   Written this way so it rebuilds the original exactly; the game plays the same. match: our player's number is
   written first in the test against each player (`me != p->kind`), as the original has it.
   Games: File 1 only.
   Versions: Japanese. */
s32 condition_count_others_in_room(TalkCond *c) {
    u8 n = 0;
    u8 i;
    u8 me = gGame.playerNo;
    u16 *room = &gPlayers[me].room;
    DrawObjFull *p;

    for (i = 0; i < 8; i++) {
        p = &gPlayers[i];
        if (p->active != 0 && p->visible != 0 && me != p->kind && p->room == *room) {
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

/* Talk condition 0x07: compares how many other players are in play with c->val, by operator c->not (the file top
   lists them).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 condition_compare_active_other_actor(TalkCond *c) {
    u8 mine = gGame.playerNo;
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

/* Talk condition 0x08: answers 1 when player c->arg is still in the game (c->not 0) or is out of it (c->not 1).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 condition_player_is_out_of_game(TalkCond *c) {
    if (Char_IsOutOfGame(&gPlayers[c->arg], 0)) {
        return c->not == 1;
    }
    return c->not == 0;
}

/* Talk condition 0x0B: answers 1 when the player character p talks to is c->val (c->not 0) or is not (c->not 1); 0
   while p talks to a non-player character or to no one.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 condition_compare_nonnegative_fixed(TalkCond *c, DrawObjFull *p) {
    s32 id;

    if (p->listenerPlayer >= 0) {
        return 0;
    }
    id = p->listener;
    if (id < 0) {
        return 0;
    }
    if (c->not == 0) {
        return c->val == id;
    }
    if (c->not == 1) {
        return c->val != id;
    }
    return 0;
}

/* Talk condition 0x0D, the same code as TalkCond_TalksToNpc: finds the non-player character p talks to and answers 1
   when its model is c->val (c->not 0) or is not (c->not 1). @bug: an inactive character in the list is never stepped
   over, so the search never ends if it meets one.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 condition_find_nonnegative_linked_target(TalkCond *c, DrawObjFull *p) {
    DrawObjFull *q;
    s16 m;

    if (p->listenerPlayer < 0) {
        return 0;
    }
    m = p->listener;
    if (m < 0) {
        return 0;
    }
    q = gNpcList;
    while (q != NULL) {
        if (q->active != 0) {
            if (q->npcModel == m) {
                break;
            }
            q = q->next;
        }
    }
    if (q == NULL) {
        return 0;
    }
    if (c->not == 0) {
        return c->val == q->npcModel;
    }
    if (c->not == 1) {
        return c->val != q->npcModel;
    }
    return 0;
}

/* Talk condition 0x0F: answers 1 when event flag c->arg (bank 6) is set.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 condition_event_flag_set(TalkCond *c) {
    s32 n = c->arg;
    u32 word = gWorldState.flagBanks[6][(u32)n >> 5];

    return (word & (1 << (n % 32))) != 0;
}

/* Talk condition 0x19: answers 1 when character o's motion kind is c->val. The motion kind (motionKind) is a number
   for what the character is doing, kept so others can see it (such as standing, running or aiming; the full list is
   not worked out yet).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
s32 TalkCond_MotionKindIs(TalkCond *c, DrawObjFull *o) {
    return c->val == o->motionKind;
}

/* Talk condition 0x1B: compares the number of characters in play (gCharacterCount) with c->val, by operator c->not
   (the file top lists them).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 TalkCond_CompareNumPlayers(TalkCond *c, DrawObjFull *p) {
    u8 v = gCharacterCount;

    switch (c->not) {
    case 0:
        return v == c->val;
    case 1:
        return v != c->val;
    case 2:
        return v < c->val;
    case 3:
        return v > c->val;
    case 4:
        return v <= c->val;
    case 5:
        return v >= c->val;
    default:
        return 0;
    }
}

/* Talk condition 0x1D: answers 1 when whether the character has fired since the room started (fired) is c->arg
   (c->not 0), or is not (c->not 1).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 TalkCond_FiredIs(TalkCond *c, DrawObjFull *p) {
    if (p->fired == c->arg) {
        return c->not == 0;
    }
    return c->not == 1;
}

/* Talk condition 0x1E: compares a number the character keeps at 0xD30 (0 to 65535; what it holds in the game is not
   known yet) with c->val, by operator c->not (the file top lists them).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 condition_compare_actor_unsigned_d30(TalkCond *c, DrawObjFull *p) {
    switch (c->not) {
    case 0:
        return FIELD(p, u16, CHR(0xD30)) == c->val;
    case 1:
        return FIELD(p, u16, CHR(0xD30)) != c->val;
    case 2:
        return FIELD(p, u16, CHR(0xD30)) < c->val;
    case 3:
        return FIELD(p, u16, CHR(0xD30)) > c->val;
    case 4:
        return FIELD(p, u16, CHR(0xD30)) <= c->val;
    case 5:
        return FIELD(p, u16, CHR(0xD30)) >= c->val;
    default:
        return 0;
    }
}

/* Talk condition 0x1F: answers 1 when another shown player in my room is within 800 game units across the floor
   (operators 0, 2 and 4) or farther (1, 3 and 5); c->val 0 turns the answer round.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 condition_other_actor_distance_800(
    TalkCond *c, DrawObjFull *me) {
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

/* Talk condition 0x20: condition_other_actor_distance_800 with 200 game units: another shown player in my room
   within 200 (operators 0, 2 and 4) or farther (1, 3 and 5); c->val 0 turns the answer round.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 condition_other_actor_distance_200(
    TalkCond *c, DrawObjFull *me) {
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

/* Talk condition 0x21: counts the shown enemies (gEnemyList) that are not tilting to the ground (the value 1 of
   their action flags, which Char_TiltToGround uses) and compares the count with c->val, by operator c->not (the
   file top lists them). @bug: operator 1 tests "more", as operator 3 does, not
   "different".
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 condition_compare_active_enabled_linked(TalkCond *c) {
    DrawObjFull *p;
    s32 n = 0;

    for (p = gEnemyList; p != NULL; p = p->next) {
        if (p->active != 0 && p->visible != 0 && (p->actionFlags & 1) == 0) {
            n++;
        }
    }
    switch (c->not) {
    case 0:
        if (n == c->val) {
            return 1;
        }
        break;
    case 1:
        if (n > c->val) {
            return 1;
        }
        break;
    case 2:
        if (n < c->val) {
            return 1;
        }
        break;
    case 3:
        if (n > c->val) {
            return 1;
        }
        break;
    case 4:
        if (n <= c->val) {
            return 1;
        }
        break;
    case 5:
        if (n >= c->val) {
            return 1;
        }
        break;
    }
    return 0;
}

/* Talk condition 0x22: compares how many rooms with enemy type c->arg the character has entered (the character
   keeps one count per enemy type, from 0xFB0; each new room adds one for each type in it, up to 255:
   Players_RoomStart) with c->val, by operator c->not (the file top lists them). So a line can wait until you have
   met, say, zombies several times.
   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: the bytes sit at 0xFB0 in File 1 and 0xFCC in File 2.
   Written this way so it rebuilds the original exactly; the game plays the same. match: the byte's place is worked
   out as a plain number first, and the byte is read into a named local for == and !=, as the original does.
   Games: Both games.
   Versions: Japanese. */
s32 condition_compare_indexed_actor_fb0_byte(TalkCond *c, DrawObjFull *p) {
    switch (c->not) {
    case 0: {
        u8 f = *(u8 *)(c->arg + (s32)p + VER(0xFB0, 0xFCC));

        return f == c->val;
    }
    case 1: {
        u8 f = *(u8 *)(c->arg + (s32)p + VER(0xFB0, 0xFCC));

        return f != c->val;
    }
    case 2:
        return *(u8 *)(c->arg + (s32)p + VER(0xFB0, 0xFCC)) < c->val;
    case 3:
        return *(u8 *)(c->arg + (s32)p + VER(0xFB0, 0xFCC)) > c->val;
    case 4:
        return *(u8 *)(c->arg + (s32)p + VER(0xFB0, 0xFCC)) <= c->val;
    case 5:
        return *(u8 *)(c->arg + (s32)p + VER(0xFB0, 0xFCC)) >= c->val;
    default:
        return 0;
    }
}

/* Talk condition 0x24: compares number c->arg of a list of numbers the character keeps at 0xD34 (each 4 bytes; what
   it holds in the game is not known yet) with c->val, by operator c->not (the file top lists them).
   Name: worked out from what it does (first given by a fan's label list).
   Written this way so it rebuilds the original exactly; the game plays the same. match: the field is read into a
   named local for == and !=, which puts the two numbers of the compare in the original's order.
   Games: File 1 only.
   Versions: Japanese. */
s32 condition_compare_indexed_actor_d34(TalkCond *c, DrawObjFull *p) {
    switch (c->not) {
    case 0: {
        u32 f = ((u32 *)((u8 *)p + CHR(0xD34)))[c->arg];

        return f == c->val;
    }
    case 1: {
        u32 f = ((u32 *)((u8 *)p + CHR(0xD34)))[c->arg];

        return f != c->val;
    }
    case 2:
        return ((u32 *)((u8 *)p + CHR(0xD34)))[c->arg] < c->val;
    case 3:
        return ((u32 *)((u8 *)p + CHR(0xD34)))[c->arg] > c->val;
    case 4:
        return ((u32 *)((u8 *)p + CHR(0xD34)))[c->arg] <= c->val;
    case 5:
        return ((u32 *)((u8 *)p + CHR(0xD34)))[c->arg] >= c->val;
    default:
        return 0;
    }
}

/* Talk condition 0x26: compares number c->arg of a second list of numbers the character keeps at 0xD54 (each 4
   bytes; what it holds in the game is not known yet) with c->val, by operator c->not (the file top lists them).
   Name: worked out from what it does (first given by a fan's label list).
   Written this way so it rebuilds the original exactly; the game plays the same. match: the field is read into a
   named local for == and !=, which puts the two numbers of the compare in the original's order.
   Games: File 1 only.
   Versions: Japanese. */
s32 condition_compare_indexed_actor_d54(TalkCond *c, DrawObjFull *p) {
    switch (c->not) {
    case 0: {
        u32 f = ((u32 *)((u8 *)p + CHR(0xD54)))[c->arg];

        return f == c->val;
    }
    case 1: {
        u32 f = ((u32 *)((u8 *)p + CHR(0xD54)))[c->arg];

        return f != c->val;
    }
    case 2:
        return ((u32 *)((u8 *)p + CHR(0xD54)))[c->arg] < c->val;
    case 3:
        return ((u32 *)((u8 *)p + CHR(0xD54)))[c->arg] > c->val;
    case 4:
        return ((u32 *)((u8 *)p + CHR(0xD54)))[c->arg] <= c->val;
    case 5:
        return ((u32 *)((u8 *)p + CHR(0xD54)))[c->arg] >= c->val;
    default:
        return 0;
    }
}

/* Talk condition 0x23: answers whether the character carries an item of sort c->arg (Char_HasItemOfSort: eight sorts
   picked by the items' flags; which kinds of item each sort is, such as herbs or weapons, has not been checked):
   c->val 0 asks for none, any other value for one; c->not 1 turns the answer round.
   Name: worked out from what it does (first given by a fan's label list).
   Written this way so it rebuilds the original exactly; the game plays the same. match: one way out of the function
   through a result variable (the original does not repeat its closing code in each branch).
   Games: Both games.
   Versions: Japanese. */
s32 condition_compare_inventory_selector(TalkCond *c, DrawObjFull *p) {
    s32 r;

    if (c->val == 0) {
        if (Char_HasItemOfSort(p, (s8)c->arg) == 0) {
            r = c->not == 0;
        } else {
            r = c->not == 1;
        }
    } else {
        if (Char_HasItemOfSort(p, (s8)c->arg) != 0) {
            r = c->not == 0;
        } else {
            r = c->not == 1;
        }
    }
    return r;
}

/* Talk condition 0x25: answers 1 when a number the character keeps at 0xD33 (one byte; what it holds in the game is
   not known yet) is c->val (c->not 0), or is not (c->not 1).
   Name: worked out from what it does (first given by a fan's label list).
   How the games differ: the byte sits at 0xD33 in File 1 and 0xD37 in File 2.
   Games: Both games.
   Versions: Japanese. */
s32 condition_compare_actor_d33_to_word(TalkCond *c, DrawObjFull *p) {
    if (FIELD(p, u8, VER(0xD33, 0xD37)) == c->val) {
        return c->not == 0;
    }
    return c->not == 1;
}

/* Talk condition 0x27: answers 1 when the character's health code, plus 0x40 when it carries an item of sorts 2 to 4
   (see condition 0x23), is c->val. The health code (pack_health_band_by_counter_300_700) puts three things in one
   number, so one condition can ask for all of them: 0, 1 or 2 by the number at 0xD14 (split at 300 and 700), plus
   3, 6 or 9 by health (from 2%, 20% and 50% of full health), plus 0x10 when bleeding or 0x20 when poisoned.
   Name: worked out from what it does (first given by a fan's label list).
   Written this way so it rebuilds the original exactly; the game plays the same. match: each yes-or-no answer is
   cut to one signed byte before it is added in, as the original does after each call.
   Games: File 1 only.
   Versions: Japanese. */
s32 condition_compare_actor_packed_status(TalkCond *c, DrawObjFull *p) {
    s32 r;
    s32 held;

    held = (s8)Char_HasItemOfSort(p, 2);
    held |= (s8)Char_HasItemOfSort(p, 3);
    held |= (s8)Char_HasItemOfSort(p, 4);
    r = pack_health_band_by_counter_300_700(p);
    if (held) {
        r |= 0x40;
    }
    if (c->val == r) {
        return 1;
    }
    return 0;
}

/* Talk condition 0x28: as condition 0x27 above, with the second health code (pack_actor_health_d14_and_hundred). It
   differs from the first only in where it splits the number at 0xD14 (400 and 600) and in adding 0x100, so a line
   can tell which code it asks for.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 condition_compare_actor_packed_bit(TalkCond *c, DrawObjFull *p) {
    s32 r;
    s32 held;

    held = (s8)Char_HasItemOfSort(p, 2);
    held |= (s8)Char_HasItemOfSort(p, 3);
    held |= (s8)Char_HasItemOfSort(p, 4);
    r = pack_actor_health_d14_and_hundred(p);
    if (held) {
        r |= 0x40;
    }
    if (c->val == r) {
        return 1;
    }
    return 0;
}

/* Talk condition 0x29: as condition 0x27 above, with the third health code (pack_actor_health_d14_hundred): the
   number at 0xD14 split at 200 and 800, and 0x200 added.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 condition_compare_actor_bit(TalkCond *c, DrawObjFull *p) {
    s32 r;
    s32 held;

    held = (s8)Char_HasItemOfSort(p, 2);
    held |= (s8)Char_HasItemOfSort(p, 3);
    held |= (s8)Char_HasItemOfSort(p, 4);
    r = pack_actor_health_d14_hundred(p);
    if (held) {
        r |= 0x40;
    }
    if (c->val == r) {
        return 1;
    }
    return 0;
}

/* Talk condition 0x2A: as condition 0x27 above, with the fourth health code (pack_actor_health_hundred): the number
   at 0xD14 split at 400 and 800, and 0x300 added.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
s32 condition_health_and_held_bit_equals(TalkCond *c, DrawObjFull *p) {
    s32 r;
    s32 held;

    held = (s8)Char_HasItemOfSort(p, 2);
    held |= (s8)Char_HasItemOfSort(p, 3);
    held |= (s8)Char_HasItemOfSort(p, 4);
    r = pack_actor_health_hundred(p);
    if (held) {
        r |= 0x40;
    }
    if (c->val == r) {
        return 1;
    }
    return 0;
}

/* Talk condition 0x2B: compares the frames between the character's last two lines (talkGap, 30 a second) with
   c->val, by operator c->not (the file top lists them).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 TalkCond_CompareTalkGap(TalkCond *c, DrawObjFull *p) {
    switch (c->not) {
    case 0:
        return p->talkGap == c->val;
    case 1:
        return p->talkGap != c->val;
    case 2:
        return p->talkGap < c->val;
    case 3:
        return p->talkGap > c->val;
    case 4:
        return p->talkGap <= c->val;
    case 5:
        return p->talkGap >= c->val;
    default:
        return 0;
    }
}

/* Talk condition 0x2F: answers 1 when flag c->arg of the flag bank (FlagBank_Test, 1 on) equals c->val (c->not 0) or
   differs (any other c->not).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 condition_compare_unbounded_byte_bank(TalkCond *c, DrawObjFull *p) {
    s32 on = 0;

    if (FlagBank_Test(c->arg) == 1) {
        on = 1;
    }
    if (c->not == 0) {
        return on == c->val;
    }
    return on != c->val;
}
