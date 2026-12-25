/* BOTH GAMES | game > scripts > room_model_turn.c */
/* GAME.BIN: room script instruction 0x95 (149), which lets the player swing one of the room's models (a door that
   turns with the player) when a room countdown runs out or an event flag arrives, in both script tables.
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

/* Gives countdown number index of the current room. Each room has 24 countdowns in File 1 and 32 in File 2; each
   holds frames left, and the game counts it down while a switch is held (room_counters_f1.c).
   Used by the two script instructions below. Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
static inline u16 *RoomCounter(s32 index) {
    return &VER(gRoomCounters, D_004776E0)[gOptions.room][index];
}

/* Whether event flag n is set (not 0: set). Used by the two script instructions below. Name: worked out from what it
   does.
   Games: Both games.
   Versions: Japanese. */
static inline s32 RoomEventSet(u32 n) {
    u32 *w = &gEventFlags[n >> 5];

    return *w & (1 << (n & 0x1F));
}

/* Room script instruction 0x95 (149): the player swings one of the room's models round with them (a door): it
   starts a task that ties the model to the player's turn. The script gives five numbers: the model (its place in the
   room script's model list), the turn's mode, a countdown of this room, a job slot and an event flag.
   It acts when the countdown has run out and the flag is not set yet, or at once when the flag comes first (the
   countdown is then cut to 0). It then tells the player's interaction job in that slot to finish (and clears that
   job's player flag when it has one), starts the model's turn (mode 6 when the mode number is not 0) and sets the
   flag. In single play it uses our own player's jobs; online, player 0's. Answers 0 (go on).
   Runs from the room's script; you see the model swing round with the player. Name: worked out from what it does.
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

/* Room script instruction 0x95 (149) in the per-player table (gScriptOpHandlersPerPlayer, used in single play): the
   same model swing as Scr_TriggerRoomModelTurn, with three differences. It acts only once the countdown has run out
   while the flag is still not set (an early flag does not start it). It closes our player's interaction job in that
   slot itself when that job has reached its step 6: it shuts the item status screen, gives the player reaction 0x1C,
   clears the job's player flag, lets go of the job's claim (the mark that stops two players using one thing at once)
   and ends the job. And it always uses our own player.
   Answers 0 (go on). Runs from the room's script in single play; you see the model swing round with the player.
   Name: worked out from what it does (first given by a fan's label list). The name does not fit: it starts no
   callback.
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
