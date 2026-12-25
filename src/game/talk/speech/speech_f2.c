/* FILE 2 ONLY | game > talk > speech > speech_f2.c */
/* GAME.BIN: File 2's own copies of the ad-lib helpers (speech.c has the shared ones): finding a line in the speech
   data, resetting the talk state, saying a chosen line, scanning the idle lines, and a reaction sound pick.
   Games: File 2 only.
   Versions: Japanese. */

#include "common.h"
#include "actor_f2.h"
#include "gamedecl.h"
#include "enemy.h"
#include "item.h"
#include "options.h"
#include "vu0.h"
#include "object.h"
#include "script.h"
#include "collection_f2.h"
#include "caterpillar_init_f1.h"
#include "game_talk_speech_decls.h"
#include "enums/actor_type.h"

/* Memory the File 2 symbol lists do not name, read by absolute address. */
void func_00693D30(ActorF2 *a, s32 mode);
s32 func_00692E90(ActorF2 *a);
void Char_SendUpdate(ActorF2 *a, s32 kind, s32 arg);

typedef struct {
    s16 id; /* 0x00 */
    s8 kind; /* 0x02 */
} TalkRef;
extern s32 *D_007604DC[];
extern s32 *D_007604C8[];
extern s32 *D_007604CC[];
extern s32 *D_007604B8[];
extern u8 D_007604F4[];
#define D_00313828 (*(u8 **)0x313828)
TalkRef *func_00692990(s32 who, s32 i, s32 alt);

/* Gives back the number it is handed; func_00692990 adds the line's offset through it so the code rebuilds the same.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static inline s32 Identity_S32(s32 v) {
    return v;
}

typedef struct {
    u8 pad0[0xE4];
    s32 key[32]; /* 0xE4 */
} TalkTable;

typedef struct {
    s16 id; /* 0x00 */
    s16 unk2; /* 0x02 */
} PoolSlot;

typedef struct {
    u8 padBC0[0xDC0];
    s32 unkDC0; /* 0xDC0 */
    s32 unkDC4; /* 0xDC4 */
    s32 unkDC8; /* 0xDC8 */
    s16 unkDCC; /* 0xDCC */
    s16 unkDCE; /* 0xDCE */
    u8 unkDD0; /* 0xDD0 */
    u8 unkDD1; /* 0xDD1 */
    s16 unkDD2; /* 0xDD2 */
    u8 unkDD4; /* 0xDD4 */
    u8 unkDD5; /* 0xDD5 */
    u8 unkDD6; /* 0xDD6 */
    u8 unkDD7; /* 0xDD7 */
} ActorTalkF2;

extern u32 gCharacterCount;
extern u8 gTalkWork[];
extern PoolSlot D_00717B20[];
extern s32 D_24B1C8;
extern s32 D_24B1C4;
void func_00694970(ActorF2 *a, TalkRef *t);
extern s8 D_00730690[];

/* File 2's Room_GetSpeechVariant: which variant of the scene's speech the current room uses. The room script holds
   a table of rows (its header's entry at byte 0x60 lists where each row is, ending in -1); the world state says
   which row is in use (speechRow), and the row has one byte per room. Answers that byte, or -1 when there is no
   table or no such row. No caller has been found yet, in C or in the disassembly.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s8 Script_LookupRoomTalkByte(void) {
    u8 *base;
    s32 n;
    s32 *table;
    u8 index;

    base = gOptions.script;
    table = *(s32 **)(base + 0x60);
    if (table == NULL) { return -1; }
    for (n = 0; table[n] != -1; n++) { }
    index = gWorldState.speechRow;
    if (n < index) {
        return -1;
    }
    return *(s8 *)(base + table[index] + gOptions.room);
}

/* File 2's Talk_GetEntry: answers line index of speaker kind (8: the non-player characters') from the speech data,
   from the second tables when second is set; NULL when there is none, or when the speaker has no speech slot (its
   slot is 0xFF).
   Written this way so it rebuilds the original exactly; the game plays the same. match: the value passed through a
   call keeps the speaker's block first in the last sum, as the original adds them.
   Games: File 2 only.
   Versions: Japanese. */
TalkRef *func_00692990(s32 kind, s32 index, s32 second) {
    s32 *table;
    TalkRef *r;

    if (kind == 8) {
        if (second != 0) {
            table = D_007604DC[0];
        } else {
            table = D_007604C8[0];
        }
        if (table == NULL) {
            r = NULL;
        } else if ((kind = table[index]) == 0) {
            r = NULL;
        } else {
            r = (TalkRef *)((s32)D_00313828 + 0x50000 + kind);
        }
    } else {
        kind = D_007604F4[kind];
        if (kind == 0xFF) {
            r = NULL;
        } else {
        if (second != 0) {
            table = D_007604CC[kind];
        } else {
            table = D_007604B8[kind];
        }
        if (table == NULL) {
            r = NULL;
        } else if ((index = table[index]) == 0) {
            r = NULL;
        } else {
            r = (TalkRef *)((s32)D_00313828 + 0x6000 + kind * 0x12800 + Identity_S32(index));
        }
        }
    }
    return r;
}

