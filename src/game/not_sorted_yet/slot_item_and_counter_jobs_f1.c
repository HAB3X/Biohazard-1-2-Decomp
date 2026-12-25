/* FILE 1 ONLY | game > not sorted yet > slot_item_and_counter_jobs_f1.c */
/* File 1's Decisions, Decisions room jobs (scenario 41; its list of jobs is D_00708230): two room models slid in moves,
   flags set by how much daylight our player carries and who is still here, a room counter watched for set marks, and a
   list of effects started with a sound. A job is a small program a room's script starts; it runs every frame (30 a
   second) until it ends, and the script hands it a few numbers (args[0], args[1] ...).
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "world_state.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "item.h"
#include "effect.h"
#include "sprite2d.h"
#include "job.h"
#include "vu0.h"
#include "model.h"
#include "actor_step.h"
#include "crow_actions.h"
#include "effect_parts.h"
#include "gamedecl.h"
#include "actor_motion_step.h"
#include "engine_maths_decls.h"
#include "engine_sound_decls.h"
#include "game_items_inventory_decls.h"
#include "game_not_sorted_yet_types.h"
#include "batch_gameplay_step.h"
#include "prompt_wait_step.h"
#include "alpha_hunter_actions.h"
#include "game_player_decls.h"
#include "char_motion_and_held_item_f1_decls.h"

void Effect_SpawnTurned5CAndBurst(Vec3 *pos, s32 yaw);
/* A Task_SlideModelSlotKeyframes task as the job that starts it sees it. */
typedef struct {
    u8 pad0[6];
    u8 slot;            /* 0x06: the model slot it moves */
    u8 pad7;
    u8 step;            /* 0x08: 0x63 stops it */
    u8 pad9[0x12 - 9];
    s16 delay;          /* 0x12: frames between its two moves */
} SlideChild;
/* The job's arguments and state at 0x60. */
typedef struct {
    s32 pad0;
    s32 flag;           /* 0x04: the player flag raised while it runs */
    s32 slots;          /* 0x08: the resource id of the first model slot */
    s32 mask;           /* 0x0C: the upper scene render mask bit */
    u32 stop;           /* 0x10: the event flag that stops it */
    SlideChild *children[2]; /* 0x14 */
    u8 started;         /* 0x1C: how many children it started */
    u8 done;            /* 0x1D: how many moves have finished (the children count them) */
} SlideJobArgs;
void Render_SetUpperMaskBit(s32 i);
void Render_ClearUpperMaskBit(s32 i);
/* The job's view used by Job_WatchRoomCounterAlarm: args[0] the event flag it raises, args[3] and args[4] the room
   counter it
   watches, the counter's last value at 0x1A. */
typedef struct {
    u8 pad0[4];
    s8 step;
    u8 pad5[0x1A - 5];
    s16 last;
} CounterJob;
typedef struct {
    s32 flag;
    s32 seen;
    s32 pad8;
    s32 row;
    s32 col;
    u8 pad14[0x29 - 0x14];
    u8 done;
} CounterArgs;
extern s16 gRoomCounters[0x80][0x18];
extern u32 gCharacterCount;
#define PLAYERS ((DrawObjFull *)gPlayers)
extern s8 D_00477968[][0x10E0]; /* gPlayers[0].character */

