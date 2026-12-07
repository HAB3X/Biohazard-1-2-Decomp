#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
#include "sce.h"

/* One row of the table that maps an item number range to its names in the scene tables. */
typedef struct {
    u16 base;
    u16 count;
} NameRange;

/* The notice record this function fills in. */
typedef struct {
    u8 pad0;
    u8 owner;
    u16 itemId;
    s16 posX;
    s16 posY;
    char name[0x44];
    u8 pad4C;
    u8 fromScene;
    u8 pad4E[2];
    s8 extra;
    u8 slot;
    u16 rangeBase;
    char text[0x40];
    u8 *entry;
} NoticeInfo;

/* The message record it reads from. */
typedef struct {
    u8 pad0[2];
    u8 owner;
    u8 pad3[3];
    u16 itemId;
    u8 pad8[0x24 - 8];
    s16 posX;
    s16 posY;
    u8 pad28[0x2C - 0x28];
    s8 extra;
} NoticeMsg;

extern NameRange D_006FE4E0[];
extern u8 D_006FE508[];
extern u8 D_006FE509[];
extern s32 D_00723EC4[];
extern char *D_0023B1A8[2];
extern u8 *D_24B230;
u8 *find_four_entry_scene_record_by_first_byte_candidate(u8 id);
void decode_ff_xor_message_string_to_destination_candidate(u8 *src, u8 *dst);

/* Fills a notice record from a message: the item's position, its name and its description text. */
void func_006ADE30(NoticeMsg *msg, NoticeInfo *out) {
    u8 *scene;
    u8 *entry;
    u8 *row;
    s32 i;
    s32 key;
    u32 first;
    u32 last;
    u8 descBuf[0x40];
    u8 nameBuf[0x40];

    out->owner = msg->owner;
    out->itemId = msg->itemId;
    out->posX = msg->posX;
    out->posY = msg->posY;
    out->extra = msg->extra;
    if (out->itemId >= 0x2710) {
        out->fromScene = 1;
    } else {
        out->fromScene = 0;
    }
    if (out->fromScene != 0) {
        scene = find_four_entry_scene_record_by_first_byte_candidate((*(u8 *)0x3137BA));
        if (scene == NULL) {
            strcpy(out->name, D_0023B1A8[out->fromScene]);
            out->text[0] = 0;
            out->entry = NULL;
            return;
        }
        key = out->itemId - D_00723EC4[0];
        entry = scene + 4;
        for (i = 0; i < 0x20; i++, entry += 4) {
            if (key == entry[3]) {
                break;
            }
        }
        if (scene[3] < i) {
            strcpy(out->name, D_0023B1A8[out->fromScene]);
            out->text[0] = 0;
            out->entry = NULL;
            return;
        }
        row = scene + (i << 6);
        strcpy((char *)descBuf, (char *)row + 0x84);
        strcpy((char *)nameBuf, (char *)row + 0x884);
        out->entry = entry;
    } else {
        if (D_24B230 == NULL) {
            strcpy(out->name, D_0023B1A8[out->fromScene & 0xFF]);
            out->text[0] = 0;
            out->entry = NULL;
            return;
        }
        i = 0;
        while (i < 9) {
            if (out->itemId < D_006FE4E0[i].base + D_006FE4E0[i].count) {
                break;
            }
            i++;
        }
        if (!(i < 9)) {
            i = 8;
        }
        out->rangeBase = D_006FE4E0[i].base;
        out->slot = (u16)(out->itemId - out->rangeBase);
        entry = D_24B230 + 4;
        first = D_006FE508[i];
        last = D_006FE509[i];
        entry += first * 4;
        while ((s32)first <= (s32)last) {
            if (out->slot == entry[3]) {
                break;
            }
            first++;
            entry += 4;
        }
        if ((s32)last < (s32)first) {
            strcpy(out->name, D_0023B1A8[out->fromScene]);
            out->text[0] = 0;
            out->entry = NULL;
            return;
        }
        strcpy((char *)descBuf, (char *)D_24B230 + (first << 6) + 0x204);
        strcpy((char *)nameBuf, (char *)D_24B230 + (first << 6) + 0x2204);
        out->entry = entry;
    }
    decode_ff_xor_message_string_to_destination_candidate(descBuf, (u8 *)out->name);
    decode_ff_xor_message_string_to_destination_candidate(nameBuf, (u8 *)out->text);
}
