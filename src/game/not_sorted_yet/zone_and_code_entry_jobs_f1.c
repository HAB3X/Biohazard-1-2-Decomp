/* FILE 1 ONLY | game > not sorted yet > zone_and_code_entry_jobs_f1.c */
/* GAME.BIN (File 1): a job that runs a zone for our player, the code entry's cell writer (its menus are in
   code_entry_menus_f1.c), what touching a door or pick-up does, and a job that gives a player an event. */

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

/* Hands the kind-1 zone with id 0 to this machine's player (stores the player in it), runs the zone's function and
   ends the job.
   File 1 only. */
void Job_RunKind1ZoneForLocalPlayer(void *job) {
    PlayerBytes v = D_0023A878;
    u8 *proxy;

    proxy = Zone_FindKind1ById(0);
    *(s32 *)(proxy + 0x48) = v.b[*(u8 *)0x48BF7D];
    *(u8 **)(proxy + 0x34) = (u8 *)gPlayers + *(u8 *)0x48BF7D * 0x10E0;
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

/* The two-byte character code step places after the pair's first one.
   File 1 only. */
static inline u16 DigitCode(const u8 *pair, u8 step) {
    u16 hi = pair[0] << 8;
    u16 code = hi | pair[1];

    return code + step;
}

/* Written this way so it rebuilds the original exactly; the game plays the same. match: built as -O4,s */
#pragma push
#pragma optimization_level 4
#pragma optimize_for_size on

/* Fills the four cells of the code line: the selected one in the highlight style, each with the glyph code of its
   digit (digits from 10 up use the second table).
   File 1 only. */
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
/* A job that decides which player an event belongs to and sets the event and player flags for that player; then, if
   another player is still in the game in room 20, it sets that player's flags. With first argument 0x18 player 0
   gets the event 3 times in 4 and nobody otherwise; with others the first of players 1 and 2 who is in the game and
   in one of five rooms gets it. Ends at once when event flag 47 is set.
   File 1 only. */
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
                PlayerFlag_Put(D_00477969[i * 0x10E0] + 0x88, 1, 0);
                PlayerFlag_Put(j->args[4], 0, who - 1);
                break;
            }
        }
    }
    Job_Clear(j);
}