/* File 2's Talk_ResetTables: clears all talk state when a session starts (Game_InitSession,
   Players_SetUpFromBootInfo): the talk work, the speeches, the 32 idle picks, the 1000-entry line history and each
   player's talk members.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Talk_ResetAll(void) {
    s32 i;
    u32 count;
    u32 j;
    ActorTalkF2 *a;

    memset(gTalkWork, 0, 0xA3C);
    zero_scene_auxiliary_sixteen_record_pool();
    for (i = 31; i >= 0; i--) {
        ((TalkTable *)gTalkWork)->key[i] = -1;
    }
    for (i = 0; i < 1000; i++) {
        D_00717B20[i].id = -1;
        D_00717B20[i].unk2 = 0;
    }
    count = gCharacterCount;
    D_24B1C8 = 0;
    D_24B1C4 = 0;
    for (j = 0; j < count; j++) {
        a = (ActorTalkF2 *)&gPlayers[j];
        a->unkDC4 = 0;
        a->unkDC8 = 0;
        a->unkDCC = 0;
        a->unkDCE = 0;
        a->unkDD0 = 0;
        a->unkDD1 = 0;
        a->unkDD2 = 0;
        a->unkDD4 = 0;
        a->unkDD5 = 0;
        a->unkDD6 = 0;
        a->unkDD7 = 0;
        a->unkDC0 = 0;
    }
}

/* File 2's reset_scene_auxiliary_work_pools: Talk_ResetAll without clearing the talk work. Nothing in our C calls
   it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Talk_ResetKeepTable(void) {
    s32 i;
    u32 count;
    u32 j;
    ActorTalkF2 *a;

    zero_scene_auxiliary_sixteen_record_pool();
    for (i = 31; i >= 0; i--) {
        ((TalkTable *)gTalkWork)->key[i] = -1;
    }
    for (i = 0; i < 1000; i++) {
        D_00717B20[i].id = -1;
        D_00717B20[i].unk2 = 0;
    }
    count = gCharacterCount;
    D_24B1C8 = 0;
    D_24B1C4 = 0;
    for (j = 0; j < count; j++) {
        a = (ActorTalkF2 *)&gPlayers[j];
        a->unkDC4 = 0;
        a->unkDC8 = 0;
        a->unkDCC = 0;
        a->unkDCE = 0;
        a->unkDD0 = 0;
        a->unkDD1 = 0;
        a->unkDD2 = 0;
        a->unkDD4 = 0;
        a->unkDD5 = 0;
        a->unkDD6 = 0;
        a->unkDD7 = 0;
        a->unkDC0 = 0;
    }
}

/* Picks a voice sound for a character as a line starts (func_00692E90, File 2's start of a chosen line, not
   decompiled yet, calls it):
   1. while a number the character keeps at 0xBC8 is not 0 and not 0x5B (what sets it is not known yet): one of the
      six sounds from 0xB8 at random;
   2. else while value is not 0 and not 0x5B: one of the three sounds from 0x29;
   3. else one of two from the table D_00730690, by the character's set (16 entries a set) and kind (two each); -1
      when that entry is 0.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 Talk_PickReactionSound(ActorF2 *a, s32 kind, s32 value) {
    s32 id;
    s32 pick;
    s32 idx;
    s32 row;

    if (a->unkBC8 != 0 && (a->unkBC8 & 0xFFFF) - 1 != 0x5A) {
        return random_number(1) % 6 + 0xB8;
    }
    if (value != 0 && ((u16)value - 1) != 0x5A) {
        return random_number(1) % 3 + 0x29;
    }
    pick = random_number(1) & 1;
    /* Written this way so it rebuilds the original exactly; the game plays the same. match: the sum is built in these
       steps, which adds the numbers in the original's order */
    idx = (u8)kind * 2;
    idx += pick;
    row = a->set * 0x10;
    row += idx;
    id = D_00730690[row];
    if (id == 0) {
        id = -1;
    }
    return id;
}

/* File 2's Talk_SayPicked, every frame after the choice: when the character chose a line (its "line picked" mark at
   0xDD0 is set), starts it (func_00692E90, not decompiled yet); when our own player says one, it waits 1 second (30
   frames at 30 a second) before the next and the other players' machines are told (update 0xB). Nothing in our C calls
   it yet (File 2's Talk_Update is still assembly).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Talk_AfterLine(ActorF2 *a) {
    s32 found;
    u8 flag;

    if (a->unkDD0 != 0) {
        func_00693D30(a, 2);
        found = func_00692E90(a);
        if (a->type == ACTOR_TYPE_PLAYER) {
            if (a->kind == gGamePlayerNo[0] && found != 0) {
                flag = gOptions.halfRate;
                a->unkDC0 = flag != 0 ? 0x1E : 0x3C;
                Char_SendUpdate(a, 0xB, flag);
            }
        }
        a->unkDAE = 1;
        a->unkDD0 = 0;
    } else {
        func_00693D30(a, 1);
    }
}

/* File 2's Talk_RunKind3, every frame: checks our own character's automatic lines (kind 3, up to 3000 entries) and
   offers each that may be said now as the idle line (Talk_PickLeastUsedIdleLine).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void Talk_ScanIdleEntries(void) {
    TalkRef *t;
    s32 i;

    D_007195A4[0] = -1;
    for (i = 0; i < 3000; i++) {
        t = func_00692990(((ActorF2 *)&gPlayers[gGamePlayerNo[0]])->kind, i, 0);
        if (t != NULL && t->id >= 0 && t->kind == 3) {
            func_00694970((ActorF2 *)&gPlayers[gGamePlayerNo[0]], t);
            if (*(s32 *)(gTalkWork + t->kind * 4 + 0xC4) != 0) {
                Talk_PickLeastUsedIdleLine(*(s32 *)(gTalkWork + t->kind * 4 + 0xC4));
            }
        }
    }
}
