/* FILE 1 ONLY | game > not sorted yet > zone_and_code_entry_jobs_f1.c */
/* File 1's jobs of Below Freezing Point that run a zone for our player and give a player an event, and the code
   entry's cell writer (its menus are in code_entry_menus_f1.c).
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "thing.h"
#include "gamedecl.h"
#include "item.h"
#include "object.h"
#include "vu0.h"
#include "game_not_sorted_yet_types.h"

extern DrawObjFull gPlayers[];
typedef union {
    f32 f;
    u8 b[4];            /* the same word, a byte per player */
} PlayerBytes;
extern PlayerBytes D_0023A878;
u8 *Zone_FindKind1ById(u8 id);
void Zone_RunKindCallback(u8 *proxy);
void Job_Clear(void *j);

/* Below Freezing Point (job 13 of its list, D_006D65A0): sends our player through the room's doorway zone number 0 (a
   zone of kind 1, where a door walk starts). It writes into the zone our player, our player's number (from the table
   D_0023A878: 0 to 3) and its byte 0x31 copied to 0x3E, runs the zone's step (Zone_RunKindCallback) as if our player
   had stepped in, and ends the same frame. It reads our player's number straight from its memory place 0x48BF7D
   (gGamePlayerNo).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Job_RunKind1ZoneForLocalPlayer(void *job) {
    PlayerBytes v = D_0023A878;
    u8 *proxy;

    proxy = Zone_FindKind1ById(0);
    *(s32 *)(proxy + 0x48) = v.b[*(u8 *)0x48BF7D];
    *(u8 **)(proxy + 0x34) = (u8 *)gPlayers + *(u8 *)0x48BF7D * CHARACTER_SIZE;
    proxy[0x3E] = proxy[0x31];
    Zone_RunKindCallback(proxy);
    Job_Clear(job);
}
typedef struct {
    u8 pad0[0x12];
    s16 cursor;                 /* 0x12 */
    s16 digit[4];               /* 0x14 */
} CodeEntry;



extern CodeLine *D_0070E2A4[];
extern u8 D_0023A860[2];
extern u8 D_0023A864[2];

/* Gives the text code (Shift-JIS, the Japanese text code the screen uses) of a digit or letter for the code entry
   screen: the code of the first sign of its range plus step. CodeEntry_WriteCellsWithLetters uses it with full-width 0
   (0x824F, for 0 to 9) and full-width A (0x8260, for 10 up, the letters).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
static inline u16 DigitCode(const u8 *pair, u8 step) {
    u16 hi = pair[0] << 8;
    u16 code = hi | pair[1];

    return code + step;
}

/* match: (kept this way to rebuild the original exactly) CodeEntry_WriteCellsWithLetters is built to be small, as the
   original was: optimisation level 4 and "for size". */
#pragma push
#pragma optimization_level 4
#pragma optimize_for_size on

/* Fills the four boxes of the code a player types at a lock (the four-digit or four-sign code entry) with their signs:
   digits 0 to 9 as full-width digits, 10 up as letters from A (DigitCode). The box the cursor is on is drawn in colour
   0x31, the others in 0x37 (which colours these are is not known yet). The code entry screens call it every frame
   (tick_four_alphanumeric_code_menu, tick_four_decimal_digit_code_menu and CodeInput_EditDigits).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void CodeEntry_WriteCellsWithLetters(CodeEntry *e) {
    s32 i;
    CodeLine *line = D_0070E2A4[0];

    for (i = 0; i < 4; i++) {
        s16 d;
        u16 code;

        line->cell[i].style = i == e->cursor ? 0x31 : 0x37;
        d = e->digit[i];
        code = d < 10 ? DigitCode(D_0023A860, d) : DigitCode(D_0023A864, d - 10);
        line->cell[i].hi = (u16)code >> 8;
        line->cell[i].lo = (u16)code;
    }
}
#pragma pop
#include "room.h"
#include "job.h"
#include "message.h"
#include "alpha_hunter_actions.h"
#include "crow_actions.h"
#include "actor_step.h"
#include "game_flow_flags_and_messages_decls.h"
#include "tentacle_tip.h"
#include "zone_and_code_entry_jobs_f1_decls.h"

s32 Char_IsOutOfGame(DrawObjFull *p, s32 a);
/* Below Freezing Point (job 19 of its list, D_006D65A0): picks which player an event happens to and sets its flags,
   then ends the same frame. When the script's first number (args[0]) is 0x18, player 0 gets it 3 times in 4: event flag
   args[3], player flags args[4] and 0x85, and a flag (args[2]) in flag bank 3; else nobody does. Otherwise the first of
   players 1 and 2 who is still in the game, not dying (status 8), and in one of five rooms (0x17, 0x18, 0x1B, 0x1C and
   0x1E; D_0023A880) gets it: event flag args[3] marked as theirs, player flag args[4] for them and player flag 0x85
   plus their number. Then, when someone got it and another player still in the game is in room 0x14 (room 20), it sets
   player flags 0x8B and 0x88 plus that other player's character (and 0x54 when the event is not player 0's) and takes
   back the owner's flag args[4]. What the event is lies in the scenario's script. It ends at once when event flag 0x4F
   is set (bit 0x8000 of word 2 of the event flags).
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Job_GiveEventToPlayer(Job *j) {
    s32 who = 0;
    s32 i;
    s32 k;
    u32 bit;
    DrawObjFull *p;

    if (gWorldState.flagBanks[6][2] & 0x8000) {
        Job_Clear(j);
        return;
    }
    if (j->args[0] == 0x18) {
        if (random_number(1) & 3) {
            EvFlag_PutAsOurs(j->args[3], 1);
            PlayerFlag_Put(j->args[4], 1, 0);
            PlayerFlag_Put(0x85, 1, 0);
            bit = j->args[2];
            who = 1;
            gWorldState.flagBanks[3][bit >> 5] |= 1 << (bit & 0x1F);
        }
    } else {
        for (i = 1; i < 3; i++) {
            p = &gPlayers[i];
            if ((u8)Char_IsOutOfGame(p, 0) || (p->status & 8)) {
                continue;
            }
            for (k = 0; k < 5; k++) {
                if (D_0023A880[k] == gPlayers[i].room) {
                    EvFlag_PutAsOurs(j->args[3], 1);
                    gWorldState.flagOwner[j->args[3]] = i + 1;
                    PlayerFlag_Put(j->args[4], 1, i);
                    PlayerFlag_Put(i + 0x85, 1, 0);
                    who = i + 1;
                    k = 100;
                    i = 100;
                }
            }
        }
    }
    if (who != 0) {
        for (i = 0; i < 3; i++) {
            p = &gPlayers[i];
            if (!(u8)Char_IsOutOfGame(p, 0) && p->room == 0x14 && i != who - 1) {
                if (who != 1) {
                    PlayerFlag_Put(0x54, 1, 0);
                }
                PlayerFlag_Put(0x8B, 1, 0);
                PlayerFlag_Put(D_00477969[i * CHARACTER_SIZE] + 0x88, 1, 0);
                PlayerFlag_Put(j->args[4], 0, who - 1);
                break;
            }
        }
    }
    Job_Clear(j);
}
