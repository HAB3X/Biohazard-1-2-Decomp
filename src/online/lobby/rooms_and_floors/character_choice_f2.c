/* FILE 2 ONLY | online > lobby > rooms and floors > character_choice_f2.c */
/* NETWK.BIN (the online program), File 2: the list of characters a player can choose in a room. CharChoice_Build fills
   the list; CharChoice_IsTaken and CharChoice_AllTaken check it against the characters the room's four members already
   play, so two players never pick the same one.

   Each entry of the list has a kind (0 one of the eight main characters, 1 an extra character the save has unlocked), a
   version (sub: 0 the usual look, 1 to 4 unlocked versions) and a number (id).

   Games: File 2 only.
   Versions: Japanese. */
#include "common.h"
#include "capcom/types_4.h"
#include "netwk_front.h"
#include "collection_f2.h"
#include "online_lobby_rooms_and_floors_decls.h"
#include "character_choice_f2_decls.h"

/* one entry of the list the cursor walks: 4 bytes from 0x1A of the front work */
typedef struct {
    s8 kind;                        /* 0x0 */
    s8 unk1;
    u8 id;                          /* 0x2 */
    s8 unk3;
} F2ListEntry;
typedef struct {
    u8 unk0[0x1A];
    F2ListEntry e[1];               /* 0x1A */
} F2ListView;

/* Answers 1 when one of the room's four members already plays the character in entry idx, else 0. The same kind and
   number counts; so does main character 6 (Yoko in the games' order) against extra character 91, which takes her place.
   The cursor runs it to pass over taken characters.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
static s32 CharChoice_IsTaken(NetFrontWork *w, s32 idx) {
    NetMiniData *m;
    s32 k;
    s8 *kind;
    u8 *id;

    kind = &((F2ListView *)w)->e[idx].kind;
    id = &((F2ListView *)w)->e[idx].id;
    for (k = 0; k < 4; k++) {
        /* Look at each member in turn; an empty place (no name) cannot take a character. */
        m = (NetMiniData *)((NetListedView *)w)->rec[k].info;
        if (((NetListedView *)w)->rec[k].name[0] == 0) {
            continue;
        }
        /* A main character: taken by a member with the same number, or by extra character 91 when it is number 6. */
        if (*kind == 0) {
            if (m->kind != 0) {
                if (!(*id == 6 && m->id - 1 == 0x5A)) {
                    continue;
                }
            } else if (m->id != *id) {
                continue;
            }
        } else if (m->kind == 0) {
            /* An extra character: taken by main character 6 when it is number 91, or by a member with the same extra
               number. */
            if (!(m->id == 6 && *id - 1 == 0x5A)) {
                continue;
            }
        } else if (m->id != *id) {
            continue;
        }
        return 1;
    }
    return 0;
}

/* Moves the character cursor one place, left going back and right going on, and passes over every character another
   member already plays. Runs when the player presses left or right on the room's character list. File 2's form of
   CharChoice_MoveCursor.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void CharChoice_MoveCursorF2(NetFrontWork *w) {
    s32 cur;
    s32 step;

    /* Left (the left button or the stick to the left) goes back a place; anything else, right included, goes on. */
    if (input_pressed(0x40004) != 0) {
        step = -1;
    } else {
        input_pressed(0x80008);
        step = 1;
    }
    cur = wrap_index_mod((u8 *)w, w->unk4);   /* the cursor's place in the list */
    /* Keep moving the same way while the place the cursor is on is taken. */
    for (;;) {
        if (!CharChoice_IsTaken(w, cur)) {
            break;
        }
        cur += step;
        cur = wrap_index_mod((u8 *)w, cur);
    }
    w->unk4 = cur;
}

