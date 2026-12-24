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

/* Empties the log of the play: every entry is cleared and put back among the free ones.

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
   Out: nothing; the score, the log and both "done" lists are cleared, and D_003896A4 holds how many different events
   the scenario's two event tables list (an event listed twice counts once). Written this way so it rebuilds the
   original exactly; the game plays the same. match: optimization level 4; at the default level 10 instructions differ.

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
    /* "seen" is one bit per event number, so that each is counted once. */
    seen[1] = 0;
    seen[0] = 0;
    scenario = D_00359AC0[gOptions.scenario];
    /* Written this way so it rebuilds the original exactly; the game plays the same. match: one loop per table; a
       loop over the two compiles to 21 instructions fewer than the original. */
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
