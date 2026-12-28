/* FILE 2 ONLY | online > lobby > rooms and floors > plaza_table_f2.c */
/* NETWK.BIN, File 2: the plaza settings the server sends: one 0x3C-byte (60-byte) entry for each of the ten plazas (the
   lobby server's top level; the screens call them "areas"), then a few bytes for all of them. Functions that answer
   one entry's settings, and whether the live table differs from the saved copy. An entry holds: byte 0 its kind, byte
   1 its play limit, byte 2 the tries that limit allows, byte 3 the characters allowed, bytes 4-0x13 the NPCs allowed,
   two 4-byte numbers of scenarios allowed (bytes 0x14 and 0x18), and its name (byte 0x1C on, 32 bytes).
   Words used below: a mask is a set of on/off switches packed into a number, one switch (one bit) for each thing; a
   switch that is on allows that thing. In the scenario mask, bit 0 is scenario 1, bit 1 scenario 2, and so on.
   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_widget.h"
#include "netwk_f2.h"
#include "netwk_front.h"
#include "netwk_browser.h"
#include "capcom/lbnet_proto.h"
#include "lobby_rooms_and_floors_f2_decls.h"
#include "plaza_table_f2_decls.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4[0x10];                  /* 0x04 */
    s32 unk14;                      /* 0x14 */
    s32 unk18;                      /* 0x18 */
#if defined(NETFRONT_REGIONAL)
    u8 unk1C[0x18];                 /* 0x1C */
    char name[0x1B0];               /* 0x34; the US and PAL entry is 0x1E4 bytes */
#else
    char name[0x20];                /* 0x1C */
#endif
} F2Record; /* 0x3C */

/* Answers where one of the plaza settings tables is: 0 the live one, 2 the saved copy (the game keeps both in a small
   list). Runs whenever a plaza setting is read (the functions below) and when a match's details are taken
   (TakeMatchInfo).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
u8 *PlazaTable_Get(s32 table) {
    return D_0062E6D8[table];
}

/* Answers plaza i's kind (byte 0): 2 its game files are on the hard disk, 1 on the disc, so entering it may ask to
   switch (PlazaList_CheckEntry). Runs when the player picks a plaza.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
u8 PlazaTable_GetKind(u16 i) {
    return PlazaTable_Get(0)[i * F2_WEST(0x3C, 0x1E4)];
}

/* Answers the first mask of plaza i's allowed scenarios (a 4-byte number, one switch per scenario). Runs when the
   scenario list is filled (ScenarioPick_Fill) and when the player enters a plaza (PlazaMenu_StepEnter).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 PlazaTable_GetScenarioMask(u16 i) {
    return *(s32 *)(PlazaTable_Get(0) + i * F2_WEST(0x3C, 0x1E4) + 0x14);
}

/* Answers the second mask of plaza i's allowed scenarios (a second 4-byte number, one switch per scenario). Runs when
   the scenario list is filled (ScenarioPick_Fill).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 PlazaTable_GetScenarioMask2(u16 i) {
    return *(s32 *)(PlazaTable_Get(0) + i * F2_WEST(0x3C, 0x1E4) + 0x18);
}

/* Answers plaza i's allowed characters as a mask (one byte: eight switches, one per character). Runs when the
   character choice is built (CharChoice_Build).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
u8 PlazaTable_GetCharacterMask(u16 i) {
    return PlazaTable_Get(0)[i * F2_WEST(0x3C, 0x1E4) + 3];
}

/* Answers where plaza i's allowed NPCs (characters the game plays) are: a mask of 16 bytes, room for 128 switches,
   one per NPC. Runs when the character choice is built (CharChoice_Build).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
u8 *PlazaTable_GetNpcMask(u16 i) {
    return PlazaTable_Get(0) + i * F2_WEST(0x3C, 0x1E4) + 4;
}

/* Answers plaza i's play limit (byte 1; 0 is none): a number naming a limit on how many games a player may start
   there. When it is the limit the player last met (the game remembers one limit and its tries left), those tries
   left decide entry; else the tries start from byte 2. Runs when the player picks a plaza (PlazaList_CheckEntry),
   when a lobby checks who may enter (Lobby_FindBlocker) and when the room header draws its label.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s8 PlazaTable_GetEntryBar(u16 i) {
    return *(s8 *)(PlazaTable_Get(0) + i * F2_WEST(0x3C, 0x1E4) + 1);
}

/* Answers byte 2 of plaza i's entry: the tries its play limit allows, which become the player's tries left when the
   limit is new to the player. Runs when the player picks a plaza (PlazaList_CheckEntry) and when a lobby checks who
   may enter (Lobby_FindBlocker).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s8 PlazaTable_GetByte2(u16 i) {
    return *(s8 *)(PlazaTable_Get(0) + i * F2_WEST(0x3C, 0x1E4) + 2);
}

/* Answers plaza i's name. Runs when the plaza list and the room header draw it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
u8 *PlazaTable_GetName(u16 i) {
    return PlazaTable_Get(0) + i * F2_WEST(0x3C, 0x1E4) + F2_WEST(0x1C, 0x34);
}

/* Answers the fourth byte after the ten entries (603 bytes into the table). When it is not 0 the front end's menu has
   three pages, else two (FrontMenu_MoveCursor); the option screen picks by it which of two forms the plaza's number is
   written in (Widget_DrawAreaNumber). What else it sets is not known yet. Runs when those two read it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 PlazaTable_GetTrailingByte(void) {
    return *(s8 *)((u8 *)(PlazaTable_Get(0)) + F2_WEST(0x25B, 0x12EB));
}

/* Answers 1 when the live plaza settings differ from the saved copy in any entry or in the first three bytes after the
   entries, else 0. Runs when the plaza settings screen checks for changes (PlazaSettings_TakeChanged).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 PlazaTable_IsChanged(void) {
    s32 i;
    u8 *a, *b;

    for (i = 0; i < 10; i++) {
        if (PlazaTable_IsEntryChanged(i) != 0) {
            return 1;
        }
    }
    a = PlazaTable_Get(0);
    b = PlazaTable_Get(2);
    for (i = 0; i < 3; i++) {
        if (*(s8 *)(a + i + 0x258) != *(s8 *)(b + i + 0x258)) {
            return 1;
        }
    }
    return 0;
}

/* Answers 1 when plaza i's live entry differs from the saved one in any field, else 0. Runs while the lobby downloads
   its files (Download_StepFiles) and for PlazaTable_IsChanged.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 PlazaTable_IsEntryChanged(s32 i) {
    F2Record *a;
    F2Record *b;
    s32 j;

    a = (F2Record *)PlazaTable_Get(0);
    a += i;
    b = (F2Record *)PlazaTable_Get(F2_WEST(2, 1));
    b += i;
    if (a->unk0 != b->unk0) {
        return 1;
    }
    if (a->unk1 != b->unk1) {
        return 1;
    }
    if (a->unk2 != b->unk2) {
        return 1;
    }
    if (a->unk3 != b->unk3) {
        return 1;
    }
    if (a->unk14 != b->unk14) {
        return 1;
    }
    if (a->unk18 != b->unk18) {
        return 1;
    }
    if (strcmp(a->name, b->name) != 0) {
        return 1;
    }
    for (j = 0; j < 16; j++) {
        if (a->unk4[j] != b->unk4[j]) {
            return 1;
        }
    }
    return 0;
}