/* Answers 1 when every character in the list is already played by one of the room's four members, else 0. The room then
   has no character left for the player to choose. The character choice asks it as it opens (CharChoice_Run, step 0);
   when all are taken the game skips the choice and opens the chosen room's page at once.
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
s32 CharChoice_AllTaken(NetFrontWork *w) {
    s32 k;
    s32 i;
    s32 found;
    NetMiniData *m;
    s8 *kind;
    u8 *id;

    i = 0;
    do {
        kind = &((F2ListView *)w)->e[i].kind;
        id = &((F2ListView *)w)->e[i].id;
        /* The same test as CharChoice_IsTaken, for each entry of the list in turn. */
        found = 0;
        for (k = 0; k < 4; k++) {
            m = (NetMiniData *)((NetListedView *)w)->rec[k].info;
            if (((NetListedView *)w)->rec[k].name[0] == 0) {
                continue;
            }
            if (*kind == 0) {
                if (m->kind != 0) {
                    if (!(*id == 6 && m->id - 1 == 0x5A)) {
                        continue;
                    }
                } else if (m->id != *id) {
                    continue;
                }
            } else if (m->kind == 0) {
                if (!(m->id == 6 && *id - 1 == 0x5A)) {
                    continue;
                }
            } else if (m->id != *id) {
                continue;
            }
            found = 1;
        }
        /* One free character is enough: answer 0.
           Code note: the jump to a shared "answer 0" rebuilds the original's order of instructions. */
        if (found == 0) {
            goto no;
        }
        i++;
    } while (i < ((NetListView *)w)->count);
    return 1;
no:
    return 0;
}

typedef struct { u16 id; u8 val; u8 pad[9]; } IdEntry;
typedef struct { u8 unk0[8]; u8 unk8[8]; u32 unk10[4]; } F2Unlocks; /* gSystemSave as this list reads it */

extern IdEntry gNpcIdRecords[];
extern F2Unlocks gSystemSave;

/* Fills the room's character list: each main character the plaza (the lobby area) allows, each followed by its other
   versions 1 to 4 that the save has unlocked (the game start screen shows them as the letters B to E after the name),
   then each unlocked extra character the plaza allows. Runs when the character list opens: when the player makes a
   room (select_room_as_host), opens the lobby list (LobbyListScreen_Open) or a chosen room (ChosenRoom_Open).
   Name: worked out from what it does.
   Games: File 2 only.
   Versions: Japanese. */
void CharChoice_Build(u8 *w) {
    NetListView *v;
    NetListEntry *e;
    s32 n;
    s32 i;
    s32 j;
    u8 mask;
    u8 *bits;
    u8 versions;

    v = (NetListView *)w;
    /* Empty the list (1,024 bytes) and look up which of the eight main characters this plaza allows: the answer is a
       number with one on/off switch (bit) for each character. */
    memset(v->e, 0, 0x400);
    n = 0;
    mask = PlazaTable_GetCharacterMask((ClassInfo_by39[0] - 1) & 0xFFFF);
    for (i = 0; i < 8; i++) {
        if (mask & (1 << i)) {
            e = &v->e[n++];
            e->kind = 0;
            e->sub = 0;
            e->id = i;
            /* The versions of this character the save has unlocked: one on/off switch each, versions 1 to 4. */
            versions = gSystemSave.unk8[i];
            for (j = 0; j < 4; j++) {
                if (versions & (1 << j)) {
                    e = &v->e[n++];
                    e->kind = 0;
                    e->id = i;
                    e->sub = j + 1;
                }
            }
        }
    }
    /* Then the extra characters: 128 of them, one on/off switch each, unlocked in the save and allowed by this
       plaza. */
    bits = PlazaTable_GetNpcMask((ClassInfo_by39[0] - 1) & 0xFFFF);
    for (i = 0; i < 128; i++) {
        if (gSystemSave.unk10[i >> 5] & (1 << (i % 32))) {
            if (bits[i >> 3] & (1 << (i % 8))) {
                v->e[n].kind = 1;
                v->e[n].sub = 0;
                v->e[n].id = gNpcIdRecords[i].id + 1;
                n++;
            }
        }
    }
    v->count = n;
}