/* Decisions, Decisions (job 0 of its lists D_00708230 and D_00708290): slides two room models the script names (the
   first is model args[2]; the second the one after it), each in moves by a list of positions over time
   (Task_SlideModelSlotKeyframes, one small task per model); which models depend on the room. Each task waits 4 seconds
   (120 frames at 30 a second) between its moves. While the job runs, player flag args[1] is set. After the first moves
   it sets a mark the drawing code reads (render mask bit args[3]: which part of the room it shows or hides is not known
   yet) and after the second clears it; after the third it waits, then clears the player flag and ends. The script's
   event flag args[4] stops the models where they are and ends the job early.
   @bug: the wait is 600 or 1200 frames, but it is kept in one byte, so it is really 88 frames (about 3 seconds) in
   normal play and 176 at 60 a second.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Job_SlideModelSlotPair(Job *j) {
    s16 i;
    s16 delay;
    SlideChild *c;
    SlideJobArgs *a;

    a = (SlideJobArgs *)j->args;
    switch (j->step) {
    case 0:
        j->step = 1;
        a->started = 0;
        a->done = 0;
        delay = gOptionsHalfRate[0] != 0 ? 120 : 240;
        for (i = 0; i < 2; i++) {
            if ((c = create_callback_task(j, Task_SlideModelSlotKeyframes)) != NULL) {
                c->slot = resolve_resource_byte_id_table32(a->slots + i);
                c->delay = delay;
                a->children[i] = c;
                a->started++;
            } else {
                a->children[i] = NULL;
            }
        }
        PlayerFlag_Put(a->flag, 1, j->player);
        /* The job's leaving step: if the room is left now, step 6 runs (it lets the mark and the flag go). */
        j->unk3 = 6;
        return;
    case 1:
        if (a->done == a->started) {
            j->step = 2;
            Render_SetUpperMaskBit(a->mask);
            for (i = 0; i < 2; i++) {
                if (a->children[i] == NULL) {
                    a->done++;
                }
            }
        }
        break;
    case 2:
        if (a->done == a->started * 2) {
            j->step = 3;
            Render_ClearUpperMaskBit(a->mask);
            for (i = 0; i < 2; i++) {
                if (a->children[i] == NULL) {
                    a->done++;
                }
            }
        }
        break;
    case 3:
        if (a->done >= a->started * 3) {
            j->step = 4;
            j->unk7[2] = gOptionsHalfRate[0] != 0 ? 600 : 1200;
        }
        break;
    case 4:
        if (*(s8 *)&j->unk7[2] == 0) {
            j->step = 5;
        }
        (*(s8 *)&j->unk7[2])--;
        break;
    case 5:
        PlayerFlag_Put(a->flag, 0, j->player);
        Job_Clear(j);
        return;
    case 6:
        Render_ClearUpperMaskBit(a->mask);
        PlayerFlag_Put(a->flag, 0, j->player);
        Job_Clear(j);
        return;
    }
    if (gWorldState.flags[a->stop >> 5] & (1 << (a->stop & 0x1F))) {
        Render_ClearUpperMaskBit(a->mask);
        PlayerFlag_Put(a->flag, 0, j->player);
        for (i = 0; i < 2; i++) {
            if (a->children[i] != NULL) {
                a->children[i]->step = 0x63;
                a->children[i] = NULL;
            }
        }
        Job_Clear(j);
    }
}

/* Decisions, Decisions (job 16 of its list, D_00708230): sets player flags by how much daylight (item 0x138,
   ITEM_DAYLIGHT) our player carries and whether their character's partner is still here, then sets event flag 0x9E and
   ends the same frame. The room's script then reads these flags.

   When our character has mark 0x1000 (Player_ActiveWithFlag1000): flag 0x40 for no daylight, 0x41 for any. Otherwise:
   0x40 for one, 0x41 for two or more; with none, it looks at our character's pair (Kevin and Jim, Mark and David,
   Alyssa and Yoko, George and Cindy) and sets 0x45, 0x44, 0x46 or 0x43 when both of the pair are in the game and up
   (not dying, dead or down: status bits 0x5E0), or 0x42 when not.
   Name: worked out from what it does.
   match: (kept this way to rebuild the original exactly) the original reads our character through its own name for
   gPlayers[0].character.

   Games: File 1 only.
   Versions: Japanese. */
