/* FILE 1 ONLY | game > player > recovery_prompt_f1.c */
/* Four room jobs of File 1: a new game's random flags, the first visit of a room pair (where a Leechman comes and
   goes), the script's offer to cure this player's poison, and a menu where the player enters a code.

   Games: File 1 only.
   Versions: Japanese. */

#include "actor_motion_step.h"
#include "batch_gameplay_step.h"
#include "game_setup.h"
#include "prompt_wait_step.h"
#include "actor_step.h"
#include "crow_actions.h"
#include "gamedecl.h"
#include "game_player_f1_decls.h"
#include "recovery_prompt_f1_decls.h"
#include "world_state.h"

/* Says whether flag number `n` is on in the row of flags `flags` (32 flags to a word; not 0 when it is on).
   Name: zm2283145's, a guess from what it does.
   Games: File 1 only.
   Versions: Japanese. */
static inline u32 FlagCode_TestBit(u32 *flags, u32 n) {
    return (1 << (n & 0x1F)) & flags[n >> 5];
}

/* As FlagCode_TestBit, with the word read first: the original has both orders, and each caller needs its own.
   Name: zm2283145's, a guess from what it does.
   Games: File 1 only.
   Versions: Japanese. */
static inline u32 FlagCode_Test(u32 *flags, u32 n) {
    u32 w = flags[n >> 5];
    return w & (1 << (n & 0x1F));
}

/* The room pair table (see Room_StartPairCurveOnce); the fourth byte says how a new game seeds the pair's flag:
   0 not at all, 1 as a player flag, 2 in player flag blocks 6 and 7, 3 rolled to 0 or 1 first. */

/* Rolls a new game's random flags, so each play differs: player flags args[1] and args[2] are each set at random
   (one chance in two), then one of flags 0x40 to 0x42 (or none). Each of the 34 room pairs then seeds its flag (0x60
   plus its number) as its table byte says (see the table above). Last it sets mark 0x4000 in the third word of flag
   bank 3 (one of the game's banks of on/off story flags; another scenario's start job sets mark 0x1000000 there the
   same way), and offline the same mark in two more flag words (D_0048AD18, D_0048AD58; what reads them is not known
   yet).
   What the player sees: nothing at once; the flags decide which of a scenario's random events this play gets (which
   ones each flag picks is in the room scripts).
   Runs once, as step 0 of a room job (File 1's job table D_006D52D0); which scenario starts it is not shown here.
   In: j, the job. Out: nothing.
   Name: worked out from what it does.
   Code note: match: (kept this way to rebuild the original exactly) the loop jumps to its test first ("goto"), the
   shape the original has.

   Games: File 1 only.
   Versions: Japanese. */
void Job_RollRoomPairFlags(Job *j) {
    s32 k;
    u32 i;

    i = (u16)((random_number(0) & 6) >> 1);
    if (i & 1) {
        PlayerFlag_Put(j->args[1], 1, j->player);
    }
    if (i & 2) {
        PlayerFlag_Put(j->args[2], 1, j->player);
    }
    k = (random_number(2) & 3) - 1;
    if (k >= 0) {
        PlayerFlag_Put(k + 0x40, 1, j->player);
    }
    i = 0;
    goto test;
loop: {
        s8 *m = &D_006D5240[i].mode;
        if (*m == 3) {
            *m = random_number(1) & 1;
        }
        switch (*m) {
        case 1:
            PlayerFlag_Put(i + 0x60, 1, j->player);
            break;
        case 2:
            gWorldState.flagBanks[6][((s32)i + 0x60) / 32] |= 1 << ((s32)(i + 0x60) % 32);
            gWorldState.flagBanks[7][((s32)i + 0x60) / 32] |= 1 << ((s32)(i + 0x60) % 32);
            break;
        case 0:
            break;
        }
    }
    i++;
test:
    if (i < 0x22) goto loop;
    gWorldState.flagBanks[3][2] |= 0x4000;
    if (is_session_offline() == 1) {
        D_0048AD18[0] |= 0x4000;
        D_0048AD58[0] |= 0x4000;
    }
    Job_Clear(j);
}

void bind_model_slot_to_pose(s32 slot, void *pose);
void CurveTask_StepSlotMatrix(void *t);

