/* BOTH GAMES | game > game flow > records.c */
/* The record of the play: the scoring events of a scenario (things the player can do once for points), and the log that
   notes what happened and when.

   Each scenario has two tables of events. The first is tested every frame: an event whose two conditions both hold is
   awarded once. The second is awarded when something in the game calls for it by number. The log has a fixed number of
   entries. Each entry has a level of importance; when the log is full, the least important entries are thrown out to
   make room.

   Games: Both games.
   Versions: Japanese. */
#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "recordlog.h"
#include "collection_f2.h"
#include "game_game_flow_decls.h"
#include "game_flow_flags_and_messages_decls.h"
#include "shared_decls.h"
#include "game_setup.h"
#include "room_model_turn.h"
#include "world_state.h"


/* The log keeps times up to this many frames (just under 50 hours at 60 frames a second). */
#define MAX_RECORD_FRAMES 0xA4C478

/* One byte per event of the first table: 1 once it has been awarded. */
extern u8 D_0035D430[];
s32 Char_IsOutOfGame(DrawObjFull *p, s32 a);

/* Tests bit n of a row of bits kept 32 to a word. */
#define BIT(a, n) ((a)[(n) >> 5] & (1 << ((n) & 0x1F)))

/* Answers not 0 when flag i is on in a list of on/off flags kept 32 to a word: the same test as BIT, done another way
   (it first finds the word that holds flag i). The event conditions use one form for the items' flags and the other
   for the event flags (test_event_condition).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static inline u32 TestBit(const u32 *bits, u16 i) {
    const u32 *w = &bits[i >> 5];

    return *w & (1 << (i & 0x1F));
}

/* Tells whether one condition of a scoring event holds now.

   In: e, the event (its two numbers arg[0] and arg[1] go with the condition); cond, the condition's number. Out: 1 when
   it holds; 0 when not.
        0       always
        2       this player is the owner of flag arg[0] (gWorldState.flagOwner)
        7, 12   this player owns both flags arg[0] and arg[1] (7), or either (12)
        3, 14   event flag arg[0] is on (flag bank 6 holds the event flags; 14: and event flag arg[1])
        4, 13   scene flag arg[0] is on (13: and arg[1])
        5       once-only flag arg[0] is on (FlagBank_Test, the small bank of 128)
        6       the map levels shown so far match arg[0]
        11      the difficulty is 3 (very hard)
        15      this player's character is still in the game
        16      (File 2) the four players' points together reach arg[0]

   How the games differ: Condition 6: File 1 wants the word equal to arg[0], File 2 wants all of arg[0]'s bits set.
   Condition 15 tests status flag 0x80 in File 1 and 0x20 in File 2. Condition 16 is File 2's only.

   func_0034B260 (every frame) and trigger_scenario_event ask it for each event.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 test_event_condition(RoomEvent *e, u8 cond) {
    s32 me;

    switch (cond) {
    case 0:
        return 1;
    case 2:
        if (gWorldState.flagOwner[e->arg[0]] == gGame.playerNo + 1) {
            return 1;
        }
        break;
    case 3:
        if (TestBit(gWorldState.flagBanks[6], e->arg[0])) {
            return 1;
        }
        break;
    case 4:
        if (BIT(gWorldState.flags, e->arg[0])) {
            return 1;
        }
        break;
    case 5:
        if (FlagBank_Test(e->arg[0]) != 0) {
            return 1;
        }
        break;
    case 6:
#ifdef VERSION_F2
        /* File 2: every room bit of the argument must be set */
        if ((e->arg[0] & gWorldState.shownMapLevels) == e->arg[0]) {
#else
        if (gWorldState.shownMapLevels == e->arg[0]) {
#endif
            return 1;
        }
        break;
    case 7:
        me = gGame.playerNo + 1;
        if (gWorldState.flagOwner[e->arg[0]] == me && gWorldState.flagOwner[e->arg[1]] == me) {
            return 1;
        }
        break;
    case 11:
        if (gGame.difficulty == 3) {
            return 1;
        }
        break;
    case 12:
        me = gGame.playerNo + 1;
        if (gWorldState.flagOwner[e->arg[0]] == me || gWorldState.flagOwner[e->arg[1]] == me) {
            return 1;
        }
        break;
    case 13:
        if (BIT(gWorldState.flags, e->arg[0]) && BIT(gWorldState.flags, e->arg[1])) {
            return 1;
        }
        break;
    case 14:
        if (TestBit(gWorldState.flagBanks[6], e->arg[0]) && TestBit(gWorldState.flagBanks[6], e->arg[1])) {
            return 1;
        }
        break;
    case 15:
        if (Char_IsOutOfGame(&gPlayers[gGame.playerNo], 0) != 0 ||
#ifdef VERSION_F2
            (gPlayers[gGame.playerNo].status & 0x20)) {
#else
            (gPlayers[gGame.playerNo].status & 0x80)) {
#endif
            return 0;
        }
        return 1;
#ifdef VERSION_F2
    case 16:            /* the four players' counts together reach the argument */
        if (e->arg[0]
            <= (s16)(gWorldState.points[0] + gWorldState.points[1] + gWorldState.points[2] + gWorldState.points[3])) {
            return 1;
        }
        break;
#endif
    }
    return 0;
}


