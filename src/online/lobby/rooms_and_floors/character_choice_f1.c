/* FILE 1 JP/US ONLY | online > lobby > rooms and floors > character_choice_f1.c */
/* NETWK.BIN, File 1: the room's character choice: the cursor skips characters another member already plays.
   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
#include "common.h"
#include "netwk_ver.h"
#include "netwk_lobby_screens.h"
#include "lobby_rooms_and_floors_f1_decls.h"

/* A choice of the list: kind 0, id is a player character's number; any other kind, id is a number from the game's
   list of other characters (NPCs), which lookup_id_to_byte turns into the character it stands for. */
typedef struct {
    s8 kind;                        /* 0x0 */
    u8 unk1;
    u8 id;                          /* 0x2 */
    u8 unk3;
} NetPickChoice;

typedef struct {
    u8 unk0[0xC8];
    s16 id;                         /* 0xC8 */
    s16 kind;                       /* 0xCA */
} NetPickRecord;

/* One of the four players. */
typedef struct {
    s8 used;                        /* 0x000 */
    u8 unk1[US_F1(0x24, 0x1C) - 1];
    NetPickRecord record;           /* 0x01C */
    u8 unkE8[0x3A8 - 0xE8];
} NetPick;

typedef struct {
    u8 unk0[4];
    s16 cursor;                     /* 0x0004 */
    u8 unk6[0x1A - 6];
    NetPickChoice choice[(US_F1(0x2E34, 0x2C24) - 0x1A) / 4];
    u8 unk2C22[2];
    NetPick pick[4];                /* 0x2C24 */
} NetPickList;

/* CharChoice_MoveCursor: moves the cursor on the lobby's "choose your character" list, skipping characters another
   player in the room has already taken.

   When the game runs it: when the player presses left or right on the character choice while entering a room
   (CharChoice_Run); the player sees the cursor jump to the next free character.
   In: list, the screen's notes: the cursor, the choices, and the four players' picks. Left moves back one; any other
   direction moves on one. Then, as long as the character under the cursor is one that another player in the room
   holds, it keeps stepping the same way (wrapping round the ends). A character can be written two ways (as a player
   character's number, or as a number from the list of other characters), so the two are brought to the same form
   (lookup_id_to_byte) before they are compared.
   Name: worked out from what it does.

   Games: File 1 only.
   Versions: Japanese; not in the PAL release. */
void CharChoice_MoveCursor(NetPickList *list) {
    s32 i;
    s32 cur;
    s32 step;
    s32 taken;

    /* Left (the left button or the stick to the left) moves back; anything else moves on. The test of right is
       made but its answer is not used. */
    if (input_pressed(0x40004) != 0) {
        step = -1;
    } else {
        input_pressed(0x80008);
        step = 1;
    }
    cur = wrap_index_mod((u8 *)list, list->cursor);
    /* Step until the character under the cursor is free. */
    for (;;) {
        s8 *kind = &list->choice[cur].kind;
        u8 *id = &list->choice[cur].id;

        /* Is it taken? Look at each of the four players' picks. Each side may be written either way (kind 0, a
           player character's number, or not, a number from the other characters' list):
           when the two ways differ, one side is turned into the other's form first (lookup_id_to_byte); when both
           are written the second way and their numbers differ, both are turned and compared again. */
        taken = 0;
        for (i = 0; i < 4; i++) {
            NetPickRecord *rec = &list->pick[i].record;

            if (list->pick[i].used == 0) {
                continue;
            }
            if (*kind == 0) {
                if (rec->kind != 0) {
                    if (*id != lookup_id_to_byte(rec->id)) {
                        continue;
                    }
                } else if (rec->id != *id) {
                    continue;
                }
            } else if (rec->kind == 0) {
                if (rec->id != lookup_id_to_byte(*id)) {
                    continue;
                }
            } else if (rec->id != *id) {
                s32 other = lookup_id_to_byte(rec->id);

                if (other != lookup_id_to_byte(*id)) {
                    continue;
                }
            }
            taken = 1;
        }
        /* Free: stop here. Taken: one more step the same way, wrapping round the ends. */
        if (!taken) {
            break;
        }
        cur += step;
        cur = wrap_index_mod((u8 *)list, cur);
    }
    list->cursor = cur;
}