/* The first time room pair (room, other) is used in the current room: raises the pair's event flag (0x60 plus its
   number in D_006D5240), starts its model's curve task (curve 0 or 1, by flag 0x60 plus the number in bank 0) and
   plays sound 0x29 plus that kind. Answers the kind, or 2 when it was used before or the room is not ours. When the
   pair is not in the table the kind is never set and the original answers whatever value was left over there.
   Runs when a Leechman comes out of, goes into or leaves by a place (Leechman_EmergeAtSpawnPoint,
   Leechman_EnterAtPlace, Leechman_LeaveRoomStep); you see that place's model move. In: room, other. Out: as above.
   Name: worked out from what it does.
   The curve task is a small job the game runs each frame (CurveTask_StepSlotMatrix) that moves the place's model
   along a curve.
   @bug: when no task can be made the sound call still reads the task's place, from a task that is not there (address
   0), and plays from a wrong spot.
   Code note: match: (kept this way to rebuild the original exactly) the flag word is read into a variable first.

   Games: File 1 only.
   Versions: Japanese. */
s8 Room_StartPairCurveOnce(s8 room, s8 other) {
    s8 kind;
    u32 i;
    s8 model = -1;
    u8 *task;
    u32 bit;
    u32 w;
    RoomPairSeed *p = D_006D5240;

    /* Find the pair in the table. */
    for (i = 0; i < 34; p++, i++) {
        if (room == p->room && other == p->other) {
            model = p->model;
            kind = (gWorldState.flagBanks[0][(s32)(i + 0x60) >> 5] & (1 << ((i + 0x60) & 0x1F))) != 0;
            break;
        }
    }
    /* Not used before (bank 7) and in our room: mark it used, start the model's curve and the sound. */
    if (model != -1) {
    bit = 1 << ((i + 0x60) & 0x1F);
    w = gWorldState.flagBanks[7][(s32)(i + 0x60) >> 5];
    if (!(w & bit) && room == gOptions.room) {
        EvFlag_PutAsOurs(i + 0x60, 1);
        gWorldState.flagBanks[7][((s32)i + 0x60) / 32] |= bit;
        if (kind > 1) {
            kind = 0;
        }
        if ((task = create_callback_task(0,
            CurveTask_StepSlotMatrix)) != NULL) {
            /* set up the task: byte 6, the model's slot (from the room script's model list); byte 4, its step, 0; the
               pose at byte 0x30 tied to that model; at byte 0x24 the curve to follow (D_0023A7A0, one set of curve
               channels per kind); at byte 0x10 its frame, 0 */
            task[6] = (*(u8 **)(gOptions.script + 0x8004))[model];
            task[4] = 0;
            bind_model_slot_to_pose(task[6], task + 0x30);
            *(void **)(task + 0x24) = D_0023A7A0[kind];
            *(s16 *)(task + 0x10) = 0;
        }
        request_bank1_sound_no_owner((f32 *)(task + 0x60), kind + 0x29);
        return kind;
    }
    kind = 2;
    }
    return kind;
}

/* The script asks this machine's player a question (args[1]); one answer (step 2) cures the poison (Char_Recover with
   3: stop the poison) and shows text args[2] for 60 frames (2 seconds at 30 frames a second). A player who is not
   poisoned (mark 2 of its status) is shown text args[3] instead and the job ends. While the question is up the
   player is held by reaction 5 (a script holds its controls); reaction 0 frees it at the end.
   Runs as step 8 of a room job (File 1's job table D_006D52D0), every frame until it ends; you see the question and
   its answer box. In: j, the job. Out: nothing.
   Name: worked out from what it does.

   Steps (j->step): 0 asks; 1 waits for the answer (Prompt_StepChoice moves on to 2 or 3); 2 cures and runs on into 3;
   3 ends the job and the reaction.

   Games: File 1 only.
   Versions: Japanese. */
void Job_AskThenRecoverPlayer(Job *j) {
    Character *o = &gPlayers[gGame.playerNo];

    /* when our player is busy, the job goes to step 3 (end) */
    Job_WaitIfPlayerBusy((u8 *)j, 3, 0);
    if (!(o->status & 2)) { /* not poisoned: say so and end */
        TimedText_ShowMode0((u16)j->args[3], 0x3C);
        j->step = 3;
    }
    switch (j->step) {
    case 0:
        Prompt_StartChoice((SideJob *)j, 1);
        Prompt_ShowMessageAndConfirm(j->args[1], 1);
        Actor_QueueReaction(o, 5); /* reaction 5: the script holds the player */
        o->reactionPending = 2; /* 2, not the usual 1 (what the 2 changes is not known yet) */
        j->step++;
        break;
    case 1:
        Prompt_StepChoice((SideJob *)j, 2, 3);
        Prompt_ShowMessageAndConfirm(j->args[1], 1);
        break;
    case 2:
        Char_Recover(o, 3);
        TimedText_ShowMode0((u16)j->args[2], 0x3C);
        /* fall through */
    case 3:
        Job_Clear(j);
        Actor_QueueReaction(o, 0);
        break;
    }
}