s32 release_record_node(RecordNode *n);

/* Takes a free log entry, cleared, and adds it at the end of the log.

   Out: the entry; nothing (NULL) when none is free.

   log_event_record and Log_EventRecordWithValues call it for each entry they log.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
RecordNode *alloc_record_node(void) {
    RecordNode *n;

    if (gRecordFreeCount == 0) {
        return NULL;
    }
    gRecordFreeCount--;
    n = gRecordFreeStack[gRecordFreeCount];
    memset(n, 0, sizeof(RecordNode));
    if (gRecordFirst == NULL) {
        gRecordLast = n;
        gRecordFirst = n;
        n->prev = NULL;
        n->next = NULL;
    } else {
        n->next = NULL;
        n->prev = gRecordLast;
        gRecordLast->next = n;
        gRecordLast = n;
    }
    return n;
}

/* Makes room in a full log by throwing out its least important entries.

   Each entry has a level of importance from 0 (least) to 9 (most). Out: 1 when a level was thrown out; 0 when nothing
   more can go. Each call frees every entry at or below the current "thrown out" level, then raises that level by one
   (up to 9). From then on, entries of the levels thrown out (below the new level) are no longer logged.

   log_event_record and Log_EventRecordWithValues call it when the log is full.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 drop_low_level_records(void) {
    RecordNode *n;
    RecordNode *next;

    if (gRecordDropLevel >= 9) {
        return 0;
    }
    if (gRecordFreeCount == RECORD_POOL_SIZE) {
        return 0;
    }
    n = gRecordFirst;
    while (n != NULL) {
        if ((u8)n->level <= gRecordDropLevel) {
            next = n->next;
            if (release_record_node(n) == 0) {
                return 0;
            }
            n = next;
        } else {
            n = n->next;
        }
    }
    gRecordDropLevel++;
    return 1;
}

/* Logs that scoring event "id" happened, with the time played so far, at the top level of importance (9).

   If the log is full it first makes room; if no room can be made, the event is not logged.

   func_0034B260 and trigger_scenario_event call it when they award an event.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void log_event_record(u16 id) {
    RecordNode *n;
    u32 frames;

    for (;;) {
        if (gRecordFreeCount) {
            n = alloc_record_node();
            if (n == NULL) {
                return;
            }
            n->used = 1;
            n->time = gGame.playFrames;
            frames = n->time;
            if (frames > MAX_RECORD_FRAMES) {
                frames = MAX_RECORD_FRAMES;
            }
            n->time = frames;
            n->id = id;
            n->level = 9;
            return;
        }
        if (gRecordDropLevel >= 9 || drop_low_level_records() == 0) {
            return;
        }
    }
}

/* Logs something that happened in play (a pick-up, a death, a revival) with two values and the room it happened in.

   In: id, what happened; a and b, two values that go with it. Out: nothing. Each id has a level of importance (0 to 9,
   from a table of levels by id, D_00359350); when the log has already thrown that level out, nothing is logged.

   How the games differ: File 2 logs only ids below 40 (0x28).

   The player steps call it when such a thing happens (Char_ShoulderPartner, Char_PickPlayerToHelp,
   Char_AlignAndHoldForPickUpConfirm, Actor_RunDeadAction and others).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Log_EventRecordWithValues(u16 id, u16 a, u16 b) {
    RecordNode *n;
    u32 frames;

#ifdef VERSION_F2
    if (id >= 0x28) {
        return;
    }
#endif
    for (;;) {
        if (gRecordFreeCount) {
            if (gRecordDropLevel > D_00359350[id]) {
                return;
            }
            n = alloc_record_node();
            if (n == NULL) {
                return;
            }
            n->used = 2;
            n->time = gGame.playFrames;
            frames = n->time;
            if (frames > MAX_RECORD_FRAMES) {
                frames = MAX_RECORD_FRAMES;
            }
            n->time = frames;
            n->id = id;
            n->level = D_00359350[id];
            n->unk12 = a;
            n->unk14 = b;
            n->unk10 = gOptionsRoom[0];
            return;
        }
        if (gRecordDropLevel >= 9 || drop_low_level_records() == 0) {
            return;
        }
    }
}

/* Awards a scoring event: marks it done and adds its points to the score.

   func_0034B260 and trigger_scenario_event call it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void award_scenario_event(RoomEvent *e) {
    D_00389698[e->id >> 5] |= 1 << (e->id & 0x1F);
    D_003896A0[0] += e->points;
}

/* Once a frame: awards every event of the scenario's first table whose two conditions both hold now. Each event is
   awarded once, and logged.

   Game_UpdateFrame calls it every frame.
   Games: Both games.
   Versions: Japanese. */
