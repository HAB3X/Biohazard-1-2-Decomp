// cc: mwcps2-3.0b38-030307 -O4 -str readonly
/* FILE 2 ONLY | game > not sorted yet > room_puzzle_jobs_f2.c */
/* File 2's room puzzle job for Wild Things (job 11 of its list, D_0074DE40): a counter that shows how many more times
   the players must use the room's item (PlayerSet_SumCounters adds them up), in two rounds. A job is a small program a
   room's script starts; it runs every frame (30 a second) until it ends. The room models it shows and hides are
   numbered as the room lists them: 6 to 15 are the ten digits, 0x10 to 0x18 the lamps.
   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "enums/difficulty.h"
#include "game.h"
#include "room_puzzle_jobs_f2.h"
#include "world_state.h"

/* Hides a room model, given by its number in the room.
   File 2 only. */
#define HIDE_MODEL(n)                                                                               \
    w->slot = (u8)resolve_resource_byte_id_table32(n);                                              \
    models->flags[w->slot] |= 0x80

/* Shows a room model, given by its number in the room.
   File 2 only. */
#define SHOW_MODEL(n)                                                                               \
    w->slot = (u8)resolve_resource_byte_id_table32(n);                                              \
    models->flags[w->slot] &= 0x7F

/* Shows one of the ten digit models (6 to 15) and hides the others.
   File 2 only. */
#define SHOW_DIGIT(digit)                                                                           \
    for (k = 0; k < 10; k++) {                                                                      \
        if (digit == k) {                                                                           \
            SHOW_MODEL(k + 6);                                                                      \
        } else {                                                                                    \
            HIDE_MODEL(k + 6);                                                                      \
        }                                                                                           \
    }

/* Counts what the players have done. In the second round (event flag 0x2D) the difficulty sets how many are wanted, and
   the first round's count is taken off.
   File 2 only. */
#define COUNT_LEFT()                                                                                \
    done = (s16)PlayerSet_SumCounters();                                                          \
    if (gEventFlags.w[1] & 0x2000) {                                                             \
        if (gGame.difficulty == DIFFICULTY_EASY) {                                                                \
            w->wanted = 4;                                                                          \
            done = (s16)((s16)done - 2);                                                            \
        }                                                                                           \
        if (gGame.difficulty == DIFFICULTY_NORMAL) {                                                                \
            w->wanted = 5;                                                                          \
            done = (s16)((s16)done - 2);                                                            \
        }                                                                                           \
        if (gGame.difficulty == DIFFICULTY_HARD) {                                                                \
            w->wanted = 6;                                                                          \
            done = (s16)((s16)done - 3);                                                            \
        }                                                                                           \
        if (gGame.difficulty == DIFFICULTY_VERY_HARD) {                                                                \
            w->wanted = 9;                                                                          \
            done = (s16)((s16)done - 3);                                                            \
        }                                                                                           \
    }

/* Shows the lamps of the first round (two, 0x10 to 0x15) and of the second (one, 0x16 to 0x18), each lit or not by its
   event flag; none before its round is done.
   File 2 only. */
#define SHOW_LAMPS()                                                                                \
    if (gEventFlags.w[1] & 0x2000) {                                                             \
        if (gEventFlags.w[1] & 0x8000) {                                                         \
            SHOW_MODEL(0x10);                                                                       \
            HIDE_MODEL(0x11);                                                                       \
            SHOW_MODEL(0x12);                                                                       \
        } else {                                                                                    \
            SHOW_MODEL(0x10);                                                                       \
            SHOW_MODEL(0x11);                                                                       \
            HIDE_MODEL(0x12);                                                                       \
        }                                                                                           \
        if (gEventFlags.w[1] & 0x10000) {                                                        \
            SHOW_MODEL(0x13);                                                                       \
            HIDE_MODEL(0x14);                                                                       \
            SHOW_MODEL(0x15);                                                                       \
        } else {                                                                                    \
            SHOW_MODEL(0x13);                                                                       \
            SHOW_MODEL(0x14);                                                                       \
            HIDE_MODEL(0x15);                                                                       \
        }                                                                                           \
    } else {                                                                                        \
        HIDE_MODEL(0x10);                                                                           \
        HIDE_MODEL(0x11);                                                                           \
        HIDE_MODEL(0x12);                                                                           \
        HIDE_MODEL(0x13);                                                                           \
        HIDE_MODEL(0x14);                                                                           \
        HIDE_MODEL(0x15);                                                                           \
    }                                                                                               \
    if (gEventFlags.w[1] & 0x4000) {                                                             \
        if (gEventFlags.w[1] & 0x20000) {                                                        \
            SHOW_MODEL(0x16);                                                                       \
            HIDE_MODEL(0x17);                                                                       \
            SHOW_MODEL(0x18);                                                                       \
        } else {                                                                                    \
            SHOW_MODEL(0x16);                                                                       \
            SHOW_MODEL(0x17);                                                                       \
            HIDE_MODEL(0x18);                                                                       \
        }                                                                                           \
    } else {                                                                                        \
        HIDE_MODEL(0x16);                                                                           \
        HIDE_MODEL(0x17);                                                                           \
        HIDE_MODEL(0x18);                                                                           \
    }

