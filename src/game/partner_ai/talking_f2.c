/* FILE 2 ONLY | game > partner ai > talking_f2.c */
/* SINGLE.BIN, File 2's computer-controlled partner: the ad-libs it calls. A partner never speaks itself: it leaves an
   ad-lib number and a delay in its character, and the talk code (Talk_Update in game/talk/speech) says it. File 2
   queues up to two ad-libs, where File 1 queues one (see talking_f1.c). Where to start: Partner_RollObeyAdLib answers
   the player's ad-lib, and Partner_QueueAdLib leaves the partner's own ad-lib (through Partner_QueueAdLibEntry). The
   danger flags they read are set in danger_f2.c, and the capsule shooter and item functions of the partner are in
   partner_items_f2.c. inDanger here is File 2's level byte (0 to 2), which Partner_Restart sets once from the
   partner's and the player's characters (choosing_a_goal_f2.c); it is not a danger flag. Delays are in frames, 30 a
   second.

   Games: File 2 only.
   Versions: Japanese. */
#include "partner_ai_file2.h"
#include "partner_ai_talking.h"

/* The partner's talk tables, in the order of the original file. */
DangerRule gPlayerDangerRules[8][8] = {
    {
        { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 0, 1 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 0, 1 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 0, 1 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 0, 1 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 0, 1 }, { 0, 0, 0, 0 }, 0 },
    },
    {
        { { 0, 0, 0, 1 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 1, 1 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 1, 1, 1 }, { 0, 0, 0, 0 }, 1 },
        { { 0, 0, 1, 1 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 1, 1 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 0, 1 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 1, 1, 1 }, { 0, 0, 0, 0 }, 1 },
        { { 0, 0, 1, 1 }, { 0, 0, 0, 0 }, 0 },
    },
    {
        { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 0, 1 }, { 0, 1, 1, 1 }, 1 },
        { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 0, 0 }, { 0, 0, 1, 1 }, 1 },
        { { 0, 0, 0, 0 }, { 0, 0, 1, 1 }, 1 },
        { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 0, 1 }, { 0, 1, 1, 1 }, 1 },
        { { 0, 0, 0, 0 }, { 0, 0, 1, 1 }, 1 },
    },
    {
        { { 0, 0, 0, 1 }, { 0, 0, 1, 1 }, 1 },
        { { 0, 0, 0, 1 }, { 0, 0, 1, 1 }, 1 },
        { { 0, 0, 0, 1 }, { 0, 0, 1, 1 }, 1 },
        { { 0, 0, 0, 1 }, { 0, 0, 1, 1 }, 1 },
        { { 0, 0, 0, 1 }, { 0, 1, 1, 1 }, 1 },
        { { 0, 0, 0, 1 }, { 0, 1, 1, 1 }, 1 },
        { { 0, 0, 0, 1 }, { 0, 0, 1, 1 }, 1 },
        { { 0, 1, 1, 1 }, { 0, 1, 1, 1 }, 1 },
    },
    {
        { { 0, 0, 0, 1 }, { 0, 0, 0, 1 }, 0 },
        { { 0, 0, 0, 1 }, { 0, 0, 0, 1 }, 0 },
        { { 0, 0, 0, 0 }, { 0, 0, 0, 1 }, 0 },
        { { 0, 0, 0, 1 }, { 0, 0, 0, 1 }, 0 },
        { { 0, 0, 0, 0 }, { 0, 0, 0, 1 }, 0 },
        { { 0, 0, 0, 1 }, { 0, 0, 0, 1 }, 0 },
        { { 0, 0, 0, 1 }, { 0, 0, 0, 1 }, 0 },
        { { 0, 0, 0, 0 }, { 0, 0, 0, 1 }, 0 },
    },
    {
        { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 0, 1 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 0, 1 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 0, 1 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 0, 1 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, 0 },
        { { 0, 0, 0, 1 }, { 0, 0, 0, 0 }, 0 },
    },
    {
        { { 0, 0, 0, 1 }, { 0, 1, 1, 1 }, 1 },
        { { 0, 0, 0, 0 }, { 0, 0, 0, 1 }, 0 },
        { { 0, 0, 0, 0 }, { 0, 0, 1, 1 }, 0 },
        { { 0, 0, 0, 0 }, { 0, 0, 1, 1 }, 0 },
        { { 0, 0, 0, 1 }, { 0, 1, 1, 1 }, 1 },
        { { 0, 0, 0, 0 }, { 0, 0, 1, 1 }, 0 },
        { { 0, 0, 0, 0 }, { 0, 0, 1, 1 }, 0 },
        { { 0, 0, 0, 0 }, { 0, 0, 1, 1 }, 0 },
    },
    {
        { { 0, 0, 1, 1 }, { 0, 0, 0, 0 }, 1 },
        { { 0, 1, 1, 1 }, { 0, 0, 0, 0 }, 1 },
        { { 0, 0, 1, 1 }, { 0, 0, 0, 0 }, 1 },
        { { 0, 1, 1, 1 }, { 0, 0, 1, 1 }, 1 },
        { { 0, 0, 1, 1 }, { 0, 0, 0, 0 }, 1 },
        { { 0, 0, 1, 1 }, { 0, 0, 0, 0 }, 1 },
        { { 0, 0, 1, 1 }, { 0, 0, 0, 0 }, 1 },
        { { 0, 0, 1, 1 }, { 0, 0, 0, 0 }, 1 },
    },
};

