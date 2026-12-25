/* FILE 2 ONLY | game > talk > conditions > conditions_f2.c */
/* GAME.BIN: File 2's own talk conditions, the tests that decide whether a character may say an ad-lib line (talk
   entry) now. File 2's condition switch (at 0x005CAB40, still in assembly; File 1's is TalkCond_Check) runs the one
   whose number the line gives, whenever a character asks to talk, and gets 1 (allowed) or 0. Most are File 1's
   conditions (conditions.c) with File 2's field places; 0x30 to 0x35 are new in File 2. A condition (TalkCond, read
   here also as CondRec or CondRecord) holds an operator (not, op or invert), an argument (arg) and a value (val).
   Operators: 0 equal, 1 different, 2 less than, 3 more than, 4 at most, 5 at least; any other number answers 0.
   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "actor_f2.h"
#include "actorm.h"
#include "effect.h"
#include "enemy.h"
#include "game.h"
#include "item.h"
#include "object.h"
#include "options.h"
#include "talkcond.h"
#include "ver.h"
#include "actord.h"
#include "gamedecl.h"
#include "rwork.h"
#include "gamecond.h"
#include "job.h"
#include "thing.h"
#include "inventory_screens_f2.h"
#include "game_talk_conditions_decls.h"
#include "enums/actor_type.h"

/* Halfwords of a player that File 2 keeps at 0xD18 and 0xD1A, and inside unkD30. */
#define HALF_D18(p) ((p)->unkD14)
#define HALF_D1A(p) ((p)->unkD16)
#define HALF_D34(p) (*(u16 *)(p)->unkD30)
s32 Char_HasItemOfSort(DrawObjFull *o, s8 sel);
s32 pack_actor_health_d14_and_ba0_status(DrawObjFull *p);
s32 pack_actor_health_d14(DrawObjFull *p);
s32 pack_actor_health_d14_and_ba0_hundred(DrawObjFull *p);

typedef struct CondRec {
    u8 unk0;
    u8 op; /* 0x01 */
    u8 unk2[2];
    s32 value; /* 0x04 */
} CondRec;

extern ActorD gPlayers[];
extern ActorD *gEnemyList;
ActorD *Npc_FindByModel(s32 i);

extern DrawObjFull *gNpcList;     /* the NPCs in use */

#define WORDS_D38(p) ((u32 *)((u8 *)(p) + 0xD38))
#define WORDS_D58(p) ((u32 *)((u8 *)(p) + 0xD58))
s32 func_006BBCB0(void);

/* Talk condition 0x03 (File 1's condition_compare_actor_unsigned_d14): compares a number the character keeps at
   0xD18 (0 to 65535; File 1 keeps it at 0xD14; what it holds in the game is not known yet) with c->val, by operator
   c->not (the file top lists them).
   Games: File 2 only.
   Versions: Japanese. */
s32 func_005CB440(TalkCond *c, DrawObjFull *p) {
    switch (c->not) {
    case 0:
        return HALF_D18(p) == c->val;
    case 1:
        return HALF_D18(p) != c->val;
    case 2:
        return HALF_D18(p) < c->val;
    case 3:
        return HALF_D18(p) > c->val;
    case 4:
        return HALF_D18(p) <= c->val;
    case 5:
        return HALF_D18(p) >= c->val;
    default:
        return 0;
    }
}

/* Talk condition 0x04 (File 1's condition_compare_actor_unsigned_d16): compares a number the character keeps at
   0xD1A, just after condition 0x03's (0 to 65535; what it holds in the game is not known yet), with c->val, by
   operator c->not (the file top lists them).
   Games: File 2 only.
   Versions: Japanese. */
s32 func_005CB4F0(TalkCond *c, DrawObjFull *p) {
    switch (c->not) {
    case 0:
        return HALF_D1A(p) == c->val;
    case 1:
        return HALF_D1A(p) != c->val;
    case 2:
        return HALF_D1A(p) < c->val;
    case 3:
        return HALF_D1A(p) > c->val;
    case 4:
        return HALF_D1A(p) <= c->val;
    case 5:
        return HALF_D1A(p) >= c->val;
    default:
        return 0;
    }
}

