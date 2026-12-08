// cc: mwcps2-3.0b52-030722 -O4,s -str readonly
#include "common.h"
#include "options.h"
#include "item.h"
#include "object.h"
#include "gamedecl.h"

typedef struct {
    s8 used;
    u8 room;            /* 0x01 */
    u8 unk2[2];
    u16 kind;           /* 0x04: D_00716000 entry */
    u8 unk6[2];
    f32 pos[3];         /* 0x08 */
    u16 dir;            /* 0x14: its turn (& 3) */
    u8 unk16[2];
    s8 x;               /* 0x18 */
    s8 y;               /* 0x19 */
    u8 sides;           /* 0x1A: which sides it is reached from (by turn) */
    u8 unk1B;
    s8 push;            /* 0x1C: how long it has been pushed */
    u8 move;            /* 0x1D: the way it is pushed (1 +y, 2 +x, 4 -y, 8 -x) */
    u8 unk1E;
    s8 w;               /* 0x1F */
    s8 d;               /* 0x20: (own size) its height */
    s8 h;               /* 0x21 */
    u8 unk22[2];
    s32 flags;          /* 0x24: 1 placed, 4 own size (w, h) */
    ItemObj *obj;       /* 0x28: its thing */
    s32 unk2C;          /* 0x2C: its area (an Aot) */
    s32 unk30;          /* 0x30: its side areas */
    s32 unk34;
    s32 unk38;          /* 0x38: the area on top of it */
    s32 unk3C;
} RoomExtraSlot;
extern RoomExtraSlot D_00395720[16];

/* Returns the room object with the given id, or NULL. */
RoomExtraSlot *RoomObj_FindById(s8 id) {
    RoomExtraSlot *s;
    s32 i;

    if (id < 0) {
        return NULL;
    }
    for (s = D_00395720, i = 0; i < 16; i++, s++) {
        if (FIELD(s, u8, 0x2) == id) {
            return s;
        }
    }
    return NULL;
}