void func_0034B260(void) {
    RoomEvent *e = D_00359AF0[D_00359AC0[gOptions.scenario]][0];
    u8 *done;
    s32 i;

    for (i = 0; e->cond[0] != EVENT_LIST_END; e++, i++) {
        done = &D_0035D430[i];
        if (*done == 0 && test_event_condition(e, e->cond[0]) == 1 && test_event_condition(e, e->cond[1]) == 1) {
            award_scenario_event(e);
            *done = 1;
            log_event_record(e->id);
        }
    }
}

/* One byte per event of the second table: 1 once it has been awarded. */
extern s8 D_0035D3F0[];

/* Awards the events of the scenario's second table that wait for one happening.

   When the game runs it: when something in the game reports happening number "op".
   In: op, the number. Out: nothing; every event not yet awarded whose first condition is 1 and whose arg[0] equals op
   is awarded and logged.

   The item uses call it with the item's happening number (Char_UseItemById, Item_UseOnCharacter, Item_UseOnce,
   ItemSlot_TurnIntoNextItem and others).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void trigger_scenario_event(s32 op) {
    u16 id;
    RoomEvent *e;
    s32 i;

    is_session_offline();
    id = op;
    e = D_00359AF0[D_00359AC0[gOptions.scenario]][1];
    for (i = 0; e->cond[0] != EVENT_LIST_END; e++, i++) {
        if (D_0035D3F0[i] == 0) {
            switch (e->cond[0]) {
            case 1:
                if (e->arg[0] == id) {
                    award_scenario_event(e);
                    D_0035D3F0[i] = 1;
                    log_event_record(e->id);
                }
                break;
            }
        }
    }
}

/* Takes an entry out of the log and puts it back among the free ones.

   Out: 1 when done; 0 when every entry is free already.

   drop_low_level_records calls it for each entry it throws out.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 release_record_node(RecordNode *n) {
    if (gRecordFreeCount == RECORD_POOL_SIZE) {
        return 0;
    }
    gRecordFreeStack[gRecordFreeCount] = n;
    gRecordFreeCount++;
    if (gRecordFirst == n) {
        if (n->next == NULL) {
            gRecordLast = NULL;
            gRecordFirst = NULL;
        } else {
            n->next->prev = NULL;
            gRecordFirst = n->next;
        }
        return 1;
    }
    if (gRecordLast == n) {
        if (n->prev == NULL) {
            gRecordLast = NULL;
            gRecordFirst = NULL;
        } else {
            n->prev->next = NULL;
            gRecordLast = n->prev;
        }
        return 1;
    }
    n->prev->next = n->next;
    n->next->prev = n->prev;
    return 1;
}