/* Talk condition 0x06 (File 1's condition_count_others_in_room): compares how many other shown players are in our
   player's room with the record's value, by its operator.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 TalkCond_CountOthersInRoom(CondRec *rec) {
    u8 count = 0;
    ActorD *actor;
    u8 i;
    u32 localKind;
    u16 *localRoom;

    localKind = *(u8 *)0x4912BD;
    localRoom = &gPlayers[localKind].room;

    for (i = 0; i < 8; i++) {
        actor = &gPlayers[i];
        if (actor->active != 0) {
            if (actor->visible != 0 && localKind != actor->kind && actor->room == *localRoom) {
                count++;
            }
        }
    }
    switch (rec->op) {
    case 0:
        return count == rec->value;
    case 1:
        return count != rec->value;
    case 2:
        return count < rec->value;
    case 3:
        return count > rec->value;
    case 4:
        return count <= rec->value;
    case 5:
        return count >= rec->value;
    }
    return 0;
}

/* Talk condition 0x0A (File 1's TalkCond_TalksToPlayer): answers 1 when the player character this one talks to is
   the record's value (operator 0) or is not (1); 0 while it talks to a non-player character or to no one.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 TalkCond_ListenerCharacter(CondRecord *r, ActorD *a) {
    s16 slot;

    if (a->unkDD7 >= 0) {
        return 0;
    }
    slot = a->unkDD2;
    if (slot < 0) {
        return 0;
    }
    if (r->invert == 0) {
        return r->value == gPlayers[slot].set;
    }
    if (r->invert == 1) {
        return r->value != gPlayers[slot].set;
    }
    return 0;
}

/* Talk condition 0x0B (File 1's condition_compare_nonnegative_fixed): the same code as TalkCond_ListenerCharacter
   (condition 0x0A).
   Games: File 2 only.
   Versions: Japanese. */
s32 func_005CBA60(CondRecord *r, ActorD *a) {
    s16 slot;

    if (a->unkDD7 >= 0) {
        return 0;
    }
    slot = a->unkDD2;
    if (slot < 0) {
        return 0;
    }
    if (r->invert == 0) {
        return r->value == gPlayers[slot].set;
    }
    if (r->invert == 1) {
        return r->value != gPlayers[slot].set;
    }
    return 0;
}

/* Talk condition 0x0C (File 1's TalkCond_TalksToNpc): finds the non-player character p talks to and answers 1 when
   its model is c->val (c->not 0) or is not (c->not 1). @bug: an inactive character in the list is never stepped
   over, so the search never ends if it meets one.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 TalkCond_TalksToNpcF2(TalkCond *c, DrawObjFull *p) {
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
        /* @bug: next is read only for an active one, so an inactive one in the list hangs the game here. */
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

/* Talk condition 0x0D (File 1's condition_find_nonnegative_linked_target): the same code as TalkCond_TalksToNpcF2
   (condition 0x0C), with the same @bug.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 TalkCond_ListenerIsNpc(TalkCond *c, DrawObjFull *p) {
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
        /* @bug: next is read only for an active one, so an inactive one in the list hangs the game here. */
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