DangerRule gOwnDangerRules[8] = {
    { { 0, 0, 0, 1 }, { 0, 0, 0, 0 }, 0 },
    { { 0, 0, 0, 1 }, { 0, 0, 0, 1 }, 0 },
    { { 0, 1, 1, 1 }, { 0, 1, 1, 1 }, 1 },
    { { 0, 0, 1, 1 }, { 0, 0, 1, 1 }, 1 },
    { { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, 0 },
    { { 0, 0, 1, 1 }, { 0, 0, 1, 1 }, 0 },
    { { 0, 1, 1, 1 }, { 0, 0, 0, 0 }, 1 },
    { { 0, 0, 1, 1 }, { 0, 0, 0, 1 }, 1 },
};

s8 gObeyPercent[8][4][3] = {
    20, 90, 100, 100, 100, 100, 10, 70, 80, 5, 70, 80, 10, 45, 70, 100,
    100, 100, 5, 90, 95, 5, 80, 85, 5, 25, 90, 100, 100, 100, 5, 40,
    90, 10, 70, 95, 5, 50, 70, 100, 100, 100, 5, 80, 95, 5, 80, 90,
    5, 40, 70, 100, 100, 100, 10, 40, 90, 5, 75, 80, 20, 70, 90, 100,
    100, 100, 5, 45, 75, 5, 75, 80, 5, 80, 100, 100, 100, 100, 10, 90,
    100, 50, 90, 100, 10, 80, 95, 100, 100, 100, 5, 70, 80, 5, 80, 90,
};

AdLibEntry gAdLibEntries[20] = {
    { 1, 15, { { 4, 11, 1 }, { 11, 1, 0 }, { 11, 2, 1 } },
      { { 70, 60, 95, 70, 20, 95, 75, 80 }, { 60, 80, 90, 60, 45, 90, 60, 70 }, { 90, 90, 95, 90, 75, 90, 80, 86 } } },
    { 1, 15, { { 4, 1, 11 }, { 11, 1, 0 }, { 11, 2, 0 } },
      { { 70, 60, 95, 70, 20, 95, 75, 80 }, { 60, 80, 90, 60, 45, 90, 60, 70 }, { 90, 90, 95, 90, 75, 90, 80, 86 } } },
    { 1, 20, { { 11, 0, 0 }, { 11, 0, 0 }, { 6, 2, 11 } },
      { { 70, 80, 70, 70, 20, 60, 50, 50 }, { 100, 95, 80, 95, 60, 90, 100, 80 }, { 100, 100, 90, 95, 90, 100, 90,
          100 } } },
    { 0, 40, { { 6, 0, 0 }, { 11, 0, 0 }, { 6, 11, 3 } },
      { { 30, 30, 60, 40, 20, 10, 10, 30 }, { 40, 50, 70, 40, 20, 30, 30, 40 }, { 50, 50, 80, 40, 50, 40, 40, 40 } } },
    { 2, 20, { { 4, 1, 11 }, { 11, 1, 0 }, { 11, 2, 0 } },
      { { 60, 50, 90, 70, 30, 90, 60, 50 }, { 50, 40, 90, 70, 20, 80, 30, 60 }, { 80, 80, 80, 80, 50, 70, 70, 80 } } },
    { 0, 15, { { 10, 0, 0 }, { 10, 0, 0 }, { 6, 5, 10 } },
      { { 90, 80, 80, 70, 30, 90, 70, 70 }, { 90, 80, 80, 85, 70, 80, 90, 80 }, { 95, 95, 100, 95, 95, 95, 95, 95 } } },
    { 0, 15, { { 10, 0, 0 }, { 10, 0, 0 }, { 6, 5, 10 } },
      { { 90, 80, 80, 70, 30, 90, 70, 70 }, { 90, 80, 80, 85, 70, 80, 90, 80 }, { 95, 95, 100, 95, 95, 95, 95, 95 } } },
    { 0, 15, { { 5, 10, 0 }, { 10, 0, 0 }, { 6, 10, 0 } },
      { { 95, 90, 40, 80, 50, 60, 50, 70 }, { 95, 80, 80, 80, 80, 80, 80, 90 }, { 95, 95, 100, 95, 95, 95, 95, 95 } } },
    { 0, 15, { { 10, 0, 0 }, { 10, 0, 0 }, { 10, 0, 0 } },
      { { 60, 50, 90, 50, 30, 95, 40, 60 }, { 90, 90, 90, 90, 80, 90, 80, 80 }, { 100, 100, 100, 100, 100, 100,
          100, 100 } } },
    { 0, 32, { { 11, 0, 0 }, { 11, 0, 0 }, { 11, 0, 0 } },
      { { 15, 10, 30, 10, 5, 25, 10, 20 }, { 25, 20, 40, 25, 5, 35, 10, 20 }, { 25, 20, 45, 25, 5, 35, 15, 25 } } },
    { 0, 15, { { 11, 0, 0 }, { 11, 0, 0 }, { 11, 0, 0 } },
      { { 45, 40, 60, 40, 25, 40, 20, 50 }, { 70, 60, 90, 60, 55, 75, 60, 60 }, { 95, 95, 100, 95, 95, 95, 95, 95 } } },
    { 2, 25, { { 3, 0, 0 }, { 3, 0, 0 }, { 3, 0, 0 } },
      { { 70, 75, 70, 85, 70, 70, 70, 90 }, { 100, 100, 100, 100, 100, 100, 100, 100 }, { 100, 100, 100, 100, 100,
          100, 100, 100 } } },
    { 0, 10, { { 11, 0, 0 }, { 11, 0, 0 }, { 11, 0, 0 } },
      { { 70, 70, 70, 70, 70, 70, 70, 70 }, { 90, 90, 90, 90, 90, 90, 90, 90 }, { 100, 100, 100, 100, 100, 100,
          100, 100 } } },
    { 2, 25, { { 11, 0, 0 }, { 11, 0, 0 }, { 11, 0, 0 } },
      { { 60, 50, 70, 70, 20, 70, 50, 70 }, { 90, 85, 90, 85, 40, 75, 80, 100 }, { 95, 95, 100, 95, 95, 95, 95,
          100 } } },
    { 2, 25, { { 11, 4, 0 }, { 11, 4, 0 }, { 11, 4, 0 } },
      { { 100, 100, 100, 100, 100, 100, 100, 100 }, { 100, 100, 100, 100, 100, 100, 100, 100 }, { 100, 100, 100,
          100, 100, 100, 100, 100 } } },
    { 1, 15, { { 10, 0, 0 }, { 10, 0, 0 }, { 6, 10, 0 } },
      { { 60, 50, 90, 70, 80, 90, 60, 50 }, { 90, 90, 90, 80, 70, 90, 80, 90 }, { 100, 100, 100, 100, 100, 100,
          100, 100 } } },
    { 0, 15, { { 11, 0, 0 }, { 11, 0, 0 }, { 11, 0, 0 } },
      { { 70, 60, 70, 60, 10, 50, 50, 60 }, { 90, 80, 90, 60, 40, 70, 60, 80 }, { 90, 90, 95, 80, 60, 80, 75, 85 } } },
    { 0, 22, { { 11, 0, 0 }, { 11, 0, 0 }, { 11, 0, 0 } },
      { { 60, 50, 50, 40, 10, 70, 20, 25 }, { 90, 80, 80, 50, 60, 40, 20, 50 }, { 100, 90, 90, 70, 90, 80, 40, 70 } } },
    { 0, 15, { { 9, 0, 0 }, { 9, 0, 0 }, { 9, 0, 0 } },
      { { 70, 50, 30, 50, 10, 30, 30, 70 }, { 70, 60, 75, 60, 30, 50, 35, 80 }, { 90, 70, 80, 70, 65, 60, 60, 90 } } },
    { 1, 15, { { 3, 0, 0 }, { 3, 0, 0 }, { 3, 6, 0 } },
      { { 70, 60, 70, 60, 10, 30, 50, 70 }, { 80, 90, 90, 90, 40, 60, 60, 80 }, { 100, 100, 100, 100, 95, 100,
          100, 100 } } },
};

/* Rolls whether the partner does as the player's ad-lib of this kind asks (kinds 0 to 2, or 3, OBEY_ONCE_PER_ROOM,
   to try once in each room): you see it obey or ignore your call. Answers 1 to obey, 0 not. The chance (in 100) is
   by the player's character, the kind and the partner's inDanger level (0 to 2), raised by 30% (the number kept at
   D_0024925C) when the lead player is in danger and lowered by 30% (D_00249238) when the partner is (danger_f2.c's
   marks). The once-a-room kind fails at once when the partner has already failed in this room, ignores danger, and
   marks the room when it fails. The partner's look step asks it for each ad-lib the player calls.
   Name: worked out from what it does.
   Written this way so it rebuilds the original exactly; the game plays the same. Code note: the answer is kept in
   `hit` and given back at the end; the chance is found in its 8-by-4-by-3 table by adding the three parts in the
   original's order.

   Games: File 2 only.
   Versions: Japanese. */
s32 Partner_RollObeyAdLib(DrawObjFull *o, DrawObjFull *other, s32 kind) {
    f32 chance = ((s8 *)gObeyPercent)[other->character * 12 + kind * 3 + o->inDanger];
    s32 percent;
    s32 hit;
    u16 roll;

    if (kind == OBEY_ONCE_PER_ROOM) {
        hit = 0;
        if (o->room == o->unk107C) {
            hit = 1;
        }
        if (hit) {
            return 0;
        }
    } else {
        if (o->f2_unk1094[0] != 0) {
            chance *= D_0024925C;
        }
        if (o->f2_unk1094[1] != 0) {
            chance *= D_00249238;
        }
    }
    percent = (s32)chance;
    hit = 0;
    if (percent >= 100) {
        hit = 1;
    } else if (chance <= 0.0f) {
        hit = 0;
    } else if ((roll = random_number(1)) != 0 && roll % 100 <= percent) {
        hit = 1;
    }
    if (hit) {
        return 1;
    }
    if (kind == OBEY_ONCE_PER_ROOM) {
        o->unk107C = o->room;
    }
    return 0;
}

/* Queues the ad-lib for a situation. Situations 5 to 8 answer the player's ad-libs: the partner calls ad-lib 9 when
   its strongest goal weight is the situation's own goal, ad-lib 11 when it is goal 3, and the table's otherwise; the
   call itself still goes by chance (Partner_QueueAdLibEntry). A number with the "call this ad-lib" mark
   (SITUATION_CALL_FLAG, 0x80, added to an ad-lib number: 0x81 to 0x8B for ad-libs 1 to 11) queues that ad-lib
   itself, 10 frames (a third of a second) ahead. You hear the partner call it once the delay has run out. Called by
   the goal steps when the situation comes up (0 to 19).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Partner_QueueAdLib(DrawObjFull *obj, u32 what) {
    RemarkOrder *o = (RemarkOrder *)obj;

    switch (what) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
        Partner_QueueAdLibEntry(obj, what);
        break;
    case 5:
    case 6:
    case 7:
    case 8: {
        s32 i;
        u8 strongest;
        u8 most;
        u8 goal;

        switch (what) {
        case 5:
        default:
            goal = 2;
            break;
        case 6:
            goal = 0;
            break;
        case 7:
            goal = 0;
            break;
        case 8:
            goal = 4;
            break;
        }
        strongest = 0;
        most = 0;
        for (i = 0; i < GOAL_COUNT; i++) {
            if (most < obj->weights[i]) {
                most = obj->weights[i];
                strongest = i;
            }
        }
        if (strongest == goal) {
            Partner_QueueAdLibEntry(obj, what | SITUATION_CALL_FLAG);
        } else if (strongest == 3) {
            o->unk10BD = 0xB;
            o->unk10C0 = (u8)gAdLibEntries[what].delay;
        } else {
            Partner_QueueAdLibEntry(obj, what);
        }
        break;
    }
    case 0x81:
    case 0x82:
    case 0x83:
    case 0x84:
    case 0x85:
    case 0x86:
    case 0x87:
    case 0x88:
    case 0x89:
    case 0x8A:
    case 0x8B:
        o->unk10BD = what & SITUATION_MASK;
        o->unk10C0 = 10;
        break;
    }
}

/* Queues the partner's ad-lib for a situation: the number is the table's row, and the "call this ad-lib" mark
   (SITUATION_CALL_FLAG, 0x80) on it gives ad-lib 9 in place of the table's. It calls any only by the chance (in 100)
   for its character and inDanger level. The table gives up to three ad-libs per level: the first is the default,
   and a roll of 30% moves to the next, and again to the one after. The ad-lib then waits the entry's delay. When the
   entry asks for a lead-in, the partner calls ad-lib 7 first and the chosen one about a second later (31 frames).
   Partner_QueueAdLib calls it.
   @bug: when the third roll succeeds and the list has no third ad-lib, the first ad-lib is called again instead of
   keeping the second.
   Name: worked out from what it does.
   Written this way so it rebuilds the original exactly; the game plays the same. Code note: the chance is found by
   adding its table parts in the original's order, and the first ad-lib is read inside the test.

   Games: File 2 only.
   Versions: Japanese. */
void Partner_QueueAdLibEntry(DrawObjFull *obj, s32 id) {
    /* The queued ad-libs. The shared character type does not yet describe File 2's bytes here, so the code reads
       them through a small File 2 type laid over the character (RemarkOrder): 0x10BD is the ad-lib to call first,
       0x10BE the one after it (0 for none), 0x10C0 the frames before the first and 0x10C2 the frames between them. */
    RemarkOrder *o = (RemarkOrder *)obj;
    s32 leadIn;
    AdLibEntry *entry = &gAdLibEntries[id & SITUATION_MASK];
    u8 adLib = 0;
    s32 next;

    if (random_number(1) % 100 < *(entry->percent[0] + obj->character + obj->inDanger * 8)) {
        switch (entry->leadIn) {
        default:
            leadIn = 0;
            break;
        case 1:
            leadIn = random_number(1) & 1;
            break;
        case 2:
            leadIn = 1;
            break;
        }
        if (id & SITUATION_CALL_FLAG) {
            adLib = 9;
        } else if ((next = entry->adLib[obj->inDanger][0]) != 0) {
            adLib = next;
            if (random_number(1) % 100 >= ADLIB_SWAP_ROLL) {
                if ((next = entry->adLib[obj->inDanger][1]) != 0) {
                    adLib = next;
                    if (random_number(1) % 100 >= ADLIB_SWAP_ROLL) {
                        next = entry->adLib[obj->inDanger][2];
                        if (next == 0) {
                            adLib = entry->adLib[obj->inDanger][0];
                        } else {
                            adLib = next;
                        }
                    }
                }
            }
        }
        if (adLib != 0) {
            if (leadIn != 0) {
                o->unk10BD = 7;
                o->unk10C0 = entry->delay;
                o->unk10BE = adLib;
                o->unk10C2 = gOptions.halfRate != 0 ? 31 : 62;
            } else {
                o->unk10BD = adLib;
                o->unk10C0 = entry->delay;
                o->unk10BE = 0;
                o->unk10C2 = 0;
            }
        }
    }
}
