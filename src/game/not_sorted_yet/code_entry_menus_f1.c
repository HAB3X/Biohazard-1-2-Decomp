/* FILE 1 ONLY | game > not sorted yet > code_entry_menus_f1.c */
/* File 1's two four-character code entry menus, jobs of Below Freezing Point that run every frame. Steps (j->step):
   0 start, 1 confirm, 2 edit the characters, 3 compare with the codes, 4 wait after success, 5 and 6 clean up.
   The job keeps five numbers (args): args[1] is the story flag a right code sets, args[3] the room camera to show,
   args[4] the first message; the alphanumeric menu uses args[0] to args[2] as its three codes' story flags.
   Games: File 1 only.
   Versions: Japanese. */

#include "common.h"
#include "object.h"
#include "game.h"
#include "effect_parts.h"
#include "npc_script_f1.h"
#include "game_setup.h"
#include "game_not_sorted_yet_f1_decls.h"
#include "world_state.h"

typedef struct {
    u8 unk0[4];
    s8 step;            /* 0x04 */
    u8 unk5[0xC - 5];
    s16 time;           /* 0x0C: frames left after success */
    u8 unkE[0x12 - 0xE];
    s16 cursor;         /* 0x12 */
    s16 digit[4];       /* 0x14: the four characters */
    u8 unk1C[0x60 - 0x1C];
    s32 args[5];        /* 0x60 */
} CodeJob;

/* Is flag n set? The flags are kept 32 to a word: word n / 32, bit n % 32. The two code menus below use it to test
   their story flags.
   Name: worked out from what it does.
   Code note: kept this way to rebuild the original exactly: the word is fetched first and then tested, the
   original's order.
   Games: File 1 only.
   Versions: Japanese. */
static inline u32 FlagTest(u32 *flags, u32 n) {
    u32 w = flags[n >> 5];
    return w & (1 << (n & 0x1F));
}

extern u8 *D_0070E2A4[];

s32 Player_IsBusyOrFlagged(void);
void Actor_QueueReaction(DrawObjFull *o, u8 code);
void Camera_ForceRoomCamera(u8 n, u16 v);
void Prompt_StartChoice(CodeJob *j, s8 side);
s8 Prompt_StepChoice(CodeJob *j, s8 yes, s8 no);
void Prompt_ShowMessage(s32 msg, u16 color);
void Prompt_ShowMessageAndConfirm(s32 msg, u16 color);
void Prompt_DrawLines(u8 **lines, u16 color, u8 n, s32 x, s32 y);
void CodeInput_EditDigits(CodeJob *j, s32 a, s32 b, s32 msg);
s32 compare_four_task_digit_bytes_code(CodeJob *task, u8 *code);
void CodeEntry_WriteCellsWithLetters(CodeJob *j);
void EvFlag_PutAsOurs(s32 id, s32 on);
void Job_Clear(CodeJob *j);

extern u8 gRoomCamerasCurrent[];
extern s16 gForcedCameraTime[];
extern struct {
    u8 used;
    u8 unk1[0x197];
} gRoomCameraUse[];

#define OUR_ACTOR (&gPlayers[gGame.playerNo])