/* Talk condition 0x17 (File 1's condition_compare_actor_unsigned_d28): compares how long ago the character was last
   hit with c->val, by operator c->not (the file top lists them). The time is a count of frames since a hit last
   landed on the character (kept at 0xD2C; Player_CountFrameD28 adds 1 each frame, 30 a second), divided by 60, so
   each 1 of c->val is 2 seconds.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_005CC6C0(TalkCond *c, DrawObjFull *p) {
    u32 seconds = (u32)p->unkD28 / 60;

    switch (c->not) {
    case 0:
        return seconds == (u32)c->val;
    case 1:
        return seconds != (u32)c->val;
    case 2:
        return seconds < (u32)c->val;
    case 3:
        return seconds > (u32)c->val;
    case 4:
        return seconds <= (u32)c->val;
    case 5:
        return seconds >= (u32)c->val;
    default:
        return 0;
    }
}

/* Talk condition 0x18 (File 1's condition_compare_actor_unsigned_d2c): compares how long ago the character last hit
   an enemy with c->val, by operator c->not (the file top lists them). The time is a count of frames since an enemy
   last took a hit from the character (kept at 0xD30; Player_CountFrameD2C adds 1 each frame, 30 a second), divided
   by 60, so each 1 of c->val is 2 seconds.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_005CC760(TalkCond *c, DrawObjFull *p) {
    u32 seconds = (u32)p->unkD2C / 60;

    switch (c->not) {
    case 0:
        return seconds == (u32)c->val;
    case 1:
        return seconds != (u32)c->val;
    case 2:
        return seconds < (u32)c->val;
    case 3:
        return seconds > (u32)c->val;
    case 4:
        return seconds <= (u32)c->val;
    case 5:
        return seconds >= (u32)c->val;
    default:
        return 0;
    }
}

/* Talk condition 0x19 (File 1's TalkCond_MotionKindIs): answers 1 when the character's motion kind is c->arg (c->val
   not 0), or is not (c->val 0). The motion kind (motionKind) is a number for what the character is doing, kept so
   others can see it (such as standing, running or aiming; the full list is not worked out yet).
   Games: File 2 only.
   Versions: Japanese. */
s32 func_005CC800(TalkCond *c, DrawObjFull *p) {
    if (c->val != 0) {
        return c->arg == p->motionKind;
    }
    return c->arg != p->motionKind;
}

/* Talk condition 0x1A (File 1's TalkCond_ListenerMotionKind): answers 1 when the motion kind of the one this
   character talks to (a player, or a non-player character found by Npc_FindByModel) is the record's value (when
   the record's "equal" setting is on) or is not (when it is off); 0 when it talks to no one. The motion kind is a
   number for what that one is doing (see condition 0x19).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 TalkCond_ListenerMotionKindIs(CondRecordW *r, ActorD *a) {
    ActorD *e;

    if (a->unkDD7 < 0) {
        s16 slot = a->unkDD2;

        if (slot < 0) {
            return 0;
        }
        e = &gPlayers[slot];
    } else {
        e = Npc_FindByModel(a->unkDD2);
        if (e == NULL) {
            return 0;
        }
    }
    if (r->equal != 0) {
        return r->value == e->motionKind;
    }
    return r->value != e->motionKind;
}

/* Talk condition 0x1E (File 1's condition_compare_actor_unsigned_d30): compares a number the character keeps at
   0xD34 (0 to 65535; what it holds in the game is not known yet) with c->val, by operator c->not (the file top lists
   them).
   Games: File 2 only.
   Versions: Japanese. */
s32 func_005CC9D0(TalkCond *c, DrawObjFull *p) {
    switch (c->not) {
    case 0:
        return HALF_D34(p) == c->val;
    case 1:
        return HALF_D34(p) != c->val;
    case 2:
        return HALF_D34(p) < c->val;
    case 3:
        return HALF_D34(p) > c->val;
    case 4:
        return HALF_D34(p) <= c->val;
    case 5:
        return HALF_D34(p) >= c->val;
    default:
        return 0;
    }
}

/* Talk condition 0x24 (File 1's condition_compare_indexed_actor_d34): compares number c->arg of a list of numbers the
   character keeps at 0xD38 (each 4 bytes; what it holds in the game is not known yet) with c->val, by operator
   c->not (the file top lists them).
   Written this way so it rebuilds the original exactly; the game plays the same. match: the word is read into a
   local for == and != (that puts the two numbers of the compare in the original's order).
   Games: File 2 only.
   Versions: Japanese. */
s32 func_005CCFD0(TalkCond *c, DrawObjFull *p) {
    switch (c->not) {
    case 0: {
        u32 f = WORDS_D38(p)[c->arg];

        return f == c->val;
    }
    case 1: {
        u32 f = WORDS_D38(p)[c->arg];

        return f != c->val;
    }
    case 2:
        return WORDS_D38(p)[c->arg] < c->val;
    case 3:
        return WORDS_D38(p)[c->arg] > c->val;
    case 4:
        return WORDS_D38(p)[c->arg] <= c->val;
    case 5:
        return WORDS_D38(p)[c->arg] >= c->val;
    default:
        return 0;
    }
}

