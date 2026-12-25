/* BOTH GAMES | game > game flow > record_log.c */
/* The record of the play: emptying it when a scenario starts, and counting how many scoring events the scenario has.

   How the games differ: File 2's score record is smaller (0x5C bytes against 0xE8).

   Games: Both games.
   Versions: Japanese. */
#include "common.h"
#include "options.h"
#include "recordlog.h"
#include "game_game_flow_decls.h"

#ifdef VERSION_F2
extern u8 gScoreRecords[0x5C];
#else
extern u8 gScoreRecords[0xE8];
#endif
extern u8 D_0035D430[0x40];
extern u8 D_0035D3F0[0x40];

/* Empties the log of the play (the list of what happened that the results screen shows): every entry is cleared and
   put back among the free ones, and the "thrown out" importance level goes back to 0. Records_ClearForScenario calls
   it when a scenario starts.
   Name: worked out from what it does (an early guess, in lower case).
   Games: Both games.
   Versions: Japanese. */
void clear_record_log(void) {
    u8 i;

    memset(D_0035D470, 0, sizeof(D_0035D470));
    gRecordLast = NULL;
    gRecordFreeCount = RECORD_POOL_SIZE;
    gRecordFirst = NULL;
    gRecordDropLevel = 0;
    for (i = 0; i < RECORD_POOL_SIZE; i++) {
        gRecordFreeStack[i] = &D_0035D470[i];
    }
}

#pragma push
#pragma optimization_level 4
/* Starts a scenario's record afresh, and counts the scenario's scoring events.

   When the game runs it: when a scenario starts.
   Out: nothing; the score, the log and both "done" lists are cleared, and a count in the score records
   (D_003896A4[0]) holds how many different events the scenario's two event tables list (an event listed twice counts
   once).
   Name: worked out from what it does.
   Code note: match: this function is built with a different build setting (optimization level 4), as in the
   original.

   Games: Both games.
   Versions: Japanese. */
void Records_ClearForScenario(void) {
    u32 seen[2];
    RoomEvent *e;
    s32 scenario;

    memset(gScoreRecords, 0, sizeof(gScoreRecords));
    clear_record_log();
    memset(D_0035D430, 0, sizeof(D_0035D430));
    memset(D_0035D3F0, 0, sizeof(D_0035D3F0));
    /* "seen" keeps one on/off mark per event number (64 marks in two words), so that each is counted once. */
    seen[1] = 0;
    seen[0] = 0;
    scenario = D_00359AC0[gOptions.scenario];
    /* The two tables, one after the other. Code note: match: the original has one loop for each table, not one loop
       over both. */
    for (e = D_00359AF0[scenario][0]; e->cond[0] != EVENT_LIST_END; e++) {
        if (!(seen[e->id >> 5] & (1 << (e->id & 0x1F)))) {
            seen[e->id >> 5] |= 1 << (e->id & 0x1F);
            D_003896A4[0]++;
        }
    }
    for (e = D_00359AF0[scenario][1]; e->cond[0] != EVENT_LIST_END; e++) {
        if (!(seen[e->id >> 5] & (1 << (e->id & 0x1F)))) {
            seen[e->id >> 5] |= 1 << (e->id & 0x1F);
            D_003896A4[0]++;
        }
    }
}
#pragma pop
