/* BOTH GAMES | game > scripts > room_model_turn.c */
/* GAME.BIN: room script op 0x95, which turns one of the room's models when a room counter runs out or an event flag
   arrives, in both script tables.
   Games: Both games.
   Versions: Japanese. */
#include "common.h"
#include "ver.h"
#include "object.h"
#include "gamedecl.h"
#include "options.h"
#include "game.h"
#include "job.h"
#include "room_model_turn.h"

/* Gives room counter index of the current room (File 1 has 24 a room, File 2 has 32).
   Games: Both games.
   Versions: Japanese. */
static inline u16 *RoomCounter(s32 index) {
    return &VER(gRoomCounters, D_004776E0)[gOptions.room][index];
}

/* Whether event flag n is set.
   Games: Both games.
   Versions: Japanese. */
static inline s32 RoomEventSet(u32 n) {
    u32 *w = &gEventFlags[n >> 5];

    return *w & (1 << (n & 0x1F));
}

/* Room script op 0x95: turns one of the room's models (the player's turn-model task) when room counter args[2] has
   run out and flag args[4] is not set yet, or at once when the flag comes first (the counter is then cut to 0). It
   also tells the player's interaction job in slot args[3] to finish, starts the turn of model args[0] (mode 6 when
   args[1] is set) and sets the flag. Answers 0 (go on).
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Scr_TriggerRoomModelTurn(u32 *args) {
    s32 modelIndex = args[0];
    s32 mode = args[1];
    s32 counterIndex = args[2];
    s32 slot = args[3];
    u32 flag = args[4];
    s32 start = 0;
    s32 player;
    Job *j;
    ProxyCmd *rec;
    s32 modelId;
    u16 *counter = RoomCounter(counterIndex);

    if ((s16)*counter <= 0) {
        if (!RoomEventSet(flag)) {
            start = 1;
        }
    } else if (RoomEventSet(flag)) {
        *counter = 0;
        start = 1;
    }
    if (start != 0) {
        if (is_session_offline() == 1) {
            player = gGame.playerNo;
        } else {
            player = 0;
        }
        j = &gJobs[player][slot];
        if (j->active != 0 && j->fn == gZoneInteractionJob[0]) {
            j->args[3] = 1;
            rec = (ProxyCmd *)j->args[1];
            if (rec->mode2 == 2) {
                PlayerFlag_Put(rec->id2, 0, 0);
            }
        }
        modelId = ((RoomModelScript *)gOptions.script)->models[modelIndex];
        if (mode != 0) {
            mode = 6;
        }
        Player_StartYawModelTask((u8 *)&gPlayers[gGame.playerNo], modelId, mode);
        EvFlag_PutAsOurs(flag, 1);
    }
    return 0;
}

/* Room script op 0x95 in the per-player table (gScriptOpHandlersPerPlayer, single play): the same as
   Scr_TriggerRoomModelTurn, but it only waits for the counter, and it closes the player's interaction job in slot
   args[3] itself when that job is at step 6 (it shuts the item status, lets go of the claim and ends the job).
   Answers 0 (go on).
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 script_op_start_actor_callback(u32 *args) {
    s32 table = args[0];
    s32 sel = args[1];
    s32 col = args[2];
    s32 slot = args[3];
    u32 flag = args[4];
    s32 free = 0;
    Job *j;
    ProxyCmd *rec;
    s32 id;

    if ((s16)*RoomCounter(col) <= 0) {
        free = 1;
    }
    if (free != 0 && !RoomEventSet(flag)) {
        j = &gJobs[gGame.playerNo][slot];
        if (j->active != 0 && j->fn == gZoneInteractionJob[0] && j->step == 6) {
            ItemMenu_CloseStatus();
            Actor_QueueReaction(&gPlayers[gGame.playerNo], 0x1C);
            rec = (ProxyCmd *)j->args[1];
            if (rec->mode2 == 2) {
                PlayerFlag_Put(rec->id2, 0, gGame.playerNo);
            }
            if (j->interaction.hasClaim != 0) {
                Claim_TakeOrRelease(j->args[0], 0, 0, gGame.playerNo);
            }
            Job_Clear(j);
        }
        id = ((RoomModelScript *)gOptions.script)->models[table];
        if (sel != 0) {
            sel = 6;
        }
        Player_StartYawModelTask((u8 *)&gPlayers[gGame.playerNo], id, sel);
        EvFlag_PutAsOurs(flag, 1);
    }
    return 0;
}