/* Talk condition 0x26 (File 1's condition_compare_indexed_actor_d54): compares number c->arg of a second list of
   numbers the character keeps at 0xD58 (each 4 bytes; what it holds in the game is not known yet) with c->val, by
   operator c->not (the file top lists them).
   Written this way so it rebuilds the original exactly; the game plays the same. match: the word is read into a
   local for == and !=, as above.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_005CD0C0(TalkCond *c, DrawObjFull *p) {
    switch (c->not) {
    case 0: {
        u32 f = WORDS_D58(p)[c->arg];

        return f == c->val;
    }
    case 1: {
        u32 f = WORDS_D58(p)[c->arg];

        return f != c->val;
    }
    case 2:
        return WORDS_D58(p)[c->arg] < c->val;
    case 3:
        return WORDS_D58(p)[c->arg] > c->val;
    case 4:
        return WORDS_D58(p)[c->arg] <= c->val;
    case 5:
        return WORDS_D58(p)[c->arg] >= c->val;
    default:
        return 0;
    }
}

/* Makes the second health code for the talk conditions: one number that holds three things, so one condition can ask
   for all of them. It is 0x100, plus 0, 1 or 2 for the number the character keeps at 0xD18 (below 400, below 600,
   above; what that number is in the game is not known yet), plus 3, 6 or 9 for its health (below 20%, below 50%,
   above; nothing below 2%), plus 0x10 when it is bleeding (the value 1 in its status) or else 0x20 when poisoned
   (the value 2). func_005CD640 (condition 0x28) uses it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
s32 pack_actor_health_d14_and_ba0_status(DrawObjFull *o) {
    s32 r;
    s32 pct;
    u32 w;

    pct = (s32)(100.0f * ((f32)o->hp / (f32)o->maxHp));
    if (FIELD(o, u16, 0xD18) < 400) {
        r = 0x100;
    } else if (FIELD(o, u16, 0xD18) < 600) {
        r = 0x101;
    } else {
        r = 0x102;
    }
    /* Written this way so it rebuilds the original exactly; the game plays the same. match: the status is read in
       both arms; read once after them, the result is two steps shorter than the original. */
    if (pct < 2) {
        w = o->status;
    } else {
        if (pct < 20) {
            r += 3;
        } else if (pct < 50) {
            r += 6;
        } else {
            r += 9;
        }
        w = o->status;
    }
    if (w & 1) {
        r |= 0x10;
    } else if (w & 2) {
        r |= 0x20;
    }
    return r;
}

/* Makes the third health code for the talk conditions: as pack_actor_health_d14_and_ba0_status above, but from
   0x200, with the number at 0xD18 split at 200 and 800; the same health and bleeding or poison parts.
   func_005CD6F0 (condition 0x29) uses it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
s32 pack_actor_health_d14(DrawObjFull *o) {
    s32 r;
    s32 pct;
    u32 w;

    pct = (s32)(100.0f * ((f32)o->hp / (f32)o->maxHp));
    if (FIELD(o, u16, 0xD18) < 200) {
        r = 0x200;
    } else if (FIELD(o, u16, 0xD18) < 800) {
        r = 0x201;
    } else {
        r = 0x202;
    }
    /* Written this way so it rebuilds the original exactly; the game plays the same. match: the status is read in
       both arms; read once after them, the result is two steps shorter than the original. */
    if (pct < 2) {
        w = o->status;
    } else {
        if (pct < 20) {
            r += 3;
        } else if (pct < 50) {
            r += 6;
        } else {
            r += 9;
        }
        w = o->status;
    }
    if (w & 1) {
        r |= 0x10;
    } else if (w & 2) {
        r |= 0x20;
    }
    return r;
}

