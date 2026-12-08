/* GAME.BIN (File 1 only): script ops and small helpers of the 0x6C000 to 0x6D000 range. */

#include "common.h"
#include "ver.h"
#include "thing.h"
#include "object.h"
#include "item.h"

/* The arguments of the item script ops: each value sits in the low half of a four byte slot. */
typedef struct {
    s16 player; /* 0x00: the player's slot */
    u8 pad2[2];
    s16 item;   /* 0x04 */
    u8 pad6[2];
    s16 param;  /* 0x08: handed to the item slot as it is made */
    u8 padA[2];
    s16 count;  /* 0x0C */
} GiveItemArgs;

/* A rectangle on the room's xz plane (inclusive on all four sides). */
typedef struct {
    s16 x0;
    s16 z0;
    s16 x1;
    s16 z1;
} XzRect;

/* The part of an actor that selects its rectangle: a list number (negative for none) and the index in that list. */
typedef struct {
    u8 pad0[0xBA7];
    u8 rectIndex; /* 0xBA7 */
    u8 padBA8[0xD79 - 0xBA8];
    s8 rectList;  /* 0xD79 */
} ActorRectRef;

extern XzRect *D_006E5040[];
extern DrawObjFull D_00476DD0[];
extern s8 D_0023BE14;
ItemSlot *ItemSlot_NewOwned(u16 who, u16 id, s16 count);
void func_00836C40(DrawObjFull *obj, u8 item, s16 count);

/* Script op: gives the item args->item to the computer-controlled partner in player slot args->player. */
s32 script_op_give_slot_partner_item(GiveItemArgs *args) {
    s16 who = args->player;
    s16 id = args->item;
    s16 param = args->param;
    s16 count = args->count;
    DrawObjFull *obj;
    ItemSlot *item;

    if (id < 0) {
        return 0;
    }
    if (who < 0 || who >= D_0023BE14) {
        return 0;
    }
    obj = &D_00476DD0[who];
    if (obj == NULL || obj->active == 0 || obj->isNpc == 0) {
        return 0;
    }
    item = ItemSlot_NewOwned(who, id, param);
    if (item == NULL) {
        return 0;
    }
    func_00836C40(obj, item->index, count);
    return 0;
}

/* Script op: gives the item args[2] (count args[6]) to the computer-controlled partner whose character is args[0]. */
s32 script_op_give_partner_item(s16 *args) {
    s8 who = args[0];
    s16 arg = args[4];
    s16 count = args[6];
    DrawObjFull *obj = NULL;
    ItemSlot *item;
    s32 i;
    s16 id = args[2];

    if (id < 0) {
        return 0;
    }
    if (who < 0 || who > 7) {
        return 0;
    }
    for (i = 0; i < D_0023BE14; i++) {
        DrawObjFull *p = &D_00476DD0[i];

        if (p->active != 0 && who == p->unkB98) {
            obj = p;
            break;
        }
    }
    if (obj == NULL || obj->active == 0 || obj->isNpc == 0) {
        return 0;
    }
    item = ItemSlot_NewOwned(i, id, arg);
    if (item == NULL) {
        return 0;
    }
    func_00836C40(obj, item->index, count);
    return 0;
}

/* Tells whether the thing stands inside the rectangle the actor selected from the room's rectangle lists; an actor with
   none selected accepts everything. */
s32 test_target_inside_zone_rect(ActorRectRef *a, Thing *t) {
    XzRect *r;
    f32 x0, z0, x1, z1;
    s32 list = a->rectList;

    if (list >= 0) {
        r = D_006E5040[(s8)list];
        /* match: the integer sum keeps the offset as the left operand of the addu; the cast re-extends the list byte */
        r = (XzRect *)((a->rectIndex << 3) + (u32)r);
        x0 = r->x0;
        z0 = r->z0;
        x1 = r->x1;
        z1 = r->z1;
        if (t->pos[0] < x0 || t->pos[0] > x1 || t->pos[2] < z0 || t->pos[2] > z1) {
            return 0;
        }
    }
    return 1;
}

extern u8 D_0048C026[];

/* Decides from the mode flags and the content id whether an inventory entry's detail is shown: the low ids and a few
   special ones follow the flags, some id ranges are shown unless a global bit is set, and the ids around 0x136 and
   0x199 are always shown. */
s32 test_item_detail_shown(s32 flags, s32 id) {
    if (!(D_0048C026[0] & 1)) {
        if (((flags & 1) && (id < 0x64 || (u32)(id - 0x190) <= 1)) || (flags & 0xC02)) {
            return 1;
        }
        if (id >= 0x9C && id < 0xA0) {
            return 1;
        }
        if (id == 0x72) {
            return 1;
        }
        if (id == 0x198) {
            return 1;
        }
    }
    if (id >= 0x199 && id < 0x19B) {
        return 1;
    }
    if ((u32)(id - 0x136) <= 1 || (id >= 0x13A && id < 0x13E)) {
        return 1;
    }
    return 0;
}
