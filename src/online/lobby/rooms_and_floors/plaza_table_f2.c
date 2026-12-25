/* FILE 2 ONLY | online > lobby > rooms and floors > plaza_table_f2.c */
/* NETWK.BIN, File 2: the plaza settings the server sends: one 0x3C-byte (60-byte) entry for each of the ten plazas (the
   lobby's areas), then a few bytes for all of them. Getters for one entry's fields, and whether the live table differs
   from the saved copy. An entry holds: byte 0 its kind, byte 1 its entry limit, byte 2 the tries that limit allows,
   byte 3 the characters allowed, bytes 4-0x13 the NPCs allowed, two words of scenarios allowed (0x14, 0x18), and its
   name (0x1C, 32 bytes).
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
    char name[0x20];                /* 0x1C */
} F2Record; /* 0x3C */

/* Answers one of the plaza settings tables: 0 the live one, 2 the saved copy (D_0062E6D8).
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
    return PlazaTable_Get(0)[i * 0x3C];
}

/* Answers the first word of plaza i's allowed scenarios, one bit each. Runs when the scenario list is filled
   (ScenarioPick_Fill) and when the player enters a plaza.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 PlazaTable_GetScenarioMask(u16 i) {
    return *(s32 *)(PlazaTable_Get(0) + i * 0x3C + 0x14);
}

/* Answers the second word of plaza i's allowed scenarios, one bit each. Runs when the scenario list is filled.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 PlazaTable_GetScenarioMask2(u16 i) {
    return *(s32 *)(PlazaTable_Get(0) + i * 0x3C + 0x18);
}

/* Answers plaza i's allowed characters, one bit each. Runs when the character choice is built (CharChoice_Build).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
u8 PlazaTable_GetCharacterMask(u16 i) {
    return PlazaTable_Get(0)[i * 0x3C + 3];
}

/* Answers plaza i's allowed NPCs: 16 bytes, one bit each. Runs when the character choice is built.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
u8 *PlazaTable_GetNpcMask(u16 i) {
    return PlazaTable_Get(0) + i * 0x3C + 4;
}

/* Answers plaza i's entry limit (byte 1; 0 is none). When it is the limit the player last met (D_003131A0), the
   player's tries left decide entry; else the tries start from byte 2. Runs when the player picks a plaza
   (PlazaList_CheckEntry) and when the room header draws its label.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s8 PlazaTable_GetEntryBar(u16 i) {
    return *(s8 *)(PlazaTable_Get(0) + i * 0x3C + 1);
}

/* Answers byte 2 of plaza i's entry: the tries its entry limit allows, kept as the tries left when the limit is new to
   the player (w->unk8E5). Runs when the player picks a plaza.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s8 PlazaTable_GetByte2(u16 i) {
    return *(s8 *)(PlazaTable_Get(0) + i * 0x3C + 2);
}

/* Answers plaza i's name. Runs when the plaza list and the room header draw it.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
u8 *PlazaTable_GetName(u16 i) {
    return PlazaTable_Get(0) + i * 0x3C + 0x1C;
}

/* Answers the fourth byte after the ten entries (0x25B). When it is not 0 the front end's menu has three pages, else
   two (FrontMenu_MoveCursor); what else it sets is not known yet.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 PlazaTable_GetTrailingByte(void) {
    return *(s8 *)((u8 *)(PlazaTable_Get(0)) + 0x25B);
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
    b = (F2Record *)PlazaTable_Get(2);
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