/* Makes the fourth health code for the talk conditions: as pack_actor_health_d14_and_ba0_status above, but from
   0x300, with the number at 0xD18 split at 400 and 800. func_005CD7A0 (condition 0x2A) uses it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 2 only.
   Versions: Japanese. */
s32 pack_actor_health_d14_and_ba0_hundred(DrawObjFull *o) {
    s32 r;
    s32 pct;
    u32 w;

    pct = (s32)(100.0f * ((f32)o->hp / (f32)o->maxHp));
    if (FIELD(o, u16, 0xD18) < 400) {
        r = 0x300;
    } else if (FIELD(o, u16, 0xD18) < 800) {
        r = 0x301;
    } else {
        r = 0x302;
    }
    /* Written this way so it rebuilds the original exactly; the game plays the same. match: the status is read in
       both arms; read once after them, the result is two steps shorter than the original. */
    if (pct < 2) {
        w = o->status;
    } else {
        if (pct < 20) {
            r += 3;
        } else if (pct < 50) {
            r += 6;
        } else {
            r += 9;
        }
        w = o->status;
    }
    if (w & 1) {
        r |= 0x10;
    } else if (w & 2) {
        r |= 0x20;
    }
    return r;
}

/* Talk condition 0x27 (File 1's condition_compare_actor_packed_status): answers 1 when the character's health code
   (pack_health_band_by_counter_300_700: the number at 0xD18 split at 300 and 700, health, and bleeding or poison in
   one number), plus 0x40 when it carries an item of sorts 2 to 4 (sorts by the items' flags, Char_HasItemOfSort;
   which kinds of item they are has not been checked), is c->val.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_005CD590(TalkCond *c, DrawObjFull *p) {
    s32 hasItem;
    s32 state;

    hasItem = (s8)Char_HasItemOfSort(p, 2);
    hasItem |= (s8)Char_HasItemOfSort(p, 3);
    hasItem |= (s8)Char_HasItemOfSort(p, 4);
    state = pack_health_band_by_counter_300_700(p);
    if (hasItem != 0) {
        state |= 0x40;
    }
    if (c->val == state) {
        return 1;
    }
    return 0;
}

/* Talk condition 0x28 (File 1's condition_compare_actor_packed_bit): as condition 0x27 above (func_005CD590), with
   the second health code (pack_actor_health_d14_and_ba0_status): the number at 0xD18 split at 400 and 600 instead,
   and 0x100 added, so a line can tell which code it asks for.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_005CD640(TalkCond *c, DrawObjFull *p) {
    s32 hasItem;
    s32 state;

    hasItem = (s8)Char_HasItemOfSort(p, 2);
    hasItem |= (s8)Char_HasItemOfSort(p, 3);
    hasItem |= (s8)Char_HasItemOfSort(p, 4);
    state = pack_actor_health_d14_and_ba0_status(p);
    if (hasItem != 0) {
        state |= 0x40;
    }
    if (c->val == state) {
        return 1;
    }
    return 0;
}

/* Talk condition 0x29 (File 1's condition_compare_actor_bit): as condition 0x27 above, with the third health code
   (pack_actor_health_d14): the number at 0xD18 split at 200 and 800, and 0x200 added.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_005CD6F0(TalkCond *c, DrawObjFull *p) {
    s32 hasItem;
    s32 state;

    hasItem = (s8)Char_HasItemOfSort(p, 2);
    hasItem |= (s8)Char_HasItemOfSort(p, 3);
    hasItem |= (s8)Char_HasItemOfSort(p, 4);
    state = pack_actor_health_d14(p);
    if (hasItem != 0) {
        state |= 0x40;
    }
    if (c->val == state) {
        return 1;
    }
    return 0;
}

/* Talk condition 0x2A (File 1's condition_health_and_held_bit_equals): as condition 0x27 above, with the fourth
   health code (pack_actor_health_d14_and_ba0_hundred): the number at 0xD18 split at 400 and 800, and 0x300 added.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_005CD7A0(TalkCond *c, DrawObjFull *p) {
    s32 hasItem;
    s32 state;

    hasItem = (s8)Char_HasItemOfSort(p, 2);
    hasItem |= (s8)Char_HasItemOfSort(p, 3);
    hasItem |= (s8)Char_HasItemOfSort(p, 4);
    state = pack_actor_health_d14_and_ba0_hundred(p);
    if (hasItem != 0) {
        state |= 0x40;
    }
    if (c->val == state) {
        return 1;
    }
    return 0;
}

/* Talk condition 0x30, new in File 2: always answers 0 (never allowed).
   Games: File 2 only.
   Versions: Japanese. */