/* Runs the code menu while the room offers it (bit 22 of the second event flag word): confirm, edit, then compare
   the digits with the code picked by player flags args[3]/args[4] (setting event flag args[0]) or with the shared
   code (setting args[0] + 1). Each flag is set only once; the message after says which. Our player being busy ends it.
   Name: a guess from what it does, not checked.
   Games: File 1 only.
   Versions: Japanese. */
void Job_RunCodeMenuForTwoFlags(FlagCodeJob *j) {
    s32 had;
    s32 kind;
    s32 n;

    if (gPlayers[gGame.playerNo].status & 0x20000) {
        j->step = 5;
        RoomCamera_ReleaseForced();
    }
    gGame.unkB9 = 3;
    had = 0;
    if (FlagCode_Test(gEventFlags, j->args[0])) {
        had = 1;
    } else if (FlagCode_Test(gEventFlags, j->args[0] + 1)) {
        had = 2;
    }
    switch (j->step) {
    case 0:
        j->step++;
        Camera_ForceRoomCamera(j->args[1], 0xFFFF);
        if (!(gEventFlags[1] & 0x400000)) {
            j->step = 6;
            j->time = 0x3C;
            TimedText_ShowMode0((u16)(j->args[2] + 9), 0x3C);
            return;
        }
        Prompt_StartChoice((SideJob *)j, 1);
        j->cursor = j->digit[0] = j->digit[1] = j->digit[2] = j->digit[3] = 0;
        CodeEntry_WriteCellsWithLetters(j);
        Prompt_ShowMessageAndConfirm(j->args[2] + had, 1);
        break;
    case 1:
        if (Prompt_StepChoice((SideJob *)j, 2, 5) == 2) {
            Prompt_ShowMessage(j->args[2] + 4, 1);
            Prompt_DrawLines(D_0070E2A4, 1, 1, 0x50, 0x198);
        } else {
            Prompt_ShowMessageAndConfirm(j->args[2] + had, 1);
        }
        break;
    case 2:
        CodeInput_EditDigits(j, 9, 5, j->args[2] + 4);
        break;
    case 3:
        kind = 0;
        if (FlagCode_TestBit((u32 *)&gWorldState, j->args[3])) {
            kind = 1;
        } else if (FlagCode_TestBit((u32 *)&gWorldState, j->args[4])) {
            kind = 2;
        }
        if (j->digit[0] == D_006D4F40[kind][0] && j->digit[1] == D_006D4F40[kind][1] &&
            j->digit[2] == D_006D4F40[kind][2] && j->digit[3] == D_006D4F40[kind][3]) {
            j->step = 5;
            if (had != 1) {
                EvFlag_PutAsOurs(j->args[0], 1);
                had = 7;
                request_bank2_sound_remapped(NULL, 0x4F);
            } else {
                had = 6;
            }
        } else if (j->digit[0] == D_006D4F40[3][0] && j->digit[1] == D_006D4F40[3][1] &&
                   j->digit[2] == D_006D4F40[3][2] && j->digit[3] == D_006D4F40[3][3]) {
            j->step = 5;
            if (had != 2) {
                EvFlag_PutAsOurs(j->args[0] + 1, 1);
                had = 8;
                request_bank2_sound_remapped(NULL, 0x4F);
            } else {
                had = 6;
            }
        } else {
            had = 5;
            j->step = 4;
        }
        TimedText_ShowMode0((u16)(j->args[2] + had), 0x3C);
        break;
    case 6:
        if (--j->time > 0) {
            break;
        }
    case 4:
    case 5:
        n = j->args[1];
        if (n != 0xFF && gRoomCamerasCurrent[0] == n) {
            gForcedCameraTime[0] = 0;
            gRoomCameraUse[gRoomCamerasCurrent[0]].used = 0;
        }
        Actor_QueueReaction(&gPlayers[gGame.playerNo], 0);
        Job_Clear((Job *)j);
        break;
    }
}