/* The menu of a four digit number: confirm, edit, compare with the right code; the right code sets the story flag.
   It ends the same way when the flag is set meanwhile. The game's list of codes is kept in the program's data
   (D_006D6570); which of the first three is right depends on two world flags (numbers 29 and 30 of the world state's
   flags; what sets them is not traced yet). After a right code
   (sound 79, 0x4F, of sound bank 2) it waits 120 frames (4 seconds at 30 a second); a wrong one shows the next
   message for 60 frames (2 seconds). It is the first job of Below Freezing Point's job table (scenario 35,
   D_006D65A0); run_active_jobs runs it every frame while the job lives, so the player sees the number pad and types
   a code.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void tick_four_decimal_digit_code_menu(CodeJob *j) {
    s32 kind;
    s32 flags;
    s16 t;
    s32 n;

    if (Player_IsBusyOrFlagged() != 0) {
        j->step = 6;
    } else {
        gGame.unkB9 = 3;
    }
    if (j->step < 4 && FlagTest(gWorldState.flagBanks[6], j->args[1])) {
        Actor_QueueReaction(OUR_ACTOR, 5);
        OUR_ACTOR->reactionPending = 2;
        j->args[3] = 3;
        Camera_ForceRoomCamera(j->args[3], 0xFFFF);
        j->step = 4;
        j->time = 0x78;
    }
    switch (j->step) {
    case 0:
        j->step = 1;
        Actor_QueueReaction(OUR_ACTOR, 5);
        OUR_ACTOR->reactionPending = 2;
        Camera_ForceRoomCamera(j->args[3], 0xFFFF);
        Prompt_StartChoice(j, 1);
        j->digit[3] = 0;
        j->digit[2] = 0;
        j->digit[1] = 0;
        j->digit[0] = 0;
        j->cursor = 0;
        CodeEntry_WriteCellsWithLetters(j);
        Prompt_ShowMessageAndConfirm(j->args[4], 1);
        return;
    case 1:
        if (Prompt_StepChoice(j, 2, 6) == 2) {
            j->args[4]++;
            Prompt_ShowMessage(j->args[4], 1);
            Prompt_DrawLines(D_0070E2A4, 1, 1, 0x50, 0x198);
            return;
        }
        Prompt_ShowMessageAndConfirm(j->args[4], 1);
        return;
    case 2:
        CodeInput_EditDigits(j, 9, 6, j->args[4]);
        return;
    case 3:
        flags = gWorldState.flags[0];
        kind = 0;
        if (flags & 0x20000000) {
            kind = 1;
        }
        if (flags & 0x40000000) {
            kind = 2;
        }
        if (compare_four_task_digit_bytes_code(j, D_006D6570[kind]) == 1) {
            EvFlag_PutAsOurs(j->args[1], 1);
            j->args[3] = 3;
            Camera_ForceRoomCamera(j->args[3], 0xFFFF);
            j->step = 4;
            j->time = 0x78;
            request_bank2_sound_remapped(0, 0x4F);
            return;
        }
        j->step = 5;
        j->args[4]++;
        TimedText_ShowMode0((u16)j->args[4], 0x3C);
        return;
    case 4:
        t = j->time - 1;
        j->time = t;
        if (t >= 0) {
            return;
        }
    case 5:
    case 6:
        n = j->args[3];
        if (n != 0xFF) {
            if (gRoomCamerasCurrent[0] == n) {
                gForcedCameraTime[0] = 0;
                gRoomCameraUse[gRoomCamerasCurrent[0]].used = 0;
            }
        }
        Actor_QueueReaction(OUR_ACTOR, 0);
        Job_Clear(j);
    }
}

/* The menu of a four character code (letters and digits): each of three codes sets its own story flag (the job's
   first three numbers, args[0] to args[2]); the third works only once story flag 19 (0x13) is set. The codes come
   from the same list in the program's data (D_006D6570); which of them are right depends on two world flags (numbers
   62 and 63; what sets them is not traced yet). The message shown afterwards is the job's first message (args[4])
   plus a number that says what happened: 2, 3 or 4 a right code (the first, second or third), 5 its flag was set
   already, 6 a wrong code, 7 the third code before its time. It is the sixteenth job (row 15) of Below Freezing
   Point's job table (scenario 35, D_006D65A0); run_active_jobs runs it every frame while the job lives.
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void tick_four_alphanumeric_code_menu(CodeJob *j) {
    s32 kind;
    s32 flags;
    s32 which;
    u16 n;
    u32 flag;

    if (Player_IsBusyOrFlagged() != 0) {
        j->step = 4;
    } else {
        gGame.unkB9 = 3;
    }
    switch (j->step) {
    case 0:
        j->step++;
        Actor_QueueReaction(OUR_ACTOR, 5);
        OUR_ACTOR->reactionPending = 2;
        Camera_ForceRoomCamera(j->args[3], 0xFFFF);
        Prompt_StartChoice(j, 1);
        j->digit[3] = 0;
        j->digit[2] = 0;
        j->digit[1] = 0;
        j->digit[0] = 0;
        j->cursor = 0;
        CodeEntry_WriteCellsWithLetters(j);
        Prompt_ShowMessageAndConfirm(j->args[4], 1);
        return;
    case 1:
        if (Prompt_StepChoice(j, 2, 4) == 2) {
            Prompt_ShowMessage(j->args[4] + 1, 1);
            Prompt_DrawLines(D_0070E2A4, 1, 1, 0x50, 0x198);
            return;
        }
        Prompt_ShowMessageAndConfirm(j->args[4], 1);
        return;
    case 2:
        CodeInput_EditDigits(j, 0x23, 4, j->args[4] + 1);
        return;
    case 3:
        kind = 3;
        flags = gWorldState.flags[1];
        if (flags & 0x40000000) {
            kind = 4;
        }
        if (flags & 0x80000000) {
            kind = 5;
        }
        which = -1;
        n = 6;
        if (compare_four_task_digit_bytes_code(j, D_006D6570[kind]) == 1) {
            which = 0;
        }
        if (compare_four_task_digit_bytes_code(j, D_006D6570[kind + 3]) == 1) {
            which = 1;
        }
        if (compare_four_task_digit_bytes_code(j, D_006D6570[9]) == 1) {
            if (gWorldState.flagBanks[6][0] & 0x80000) {
                which = 2;
            } else {
                n = 7;
            }
        }
        if (which != -1) {
            flag = j->args[which];
            n = 5;
            if (!FlagTest(gWorldState.flagBanks[6], flag)) {
                EvFlag_PutAsOurs(flag, 1);
                request_bank2_sound_remapped(0, 0x4F);
                n = which + 2;
            }
        }
        if (n != 4) {
            TimedText_ShowMode0((j->args[4] + n) & 0xFFFF, 0x3C);
        }
    case 4:
        if (gRoomCamerasCurrent[0] == j->args[3]) {
            gForcedCameraTime[0] = 0;
            gRoomCameraUse[gRoomCamerasCurrent[0]].used = 0;
        }
        Actor_QueueReaction(OUR_ACTOR, 0);
        Job_Clear(j);
    }
}