s32 func_005CDB80(void) {
    return 0;
}

/* Talk condition 0x31, new in File 2: answers 1 when a shown enemy of the record's kind (enemy type) is in play;
   enemies the players' aim skips (the value 1 in their enemy flags, as the typewriter has) do not count. Any
   operator other than 0 turns the answer round.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 TalkCond_EnemyKindPresent(CondRecord *r) {
    ActorD *e = gEnemyList;
    s32 found = 0;

    for (; e != NULL; e = e->next) {
        if (e->active != 0 && e->visible != 0 && !(e->unkCB0 & 1) && e->kind == r->value) {
            found = 1;
        }
    }
    if (r->invert == 0) {
        /* Written this way so it rebuilds the original exactly; the game plays the same. match: the original builds
           the negated test from the plain one. */
        return found != 0;
    }
    return !(found != 0);
}

/* Talk condition 0x32, new in File 2: answers 1 when the player is reading a file (document) in the in-game menu and
   its number (get_open_file_page gives the file's number times 65536 plus the page; this takes the file's number)
   is the record's value (operator 0) or is not (1); 0 while no file is open.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 TalkCond_OpenFileGroupIs(CondRecord *r) {
    s32 id = get_open_file_page();
    s32 ok;

    if (id != -1) {
        if (r->invert == 0) {
            ok = (u16)((u32)id >> 16) == r->value;
        } else {
            ok = (u16)((u32)id >> 16) != r->value;
        }
    } else {
        ok = 0;
    }
    return ok;
}

/* Talk condition 0x33, new in File 2: compares the record's value with a number about the map the player is looking
   at (func_006BBCB0, not decompiled yet, gives it while the map page is open; whether it is the floor or the area
   shown has not been checked): equal (operator 0) or different (1); 0 when there is none.
   Games: File 2 only.
   Versions: Japanese. */
s32 func_005CDC80(CondRecord *r) {
    s32 id = func_006BBCB0();
    s32 ok;

    if (id >= 0) {
        if (r->invert == 0) {
            ok = id == r->value;
        } else {
            ok = id != r->value;
        }
    } else {
        ok = 0;
    }
    return ok;
}

/* Talk condition 0x34, new in File 2: answers 1 when a number the game keeps at the fixed place 0x3B31FC (0 to 65535;
   what it holds is not known yet) is c->val (c->not 0) or is not (1); never while it is 0, nor for a
   computer-controlled partner.
   Name: worked out from what it does.
   Written this way so it rebuilds the original exactly; the game plays the same. match: the two (u16) casts make the
   original cut the number it already read to 16 bits twice.
   Games: File 2 only.
   Versions: Japanese. */
s32 TalkCond_GlobalValueIs(TalkCond *c, DrawObjFull *p) {
    s32 now = *(u16 *)0x3B31FC;

    if (now != 0) {
        if (p->type == ACTOR_TYPE_PLAYER && p->isNpc != 0) {
            return 0;
        }
        if (c->not == 0) {
            return (u16)now == c->val;
        }
        return (u16)now != c->val;
    }
    return 0;
}

/* Talk condition 0x35, new in File 2: answers 1 when the page of the file the player is reading (the part of
   get_open_file_page's answer below 65536) is the record's value (operator 0) or is not (1); 0 while no file is
   open.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 TalkCond_OpenFilePage(CondRecord *r) {
    s32 id = get_open_file_page();
    s32 ok;

    if (id != -1) {
        if (r->invert == 0) {
            ok = (u16)id == r->value;
        } else {
            ok = (u16)id != r->value;
        }
    } else {
        ok = 0;
    }
    return ok;
}