void Job_PutFlagsByItemCountAndPair(Job *j) {
    s32 here[8];
    s8 n;
    s16 i;
    s8 who;

    for (i = 0; i < 8; i++) {
        here[i] = 0;
    }
    n = Char_CountItem(&PLAYERS[gGamePlayerNo[0]], 0x138);
    if (Player_ActiveWithFlag1000() == 1) {
        if (n == 0) {
            PlayerFlag_Put(0x40, 1, j->player);
        } else {
            PlayerFlag_Put(0x41, 1, j->player);
        }
    } else {
        if (n == 1) {
            PlayerFlag_Put(0x40, 1, j->player);
        }
        if (n >= 2) {
            PlayerFlag_Put(0x41, 1, j->player);
        }
        if (n == 0) {
            for (i = 0; i < gCharacterCount; i++) {
                if ((PLAYERS[i].status & 0x5E0) || PLAYERS[i].active == 0) {
                    here[PLAYERS[i].character] = 0;
                } else {
                    here[PLAYERS[i].character] = 1;
                }
            }
            /* Written this way so it rebuilds the original exactly; the game plays the same. match: the original
               reads the character through its own symbol at gPlayers[0].character. */
            if (is_session_offline() == 1) {
                who = D_00477968[0][0];
            } else {
                who = D_00477968[gGamePlayerNo[0]][0];
            }
            switch (who) {
            case 0:
            case 2:
                if (here[0] && here[2]) {
                    PlayerFlag_Put(0x45, 1, j->player);
                } else {
                    PlayerFlag_Put(0x42, 1, j->player);
                }
                break;
            case 1:
            case 4:
                if (here[1] && here[4]) {
                    PlayerFlag_Put(0x44, 1, j->player);
                } else {
                    PlayerFlag_Put(0x42, 1, j->player);
                }
                break;
            case 5:
            case 6:
                if (here[5] && here[6]) {
                    PlayerFlag_Put(0x46, 1, j->player);
                } else {
                    PlayerFlag_Put(0x42, 1, j->player);
                }
                break;
            case 3:
            case 7:
                if (here[3] && here[7]) {
                    PlayerFlag_Put(0x43, 1, j->player);
                } else {
                    PlayerFlag_Put(0x42, 1, j->player);
                }
                break;
            }
        }
    }
    EvFlag_PutAsOurs(0x9E, 1);
    Job_Clear(j);
}

/* Decisions, Decisions (job 17 of its list, D_00708230): watches one of the room's counters (gRoomCounters, row args[3]
   and column args[4]; what it counts is set by the room's script). Each time it changes, sound 0xCB plays. The first
   time it drops to 160 (0xA0) or below it sets event flag 0xA0, to 80 (0x50) or below 0xA1, and at 0 0xA2, each with
   sound 0xCC; at 0 the job ends. Both sounds are in sound table 2. It also keeps the counter's first value (seen) but
   never uses it.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Job_WatchRoomCounterAlarm(CounterJob *j) {
    CounterArgs *a = (CounterArgs *)((u8 *)j + 0x60);
    s16 v;

    switch (j->step) {
    case 0:
        j->step++;
        a->done = 0;
        a->seen = gRoomCounters[a->row][a->col];
        j->last = gRoomCounters[a->row][a->col];
        break;
    case 1:
        v = gRoomCounters[a->row][a->col];
        if (j->last != v) {
            request_bank2_sound_remapped(NULL, 0xCB);
        }
        if (v <= 0) {
            j->step++;
            a->flag = 0xA2;
            EvFlag_PutAsOurs(a->flag, 1);
            request_bank2_sound_remapped(NULL, 0xCC);
            break;
        }
        if (v <= 0x50) {
            if (!(gWorldState.flagBanks[6][0xA1 >> 5] & (1 << (0xA1 & 0x1F)))) {
                a->flag = 0xA1;
                EvFlag_PutAsOurs(a->flag, 1);
                request_bank2_sound_remapped(NULL, 0xCC);
            }
        } else if (v <= 0xA0) {
            if (!(gWorldState.flagBanks[6][0xA0 >> 5] & (1 << (0xA0 & 0x1F)))) {
                a->flag = 0xA0;
                EvFlag_PutAsOurs(a->flag, 1);
                request_bank2_sound_remapped(NULL, 0xCC);
            }
        }
        j->last = gRoomCounters[a->row][a->col];
        break;
    case 2:
        Job_Clear((Job *)j);
        break;
    }
}

/* Decisions, Decisions (job 18 of its list, D_00708230): starts an effect at a set spot (D_00708420) for each of the
   script's five numbers that is not 0 (each counts from 1). Each is effect 0x5C with a burst
   (Effect_SpawnTurned5CAndBurst); what it looks like is not known yet. It then plays sound 165 (0xA5) of sound table 2
   and ends the same frame.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Job_SpawnEffectListThenSound(Job *j) {
    s32 i;

    for (i = 0; i < 5; i++) {
        s32 n = j->args[i];

        if (n != 0) {
            n--;
            Effect_SpawnTurned5CAndBurst(&D_00708420[n], D_0023B378[n]);
        }
    }
    request_bank2_sound_remapped(NULL, 0xA5);
    Job_Clear(j);
}
