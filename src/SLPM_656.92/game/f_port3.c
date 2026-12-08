#include "common.h"
#include "ver.h"
#include "object.h"
#include "thing.h"
#include "game.h"
#include "item.h"
#include "gamedecl.h"
typedef struct {
    u16 base;
    u16 count;
} NameRange;

extern NameRange D_006FE4E0[];
extern u8 D_006FE508[];
extern u8 D_006FE509[];
extern s32 D_00723EC4[];
extern s8 D_00723FA2[];
extern u8 *D_24B230;
u8 *find_four_entry_scene_record_by_first_byte_candidate(u8 id);
void decode_ff_xor_message_string_to_destination_candidate(u8 *src, s8 *dst);
/* Looks up the name of an item number in the scene or default tables and returns it decoded in a shared buffer. */
s8 *resolve_and_decode_item_name_for_obtained_notification_candidate(s32 itemId) {
    s32 itemNo = itemId & 0xFFFF;
    s8 *name = D_00723FA2;
    u8 *srcText = NULL;
    u8 *sceneRec;
    u8 *table;
    u8 *entry;
    s32 row;
    s32 itemKey;
    u32 first;
    u32 rangeBase;

    D_00723FA2[0] = 0;
    if (itemNo >= 0x2710) {
        sceneRec = find_four_entry_scene_record_by_first_byte_candidate((*(u8 *)0x3137BA));
        if (sceneRec != NULL) {
            itemKey = (u16)itemId - D_00723EC4[0];
            entry = sceneRec + 4;
            for (row = 0; row < 0x20; row++, entry += 4) {
                if (itemKey == entry[3]) {
                    break;
                }
            }
            if (row <= (s32)sceneRec[3]) {
                srcText = sceneRec + (row << 6) + 0x84;
            }
        }
    } else {
        table = D_24B230;
        if (table != NULL) {
            row = 0;
            while (row < 9) {
                if (itemNo < D_006FE4E0[row].base + D_006FE4E0[row].count) {
                    break;
                }
                row++;
            }
            if (!(row < 9)) {
                row = 8;
            }
            rangeBase = D_006FE4E0[row].base;
            first = D_006FE508[row];
            row = D_006FE509[row];
            entry = table + 4;
            itemKey = itemNo - rangeBase;
            entry += first * 4;
            while ((s32)first <= (s32)row) {
                if (itemKey == entry[3]) {
                    break;
                }
                first++;
                entry += 4;
            }
            if ((s32)first <= row) {
                srcText = table + (first << 6) + 0x204;
            }
        }
    }
    if (srcText == NULL) {
        return name;
    }
    decode_ff_xor_message_string_to_destination_candidate(srcText, name);
    return D_00723FA2;
}