/* This machine's player.
   File 2 only. */
#define OUR_PLAYER ((DrawObjFull *)((u8 *)gPlayers + gGamePlayerNo[0] * 0x1100))

/* This machine's player looks on (reaction 5), and room camera n is forced on if the puzzle has one.
   File 2 only. */
#define WATCH(n)                                                                                    \
    Actor_QueueReaction(OUR_PLAYER, 5);                                                             \
    gPlayers[gGamePlayerNo[0]].reactionPending = 2;                                                 \
    if (j->w.camera != 0xFF) {                                                                      \
        j->w.camera = n;                                                                            \
        Camera_ForceRoomCamera(j->w.camera, 0xFFFF);                                                \
    }

/* Ends the forced room camera if it is still the puzzle's.
   File 2 only. */
#define STOP_WATCHING()                                                                             \
    if (gRoomCamerasCurrent[0] == j->w.camera) {                                                    \
        gForcedCameraTime[0] = 0;                                                                   \
        gRoomCameraUse[gRoomCamerasCurrent[0]].used = 0;                                            \
    }

/* Wild Things (job 11 of its list, D_0074DE40): the counting puzzle. A digit in the room shows how many more item uses
   are wanted; when none are left a sound plays (0x22), the round's event flag is set (0x2D for the first round, 0x2E
   for the second), and its lamps light while a room camera shows them. The number wanted depends on the difficulty: 2
   (easy and normal) or 3 (hard and very hard) in the first round; 4, 5, 6 or 9 counted from the start in the second,
   less what the first round took. Two switches in the room light the first round's lamps while a player holds them
   (player flags 0x24 and 0x25 of any of the first three players, set by the room's script): each sets its event flag
   (0x2F, 0x30) while held, with sound 0x23, and clears it when let go. Step map: 0 work out how many are wanted, show
   the digit, hide the lamps. 1 every frame: watch the switches, show the lamps and the digit; player flag 0x22 (a look
   at the digit, set by the script) goes to 2 with sound 0x21; player flag 0x23 goes to 6 with message 0x18; none left
   goes to 3 (round one) or 4 (round two). 2 after 60 frames (2 seconds): check again, or go back to 1. 3 and 4 after 20
   frames (two thirds of a second): light the round's lamps, then 5. 5, 6 and 7 after 40 or 60 frames (1.3 or 2
   seconds): back to 1, giving our player and the camera back unless player flag 0x6A is set, in which case camera 9
   takes over. 8 ends the job. While the camera watches, our player stands still (reaction 5).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Job_RunCountdownPuzzle(CountJob *j) {
    CountModels *models = &D_00470090;
    CountWork *w = &j->w;
    u16 k;
    s32 done;
    s16 left;

    j->stepBefore = j->step;
    switch (j->step) {
    case 0:
        j->step++;
        if (gGame.difficulty == DIFFICULTY_EASY) {
            w->wanted = 2;
        }
        if (gGame.difficulty == DIFFICULTY_NORMAL) {
            w->wanted = 2;
        }
        if (gGame.difficulty == DIFFICULTY_HARD) {
            w->wanted = 3;
        }
        if (gGame.difficulty == DIFFICULTY_VERY_HARD) {
            w->wanted = 3;
        }
        done = (s16)PlayerSet_SumCounters();
        left = w->wanted - (s16)done;
        SHOW_DIGIT(left);
        HIDE_MODEL(0x10);
        HIDE_MODEL(0x11);
        HIDE_MODEL(0x12);
        HIDE_MODEL(0x13);
        HIDE_MODEL(0x14);
        HIDE_MODEL(0x15);
        HIDE_MODEL(0x16);
        HIDE_MODEL(0x17);
        HIDE_MODEL(0x18);
        break;
    case 1:
        /* Step 1: watch the digit's two looks, the two switches, the lamps and the count. */
        if (gWorldState.flags[1] & 4) {
            j->step = 2;
            w->wait = 60;
            PlayerFlag_Put(0x22, 0, j->player);
            request_bank2_sound_remapped(0, 0x21);
            WATCH(4);
        }
        if (gWorldState.flags[1] & 8) {
            j->step = 6;
            w->wait = 60;
            PlayerFlag_Put(0x23, 0, j->player);
            WATCH(4);
            Prompt_ShowMessage(0x18, 60);
        }
        if ((gWorldState.flags[1] & 0x10) || (gWorldState.flags[0x11] & 0x10) || (gWorldState.flags[0x21] & 0x10)) {
            if (!(gEventFlags.w[1] & 0x8000) && w->firstHeld == 0) {
                w->firstHeld = 1;
                EvFlag_PutAsOurs(0x2F, 1);
                if (!(gEventFlags.w[3] & 0x1000000)) {
                    request_bank2_sound_remapped(0, 0x23);
                }
                if (!(gEventFlags.w[3] & 0x1000000) && (gWorldState.flags[2] & 0x40000000)) {
                    EvFlag_PutAsOurs(0x78, 1);
                }
            }
        } else if (w->firstHeld == 1) {
            w->firstHeld = 0;
            EvFlag_PutAsOurs(0x2F, 0);
        }
        if ((gWorldState.flags[1] & 0x20) || (gWorldState.flags[0x11] & 0x20) || (gWorldState.flags[0x21] & 0x20)) {
            if (!(gEventFlags.w[1] & 0x10000) && w->secondHeld == 0) {
                w->secondHeld = 1;
                EvFlag_PutAsOurs(0x30, 1);
                request_bank2_sound_remapped(0, 0x23);
            }
        } else if (w->secondHeld == 1) {
            w->secondHeld = 0;
            EvFlag_PutAsOurs(0x30, 0);
        }
        SHOW_LAMPS();
        COUNT_LEFT();
        left = w->wanted - (s16)done;
        if (left <= 0) {
            left = 0;
        }
        SHOW_DIGIT(left);
        COUNT_LEFT();
        left = w->wanted - (s16)done;
        if (left <= 0) {
            if (gEventFlags.w[1] & 0x2000) {
                if (!(gEventFlags.w[1] & 0x4000)) {
                    j->step = 4;
                    w->wait = 20;
                    EvFlag_PutAsOurs(0x2E, 1);
                    PlayerFlag_Put(0x2E, 1, j->player);
                    request_bank2_sound_remapped(0, 0x22);
                    WATCH(5);
                }
            } else {
                j->step = 3;
                w->wait = 20;
                if (!(gEventFlags.w[1] & 0x2000)) {
                    EvFlag_PutAsOurs(0x2D, 1);
                    PlayerFlag_Put(0x2D, 1, j->player);
                    request_bank2_sound_remapped(0, 0x22);
                }
                WATCH(7);
            }
        }
        break;
    case 2:
        /* Step 2: after 2 seconds, a round may be done; else back to step 1. */
        if (--w->wait == 0) {
            COUNT_LEFT();
            left = w->wanted - (s16)done;
            if (left <= 0) {
                if (gEventFlags.w[1] & 0x2000) {
                    j->step = 4;
                    w->wait = 20;
                    if (!(gEventFlags.w[1] & 0x4000)) {
                        EvFlag_PutAsOurs(0x2E, 1);
                        PlayerFlag_Put(0x2E, 1, j->player);
                        request_bank2_sound_remapped(0, 0x22);
                    }
                    WATCH(5);
                } else {
                    j->step = 3;
                    w->wait = 20;
                    if (!(gEventFlags.w[1] & 0x2000)) {
                        EvFlag_PutAsOurs(0x2D, 1);
                        PlayerFlag_Put(0x2D, 1, j->player);
                        request_bank2_sound_remapped(0, 0x22);
                    }
                    WATCH(7);
                }
            } else {
                j->step = 1;
                STOP_WATCHING();
                if (!(gWorldState.flags[3] & 0x400)) {
                    Actor_QueueReaction(OUR_PLAYER, 0);
                }
            }
        }
        break;
    case 3:
        /* Steps 3 and 4: the round is done; after two thirds of a second light its lamps. */
        SHOW_DIGIT(0);
        if (--w->wait == 0) {
            j->step = 5;
            w->wait = 40;
            SHOW_MODEL(0x10);
            SHOW_MODEL(0x11);
            HIDE_MODEL(0x12);
            SHOW_MODEL(0x13);
            SHOW_MODEL(0x14);
            HIDE_MODEL(0x15);
        }
        break;
    case 4:
        SHOW_DIGIT(0);
        if (--w->wait == 0) {
            j->step = 5;
            w->wait = 40;
            SHOW_MODEL(0x16);
            SHOW_MODEL(0x17);
            HIDE_MODEL(0x18);
        }
        break;
    case 5:
        /* Steps 5 to 7: after a wait, back to step 1. */
        SHOW_LAMPS();
        if (--w->wait == 0) {
            j->step = 1;
            if (!(gWorldState.flags[3] & 0x400)) {
                STOP_WATCHING();
                Actor_QueueReaction(OUR_PLAYER, 0);
            } else {
                Camera_ForceRoomCamera(9, 0xFFFF);
            }
        }
        break;
    case 6:
        SHOW_LAMPS();
    case 7:
        if (--w->wait == 0) {
            j->step = 1;
            if (!(gWorldState.flags[3] & 0x400)) {
                STOP_WATCHING();
                Actor_QueueReaction(OUR_PLAYER, 0);
            } else {
                Camera_ForceRoomCamera(9, 0xFFFF);
            }
        }
        break;
    case 8:
        Job_Clear(j);
        break;
    }
}
