/* BOTH GAMES | game > game flow > flags and messages > event_flags.c */
/* The game's flag bits. Three sets live here:
   - gWorldState.flagBanks[6], one bit per event flag of the scenario (EvFlag_Set, EvFlag_Clear). EvFlag_PutAsOurs and
     EvFlag_PutAsScenario also tell the other players (EventFlagOwner_Set).
   - the per-player flag blocks at the start of gWorldState, 512 flags (0x10 words) for each player, written with
     PlayerFlag_Set and PlayerFlag_Clear. Online, every player uses block 0; offline each player has a block.
     File 2 ignores a flag number of 512 or more; File 1 does not check.
   - FlagBank_Test and FlagBank_Set: a bank of 128 flags (D_0048AE10), and Map_IsLevelShown and Map_ShowLevel: the
     16 map floors the map shows (gShownMapLevels).
   The flag words of rooms and doors (FlagWord_Set and the like) are in door_flags.c.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "game.h"
#include "options.h"
#include "gamedecl.h"
#include "shared_decls.h"
#include "room_model_turn.h"
#include "world_state.h"


void EventFlagOwner_Set(s32 id, s32 on, s32 player);

/* Sets event flag n (one of the scenario's 512 event flags: a door opened, a scene seen, a puzzle solved). The flag
   helpers below and many scenes call it.
   Name: worked out from what it does.
   How the games differ: File 2 ignores a flag number of 512 or more; File 1 does not check.
   Games: Both games.
   Versions: Japanese. */
void EvFlag_Set(u32 n) {
#ifdef VERSION_F2
    if (n >= 0x200) {
        return;
    }
#endif
    gWorldState.flagBanks[6][n >> 5] |= 1 << (n & 0x1F);
}

/* Clears event flag n.
   Name: worked out from what it does.
   How the games differ: File 2 ignores a flag number of 512 or more; File 1 does not check.
   Games: Both games.
   Versions: Japanese. */
void EvFlag_Clear(u32 n) {
#ifdef VERSION_F2
    if (n >= 0x200) {
        return;
    }
#endif
    gWorldState.flagBanks[6][n >> 5] &= ~(1 << (n & 0x1F));
}

/* Sets (on 1) or clears event flag id and tells the other players online that our player did it. Enemies, zones,
   room scripts and jobs call it whenever something in the story happens.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void EvFlag_PutAsOurs(s32 id, s32 on) {
    if (on != 0) {
        EvFlag_Set(id);
    } else {
        EvFlag_Clear(id);
    }
    EventFlagOwner_Set(id, on, (u8)(gGame.playerNo + 1));
}

/* Sets (on 1) or clears event flag id and tells the other players it came from the scenario, not from a player. The
   room scripts' flag command (Scr_FlagOp) and the enemy sets' commands call it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void EvFlag_PutAsScenario(s32 id, s32 on) {
    if (on != 0) {
        EvFlag_Set(id);
    } else {
        EvFlag_Clear(id);
    }
    EventFlagOwner_Set(id, on, 0);
}

/* Sets flag n of a player. Player flags mark what one player has done or seen, for example a step of a room's puzzle
   (the room puzzle jobs set and clear them). Offline the flag goes in that player's own block of 512 flags, online
   always in block 0 (each machine keeps its own player's flags there).
   Name: worked out from what it does.
   How the games differ: File 2 ignores a flag number of 512 or more; File 1 does not check.
   Games: Both games.
   Versions: Japanese. */
void PlayerFlag_Set(u32 n, u8 player) {
#ifdef VERSION_F2
    if (n >= 0x200) {
        return;
    }
#endif
    if (is_session_offline() == 1) {
        gWorldState.flagBanks[player][n >> 5] |= 1 << (n & 0x1F);
    } else {
        gWorldState.flagBanks[0][n >> 5] |= 1 << (n & 0x1F);
    }
}

/* Clears flag n of a player (a mark of what that player has done or seen), in the same block PlayerFlag_Set uses.
   Name: worked out from what it does.
   How the games differ: File 2 ignores a flag number of 512 or more; File 1 does not check.
   Games: Both games.
   Versions: Japanese. */
void PlayerFlag_Clear(u32 n, u8 player) {
#ifdef VERSION_F2
    if (n >= 0x200) {
        return;
    }
#endif
    if (is_session_offline() == 1) {
        gWorldState.flagBanks[player][n >> 5] &= ~(1 << (n & 0x1F));
    } else {
        gWorldState.flagBanks[0][n >> 5] &= ~(1 << (n & 0x1F));
    }
}

/* Sets (on 1) or clears flag n of a player (a mark of what that player has done or seen). Jobs such as the room
   puzzles, zones and enemies call it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void PlayerFlag_Put(u32 n, s32 on, u8 player) {
    if (on != 0) {
        PlayerFlag_Set(n, player);
    } else {
        PlayerFlag_Clear(n, player);
    }
}

/* Answers 1 when flag n of the small bank of 128 once-only flags (D_0048AE10: the zones' and story items' flags) is
   set. The caller must keep n below 128. The scoring events' conditions (records.c) ask it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 FlagBank_Test(u32 n) {
    return (D_0048AE10[n >> 3] & (1 << (n & 7))) != 0;
}

/* Sets flag n of the small bank of 128 once-only flags (D_0048AE10); a number of 128 or more is ignored. The zones and
   story items set them, so what they start happens only once.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void FlagBank_Set(u32 n) {
    if (n < 0x80) {
        D_0048AE10[n >> 3] |= 1 << (n & 7);
    }
}

/* Answers 1 when the map already shows floor n (only n's remainder after dividing by 16 counts, so it is one of 16
   floors). The message zones and the map screen call it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
s32 Map_IsLevelShown(s32 n) {
    return (gWorldState.shownMapLevels & (1 << (n & 0xF))) != 0;
}

/* Makes the map show floor n (0 to 15), as when you find a floor map; a larger number is ignored. Room script ops
   and the message zones call it.
   Name: worked out from what it does.
   Games: Both games.
   Versions: Japanese. */
void Map_ShowLevel(u32 n) {
    if (n < 0x10) {
        gWorldState.shownMapLevels |= 1 << n;
    }
}
