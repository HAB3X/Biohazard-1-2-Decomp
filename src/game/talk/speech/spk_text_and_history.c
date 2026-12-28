/* BOTH GAMES | game > talk > speech > spk_text_and_history.c */
/* GAME.BIN: the timed text task (File 1), the talk resets, the idle-line history counters, and putting a text bank's
   lines on screen or taking them off.
   Games: Both games.
   Versions: Japanese. */

#include "common.h"
#include "ver.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "gamedecl.h"
#include "thing.h"
#include "engine_text_decls.h"
#include "game_talk_speech_types.h"
#include "shared_types.h"
#include "game_setup.h"
#include "game_talk_speech_decls.h"

/* A text bank entry: where its table of line offsets is and how many lines it has. */

/* What the draw call needs: the bank mode, the entry, where the first line goes and the gap between lines. */
typedef struct {
    s32 mode;
    s32 n;
    s32 x;
    s32 y;
    s32 color;
    s32 size;
    s32 dy;
} TextDraw;

/* The spoken line task: its state, delay, timer and where the line goes. */
typedef struct {
    u8 pad0[5];
    u8 unk5;
    u8 pad6[2];
    u8 state;
    u8 pad9[3];
    s16 timer;
    s16 unkE;
    s16 delay;
    s16 unk12;
    u8 pad14[0x70 - 0x14];
    f32 x;
    f32 y;
} SpkTask;

void create_text_message_unless_suppressed(s32 a, s32 b, s32 c, s32 d, s32 e, char *f);


typedef struct {
    u8 unk0[0xE4];
    s32 unkE4[0x20];
    u8 unk164[0xA3C - 0x164];
} Work7194C0;

typedef struct {
    u8 unk0[CHR(0xDB0)];
    s32 unkDB0;
    s32 unkDB4;
    s32 unkDB8;
    s16 unkDBC;
    s16 unkDBE;
    s8 unkDC0;
    s8 unkDC1;
    s16 unkDC2;
    s8 unkDC4;
    s8 unkDC5;
    s8 unkDC6;
    s8 unkDC7;
    u8 unkDC8[0x10E0 - 0xDC8];
} PlayerDB0;

extern DrawObjFull gPlayers[8];   /* the players */
extern u8 D_00718B40[0x980];
extern u8 D_0023BF78[2];
extern s32 D_00718AC0[2][0x10];
extern Work7194C0 gTalkWork;
extern Pair16 D_00717B20[0x3E8];
s16 *Talk_FindHistorySlot(s32 n);
void remove_text_bank_messages(s32 mode, s32 n);
void zero_scene_auxiliary_sixteen_record_pool(void);

/* NOT USED BY FILE 2: its own is in game/talk/speech/speech_2_f2.c. */
/* A line of timed text at the bottom of the screen (the lock-pick and item messages and the like; TimedText_Request
   starts it as a task, which then runs every frame): waits delay frames, shows the line, keeps it up for timer
   frames (30 a second), then frees itself. It ends at once in two cases: the line is taken down (the game's "a
   line is up" mark, gGame.unk3A, read here as D_0048BF9A, is cleared, as a newer line does), or our player is busy
   (gGame.unk1E, read here as D_0048BF7E, is set; the message-scene code clears it when a scene ends, and the
   room scripts treat it as "our player cannot take a question").
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Task_ShowTimedSpeechText(SpkTask *t) {
    if (D_0048BF9A[0] == 0 || D_0048BF7E[0] != 0) {
#ifdef VERSION_F1_PAL
        remove_text_bank_messages(t->unkE, t->unk12);    /* SLES_515.89 names the bank, as File 2 does */
#else
        remove_text_bank_messages(VER(0, t->unkE), t->unk12);
#endif
        D_0048BF9A[0] = 0;
        t->state = 2;
    }
    switch (t->state) {
    case 0:
        if (t->delay != 0) {
            t->delay--;
            return;
        }
        Text_DrawBankAndApplyFlags(t->unkE, t->unk12, (s32)t->x, (s32)t->y,
                                                                               t->timer, t->unk5);
        t->state++;
    case 1:
        if (--t->timer <= 0) {
            t->state++;
            D_0048BF9A[0] = 0;
        }
        break;
    case 2:
        Task_Free(t);
        break;
    }
}

/* Clears all talk state when a session starts (Game_InitSession): the talk work gTalkWork, the speeches, the 32 idle
   picks, the 1000-entry line history and each player's talk members.
   Name: worked out from what it does.
   Games: File 1 only.
   Versions: Japanese. */
void Talk_ResetTables(void) {
    s32 i;
    PlayerDB0 *p;
    u32 cnt;
    u32 n;

    memset(&gTalkWork, 0, sizeof(gTalkWork));
    zero_scene_auxiliary_sixteen_record_pool();
    for (i = 31; i >= 0; i--) {
        gTalkWork.unkE4[i] = -1;
    }
    for (i = 0; i < 1000; i++) {
        D_00717B20[i].a = -1;
        D_00717B20[i].b = 0;
    }
    cnt = gCharacterCount;
    D_0023BF74 = 0;
    D_0023BF70 = 0;
    for (n = 0; n < cnt; n++) {
        p = &((PlayerDB0 *)gPlayers)[n];
        p->unkDB4 = 0;
        p->unkDB8 = 0;
        p->unkDBC = 0;
        p->unkDBE = 0;
        p->unkDC0 = 0;
        p->unkDC1 = 0;
        p->unkDC2 = 0;
        p->unkDC4 = 0;
        p->unkDC5 = 0;
        p->unkDC6 = 0;
        p->unkDC7 = 0;
        p->unkDB0 = 0;
    }
}

/* Talk_ResetTables without clearing gTalkWork: the speeches, idle picks, line history and each player's talk
   members. Called when the scenario's speech files are bound again (refresh_spk_spm_resource_tables).
   Name: worked out from what it does (first given by a fan's label list).
   Games: File 1 only.
   Versions: Japanese. */
void reset_scene_auxiliary_work_pools(void) {
    s32 i;
    PlayerDB0 *p;
    u32 cnt;
    u32 n;

    zero_scene_auxiliary_sixteen_record_pool();
    for (i = 31; i >= 0; i--) {
        gTalkWork.unkE4[i] = -1;
    }
    for (i = 0; i < 1000; i++) {
        D_00717B20[i].a = -1;
        D_00717B20[i].b = 0;
    }
    cnt = gCharacterCount;
    D_0023BF74 = 0;
    D_0023BF70 = 0;
    for (n = 0; n < cnt; n++) {
        p = &((PlayerDB0 *)gPlayers)[n];
        p->unkDB4 = 0;
        p->unkDB8 = 0;
        p->unkDBC = 0;
        p->unkDBE = 0;
        p->unkDC0 = 0;
        p->unkDC1 = 0;
        p->unkDC2 = 0;
        p->unkDC4 = 0;
        p->unkDC5 = 0;
        p->unkDC6 = 0;
        p->unkDC7 = 0;
        p->unkDB0 = 0;
    }
}

/* Clears the 16 speeches (D_00718B40) and both channels' queues. Called on a room change (GamePhase_ChangeRoom) and
   by the talk resets.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void zero_scene_auxiliary_sixteen_record_pool(void) {
    s32 i;
    s32 j;

    memset(D_00718B40, 0, sizeof(D_00718B40));
    memset(D_0023BF78, 0, sizeof(D_0023BF78));
    for (i = 0; i < 2; i++) {
        for (j = 15; j >= 0; j--) {
            D_00718AC0[i][j] = 0;
        }
    }
}

/* Puts the idle line picked this frame (D_007195A4) in the kind-3 pick slot (D_00719590, gTalkWork's
   pickedByKind[3]) so it can be said. Talk_UpdateChar calls it for our own player.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void copy_spk_history_key_to_pending(void) {
    D_00719590[0] = D_007195A4[0];
}

/* Counts one more use (up to 9999) in the line history of the idle line in the kind-3 pick slot. Talk_ChooseSpeech
   calls it when an idle line is said, so the least-used lines come up first.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void increment_selected_spk_history_counter(void) {
    s16 *e = Talk_FindHistorySlot(D_00719590[0]);

    if (e != NULL) {
        e[1]++;
        if (e[1] > 0x270F) {
            e[1] = 0x270F;
        }
    }
}

/* Takes the lines of entry n of a text bank (mode as Text_DrawBankAndApplyFlags) off the screen, or (mode 2) the one
   interaction prompt n. The timed-text code calls it when a line ends or gives way.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
void remove_text_bank_messages(s32 mode, s32 n) {
    u8 *pack;
    PackEntry *table;
    s32 *offsets;
    s32 i;
    s32 count;

    switch (mode) {
    case 0:
        pack = gMsgPack[0];
        table = (PackEntry *)(pack + 4);
        break;
    case 1:
        pack = gMainLoadBuffer[0];
        table = (PackEntry *)(pack + 4);
        break;
    case 2:
        deactivate_queued_messages_by_text((u8 *)get_interaction_prompt_string(n));
        return;
    }
    table += n;
    offsets = (s32 *)(pack + table->offset);
    count = table->count;
    for (i = 0; i < count; i++) {
        deactivate_queued_messages_by_text(pack + offsets[i]);
    }
}

/* Puts every line of entry d->n of a text bank (mode 0 or 1) on screen, each d->dy below the last, or (mode 2) the
   one interaction prompt; answers the entry's list of line places (NULL for mode 2). Text_DrawBankAndApplyFlags
   calls it.
   Name: worked out from what it does (first given by a fan's label list).
   Games: Both games.
   Versions: Japanese. */
s32 *draw_text_bank_entries(TextDraw *d, s32 layer) {
    u8 *pack;
    PackEntry *table;
    PackEntry *e;
    s32 *offsets;
    s32 i;
    s32 count;

    switch (d->mode) {
    case 0:
        pack = gMsgPack[0];
        table = (PackEntry *)(pack + 4);
        break;
    case 1:
        pack = gMainLoadBuffer[0];
        table = (PackEntry *)(pack + 4);
        break;
    case 2:
        create_text_message_unless_suppressed(layer, d->x, d->y, d->color, d->size,
                                              get_interaction_prompt_string(d->n));
        return 0;
    }
    e = table + d->n;
    offsets = (s32 *)(pack + e->offset);
    count = e->count;
    for (i = 0; i < count; i++) {
        create_text_message_unless_suppressed(layer, d->x, d->y + i * d->dy, d->color, d->size,
                                              (char *)(pack + offsets[i]));
    }
    return offsets;
}
